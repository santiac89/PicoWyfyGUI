#include "password_modal.h"

UWORD GID_OK = 0;
UWORD GID_CANCEL = 1;
UWORD GID_SSID = 2;
UWORD GID_PASSWORD = 3;

STRPTR selected_password = NULL;

BOOL OpenPasswordModal(struct Screen *main_screen, struct Window *main_window, UBYTE *ssid) {
	BOOL confirmed = FALSE;
	struct StringInfo  *password_input_state;

	struct Gadget * gadget_list = NULL;
	struct Window * popup_window;
	struct Gadget * gadgets[] = {NULL, NULL, NULL, NULL};

	ULONG main_window_original_flags = main_window->IDCMPFlags;

	struct VisualInfo *visual_info = GetVisualInfoA(main_screen, NULL);

	if (visual_info == NULL) {
		Printf("Fail to GetVisualInfoA\n");
		return confirmed;
	};

	struct Gadget *gadget = CreateContext(&gadget_list);

	/* OK Button */
	struct NewGadget gadget_props;
	gadget_props.ng_VisualInfo = visual_info;
	gadget_props.ng_LeftEdge   = 30;
	gadget_props.ng_TopEdge    = 55;
	gadget_props.ng_Width      = 100;
	gadget_props.ng_Height     = 12;
	gadget_props.ng_GadgetText = "OK";
	gadget_props.ng_GadgetID   = GID_OK;
	gadget_props.ng_Flags      = 0;
	gadget_props.ng_TextAttr = main_screen->Font;
	struct TagItem ok_button_tags[2];
	ok_button_tags[0].ti_Tag = GA_Disabled;
	ok_button_tags[0].ti_Data = TRUE;
	ok_button_tags[1].ti_Tag = TAG_END;
	gadget = CreateGadgetA(BUTTON_KIND, gadget, &gadget_props, ok_button_tags);
	gadgets[GID_OK] = gadget;
	
	/* Cancel Button */
	gadget_props.ng_LeftEdge   = 140;
	gadget_props.ng_GadgetText = "Cancel";
	gadget_props.ng_GadgetID   = GID_CANCEL;
	gadget = CreateGadgetA(BUTTON_KIND, gadget, &gadget_props, 0);
	gadgets[GID_CANCEL] = gadget;

	/* SSID Name */
	gadget_props.ng_LeftEdge   = 100;
	gadget_props.ng_TopEdge    = 20;
	gadget_props.ng_Width      = 185;
	gadget_props.ng_GadgetID   = GID_SSID;
	gadget_props.ng_Flags = PLACETEXT_LEFT;
	gadget_props.ng_GadgetText = "SSID:";
	struct TagItem ssid_tags[2];
	ssid_tags[0].ti_Tag = GTTX_Text;
	ssid_tags[0].ti_Data = (ULONG)ssid;
	ssid_tags[1].ti_Tag = TAG_END;
	gadget = CreateGadgetA(TEXT_KIND, gadget, &gadget_props, ssid_tags);
	gadgets[GID_SSID] = gadget;
	
	/* Password Input */
	struct TextAttr topaz8 = { (STRPTR)"topaz.font", 8, 0 , 1 };
	gadget_props.ng_TopEdge    = 35;
	gadget_props.ng_LeftEdge   = 100;
	gadget_props.ng_Width      = 150;
	gadget_props.ng_GadgetID   = GID_PASSWORD;
	gadget_props.ng_GadgetText = "Password:";
	gadget_props.ng_TextAttr = &topaz8;
	struct TagItem password_input_tags[3];
	password_input_tags[0].ti_Tag = GTST_MaxChars;
	password_input_tags[0].ti_Data = 100;
	password_input_tags[1].ti_Tag = GT_Underscore;
	password_input_tags[1].ti_Data = '_';
	password_input_tags[2].ti_Tag = TAG_END;
	gadget = CreateGadgetA(STRING_KIND, gadget, &gadget_props, password_input_tags);
	gadgets[GID_PASSWORD] = gadget;

	if (gadget) {
		popup_window = OpenWindowTags(0,
			WA_Left,         200,
			WA_Top,          80,
			WA_Width,        280,
			WA_Height,       80,
			WA_Title,        "Connect...",
			WA_Flags,        WFLG_ACTIVATE | WFLG_DRAGBAR | WFLG_DEPTHGADGET,
			WA_IDCMP,        BUTTONIDCMP | IDCMP_REFRESHWINDOW,
			WA_Gadgets,      gadget_list,
			WA_CustomScreen, main_screen,
			TAG_END
		);

		if (popup_window) {
			ModifyIDCMP(main_window, 0); 
			GT_RefreshWindow(popup_window, 0);

			struct IntuiMessage *msg;
			BOOL running = TRUE;

			while (running) {
				Wait(1L << popup_window->UserPort->mp_SigBit);

				while ((msg = GT_GetIMsg(popup_window->UserPort))) {
					if (msg->Class == IDCMP_GADGETUP) {
						struct Gadget *updated_gadget = (struct Gadget *)msg->IAddress;

						if (updated_gadget->GadgetID == GID_CANCEL) {
							running = FALSE; 
							confirmed = FALSE;
						} else if (updated_gadget->GadgetID == GID_OK) {
							if (selected_password != NULL) {
								FreeVec(selected_password);
								selected_password = NULL;
							}

							selected_password = AllocVec(sizeof(UBYTE)*password_input_state->NumChars, 0);
							Strncpy(selected_password, password_input_state->Buffer, password_input_state->NumChars+1);
							running = FALSE;
							confirmed = TRUE;
						} else if (updated_gadget->GadgetID == GID_PASSWORD) {
							password_input_state = (struct StringInfo *)updated_gadget->SpecialInfo;

							if (password_input_state->NumChars > 0) {
								OnGadget(gadgets[GID_OK], popup_window, 0);
							} else {
								OffGadget(gadgets[GID_OK], popup_window, 0);
							}
						}
					} else if (msg->Class == IDCMP_REFRESHWINDOW) {
						GT_BeginRefresh(popup_window);
						GT_EndRefresh(popup_window, TRUE);
					}

					GT_ReplyIMsg(msg);
				}
			}

			ModifyIDCMP(main_window, main_window_original_flags);
			CloseWindow(popup_window);
		} else {
			Printf("Fail to OpenWindow\n");
		}

		FreeGadgets(gadget_list);
	} else {
		Printf("Fail to CreateGadgets\n");
	}

	FreeVisualInfo(visual_info);

	return confirmed;
}
