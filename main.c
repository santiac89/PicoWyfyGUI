#include <proto/exec.h>
#include <proto/intuition.h>
#include <proto/dos.h>
#include <proto/gadtools.h>
#include <string.h>
#include <stdio.h>

#include "command.h"
#include "network_list.h"
#include "network_manager.h"
#include "password_modal.h"
#include "password_manager.h"

int CMD_NONE = 0;
int CMD_CONNECT = 1;
int CMD_DISCONNECT = 2;
int CMD_SCAN = 2;
int CMD_FORGET = 3;

UWORD GID_NETWORK_LIST = 0;
UWORD GID_CONNECT = 1;
UWORD GID_DISCONNECT = 2;
UWORD GID_SCAN = 3;
UWORD GID_FORGET = 4;

struct Gadget * gadgets[] = {NULL, NULL, NULL, NULL, NULL};
struct Gadget * gadget_list;
struct Screen * screen;
struct Window * window;
struct Network * selected_network;
STRPTR window_title = NULL;
void *visual_info;

extern STRPTR connected_network;
extern UBYTE scanned_networks_count;
extern struct Network * scanned_networks;
extern STRPTR selected_password;

VOID RefreshWindowTitle() {
	FreeVec(window_title);
	window_title = AllocVec(256, 0);
	sprintf(window_title, "PicoWyfyGUI%s%s", connected_network != NULL ? " - Connected to " : "", connected_network);
	SetWindowTitles(window, window_title, "PicoWyfyGUI");
}

VOID ProcessGadgetMessage(struct IntuiMessage * msg) {
	struct Gadget * gadget = (struct Gadget *)msg->IAddress;
	
	if (gadget == NULL) {
		return;
	}

	int gadget_id = gadget->GadgetID; 
 
	if (gadget_id == GID_NETWORK_LIST) {
		int selected_network_index = (int)msg->Code;
		selected_network = scanned_networks + selected_network_index;

		if (HasPassword(selected_network->ssid)) {
			OnGadget(gadgets[GID_FORGET], window, NULL);
		} else {
			OffGadget(gadgets[GID_FORGET], window, NULL);
		}

		if (connected_network == NULL) OnGadget(gadgets[GID_CONNECT], window, NULL);
		return;
	}

	ULONG window_original_flags = window->IDCMPFlags;
	ModifyIDCMP(window, 0); 

	if (gadget_id == GID_CONNECT){
		OffGadget(gadgets[GID_NETWORK_LIST], window, NULL);
		OffGadget(gadgets[GID_CONNECT], window, NULL);
		OffGadget(gadgets[GID_FORGET], window, NULL);
		OffGadget(gadgets[GID_SCAN], window, NULL);
		OffGadget(gadgets[GID_DISCONNECT], window, NULL);

		if (HasPassword(selected_network->ssid)) {
			STRPTR pass = GetPassword(selected_network->ssid);
		
			if (ConnectNetwork(selected_network, pass) == 0) {
				RefreshConnectedNetwork();
				RefreshWindowTitle();
				OnGadget(gadgets[GID_DISCONNECT], window, NULL);
			} else {
				OnGadget(gadgets[GID_CONNECT], window, NULL);
			}

			OnGadget(gadgets[GID_NETWORK_LIST], window, NULL);
			OnGadget(gadgets[GID_SCAN], window, NULL);
			OnGadget(gadgets[GID_FORGET], window, NULL);
		} else {
			if (OpenPasswordModal(screen, window, selected_network->ssid)) {
				UpsertPassword(selected_network->ssid, selected_password);
				RefreshNetworkList(window, gadgets[GID_NETWORK_LIST]);

				if (ConnectNetwork(selected_network, selected_password) == 0) {
					RefreshConnectedNetwork();
					RefreshWindowTitle();
					OnGadget(gadgets[GID_DISCONNECT], window, NULL);
				} else {
					OnGadget(gadgets[GID_CONNECT], window, NULL);
				}

				OnGadget(gadgets[GID_FORGET], window, NULL);
				OnGadget(gadgets[GID_NETWORK_LIST], window, NULL);
				OnGadget(gadgets[GID_SCAN], window, NULL);
			} else {
				OnGadget(gadgets[GID_NETWORK_LIST], window, NULL);
				OnGadget(gadgets[GID_SCAN], window, NULL);
			}
		}
	} else if (gadget_id == GID_FORGET) {
		OffGadget(gadgets[GID_FORGET], window, NULL);
		OffGadget(gadgets[GID_CONNECT], window, NULL);

		RemovePassword(selected_network->ssid);
		RefreshNetworkList(window, gadgets[GID_NETWORK_LIST]);
	} else if (gadget_id == GID_DISCONNECT){
		OffGadget(gadgets[GID_NETWORK_LIST], window, NULL);
		OffGadget(gadgets[GID_DISCONNECT], window, NULL);
		OffGadget(gadgets[GID_FORGET], window, NULL);
		OffGadget(gadgets[GID_CONNECT], window, NULL);
		OffGadget(gadgets[GID_SCAN], window, NULL);

		DisconnectNetwork();
		RefreshWindowTitle();
		RefreshNetworkList(window, gadgets[GID_NETWORK_LIST]);

		OnGadget(gadgets[GID_NETWORK_LIST], window, NULL);
		OnGadget(gadgets[GID_SCAN], window, NULL);
	} else if (gadget_id == GID_SCAN){
		OffGadget(gadgets[GID_SCAN], window, NULL);
		OffGadget(gadgets[GID_FORGET], window, NULL);
		OffGadget(gadgets[GID_DISCONNECT], window, NULL);
		OffGadget(gadgets[GID_CONNECT], window, NULL);
		OffGadget(gadgets[GID_NETWORK_LIST], window, NULL);

		ScanNetworks();
		RefreshNetworkList(window, gadgets[GID_NETWORK_LIST]);

		if (connected_network != NULL)  OnGadget(gadgets[GID_DISCONNECT], window, NULL);
		OnGadget(gadgets[GID_NETWORK_LIST], window, NULL);
		OnGadget(gadgets[GID_SCAN], window, NULL);
	}

	ModifyIDCMP(window, window_original_flags);

}

VOID CreateGadgets(  struct Window * window, void * visual_info, struct Gadget * gadgets[]) {
	struct Gadget * current_gadget;
	gadget_list = CreateContext( &current_gadget );

	if ( !gadget_list ) {
		return;
	}

	current_gadget = BuildNetworkListGadget(window, gadget_list, GID_NETWORK_LIST);
	gadgets[GID_NETWORK_LIST] = current_gadget;

	struct NewGadget connect_button_props = { window->BorderLeft + 5, window->Height - 20, 85, 14, "Connect", 0,GID_CONNECT,0, visual_info, (APTR)CMD_CONNECT };
	struct TagItem connect_button_tags[2];
	connect_button_tags[0].ti_Tag = GA_Disabled;
	connect_button_tags[0].ti_Data = TRUE;
	connect_button_tags[1].ti_Tag = TAG_END;
	current_gadget = CreateGadgetA(BUTTON_KIND, current_gadget, &connect_button_props, connect_button_tags);
	gadgets[GID_CONNECT] = current_gadget;
	
	struct NewGadget disconnect_button_props = { window->BorderLeft + 100, window->Height - 20, 85, 14, "Disconnect", 0,GID_DISCONNECT,0, visual_info, (APTR)CMD_DISCONNECT };
	struct TagItem disconnect_button_tags[2];
	disconnect_button_tags[0].ti_Tag = GA_Disabled;
	disconnect_button_tags[0].ti_Data = connected_network == NULL;
	disconnect_button_tags[1].ti_Tag = TAG_END;
	current_gadget = CreateGadgetA(BUTTON_KIND, current_gadget, &disconnect_button_props, disconnect_button_tags);
	gadgets[GID_DISCONNECT] = current_gadget;

	struct NewGadget scan_button_props = { window->BorderLeft + 195, window->Height - 20, 85, 14, "Scan", 0,GID_SCAN,0, visual_info, (APTR)CMD_SCAN };
	current_gadget = CreateGadgetA(BUTTON_KIND, current_gadget, &scan_button_props, NULL);
	gadgets[GID_SCAN] = current_gadget;

	struct NewGadget forget_button_props = { window->BorderLeft + 290, window->Height - 20, 85, 14, "Forget", 0,GID_FORGET,0, visual_info, (APTR)CMD_FORGET };
	struct TagItem forget_button_tags[2];
	forget_button_tags[0].ti_Tag = GA_Disabled;
	forget_button_tags[0].ti_Data = TRUE;
	forget_button_tags[1].ti_Tag = TAG_END;
	current_gadget = CreateGadgetA(BUTTON_KIND, current_gadget, &forget_button_props, forget_button_tags);
	gadgets[GID_FORGET] = current_gadget;

	AddGList( window, gadget_list, 0, -1, 0 );
	RefreshGList( gadget_list, window, 0, -1 );
}

int main() {
	LoadPasswords();
	RefreshConnectedNetwork();

	screen = LockPubScreen(NULL);
	visual_info = GetVisualInfo(screen, TAG_END);
        window = OpenWindowTags(NULL,
			WA_Left, 0,
			WA_Top, screen->Font->ta_YSize + 3,
			WA_Width, 500,
			WA_Height, 160,
			WA_CustomScreen, screen,
			WA_IDCMP, IDCMP_GADGETUP | IDCMP_CLOSEWINDOW | IDCMP_GADGETDOWN,
			WA_Flags, WFLG_DRAGBAR | WFLG_DEPTHGADGET | WFLG_CLOSEGADGET | WFLG_ACTIVATE | WFLG_SMART_REFRESH,
			WA_Title, "PicoWyfyGUI",
			WA_ScreenTitle, "PicoWyfyGUI",
			WA_MinWidth, 50,
			WA_MinHeight, 50,
			WA_MaxWidth, -1,
			WA_MaxHeight, -1,
			TAG_DONE);


	CreateGadgets(window, visual_info, gadgets);
	GT_RefreshWindow(window, NULL);

	RefreshWindowTitle();
 
	BOOL run = TRUE;

	while ( run )
	{
		WaitPort( window->UserPort );
 
		struct IntuiMessage * msg;

		while ( msg = GT_GetIMsg( window->UserPort ) )	
		{
			switch ( msg->Class )
			{
				case IDCMP_CLOSEWINDOW :
					run = FALSE;
					break;
				case IDCMP_GADGETUP:
				case IDCMP_GADGETDOWN:
					ProcessGadgetMessage(msg);
					break;
			}

			GT_ReplyIMsg( msg );
		}
	} 
	

	FreeConnectedNetwork();
	FreeNetworkManager();
	FreeNetworkGadget();
	FreeNetworks();
	RemoveGList(window, gadget_list, -1);
	DisposeObject(gadgets[GID_NETWORK_LIST]);
	CloseWindow( window );
	UnlockPubScreen(0, screen);
 
	return 0;
} 
