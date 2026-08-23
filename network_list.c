#include "network_list.h"
#include "network_manager.h"
#include "password_manager.h"

extern UBYTE scanned_networks_count;
extern struct Network * scanned_networks;
struct List network_list;
struct Library * ListBrowserBase;

struct ColumnInfo network_list_columns[] = {
	{ 10, "", 0 },
	{ 80, "SSID", 0 },
	{ 60, "AUTH", 0 },
	{ 60, "CHANNEL", 0 },
	{ 60, "RSSI", 0 },
	{ -1, (STRPTR)~0, -1 }
};

struct Gadget * BuildNetworkListGadget(struct Window *window, struct Gadget *previousGadget, UWORD gadgetId) {
	if (ListBrowserBase = (struct Library*) OpenClass("gadgets/listbrowser.gadget", 0)) {

		MakeEmptyNetworkList(&network_list);

		return (struct Gadget *) NewObject(LISTBROWSER_GetClass(), NULL,
				GA_ID, gadgetId,
				GA_Top, window->BorderTop + 5,
				GA_Left, window->BorderLeft + 5,
				GA_RelWidth, -(window->BorderLeft + window->BorderRight + 10),
				GA_RelHeight, -(window->BorderTop + window->BorderBottom + 30),
				GA_RelVerify, TRUE,
				GA_Previous, previousGadget, 
				LISTBROWSER_Labels, (ULONG)&network_list,
				LISTBROWSER_ColumnInfo, (ULONG)&network_list_columns,
				LISTBROWSER_ColumnTitles, TRUE,
				LISTBROWSER_Separators, TRUE,
				LISTBROWSER_ShowSelected, TRUE,
				TAG_END);
	}

	return NULL;
}

VOID FreeNetworkGadget() {
	FreeNetworkList(&network_list);
}

VOID RefreshNetworkList(struct Window *window, struct Gadget *gadget) {
	SetGadgetAttrs(gadget, window, NULL, LISTBROWSER_Labels, 0, TAG_END);
	FreeNetworkList(&network_list);
	MakeNetworkList(&network_list);
	SetGadgetAttrs(gadget, window, NULL, LISTBROWSER_Labels, (ULONG)&network_list, TAG_END);
	SetGadgetAttrs(gadget, window, NULL, LISTBROWSER_Selected, -1, TAG_END);
}

VOID MakeEmptyNetworkList(struct List *list) {
	struct Node *node;

	NewList(list);

	if (node = AllocListBrowserNode(5,
		LBNA_Column, 0,
			LBNCA_CopyText, TRUE,
			LBNCA_Text, "",
			LBNCA_MaxChars, 40,
			LBNCA_Editable, FALSE,
		LBNA_Column, 1,
			LBNCA_CopyText, TRUE,
			LBNCA_Text, "",
			LBNCA_MaxChars, 40,
			LBNCA_Editable, FALSE,
		LBNA_Column, 2,
			LBNCA_CopyText, TRUE,
			LBNCA_Text, "",
			LBNCA_MaxChars, 40,
			LBNCA_Editable, FALSE,
		LBNA_Column, 3,
			LBNCA_CopyText, TRUE,
			LBNCA_Text, "",
			LBNCA_MaxChars, 40,
			LBNCA_Editable, FALSE,
		LBNA_Column, 4,
			LBNCA_CopyText, TRUE,
			LBNCA_Text, "",
			LBNCA_MaxChars, 40,
			LBNCA_Editable, FALSE,
		TAG_DONE))
	{
		AddTail(list, node);
	}
}

VOID MakeNetworkList(struct List *list) {
	struct Node *node;

	NewList(list);

	UBYTE network_index = 0;
	struct Network * current_network = scanned_networks;

	while (network_index < scanned_networks_count)
	{
		if (node = AllocListBrowserNode(5,
						LBNA_UserData,(APTR) network_index,
						LBNA_Column, 0,
							LBNCA_CopyText, TRUE,
							LBNCA_Text, HasPassword(current_network->ssid) ? "*" : "",
							LBNCA_MaxChars, 40,
							LBNCA_Editable, FALSE,
						LBNA_Column, 1,
							LBNCA_CopyText, TRUE,
							LBNCA_Text, current_network->ssid,
							LBNCA_MaxChars, 40,
							LBNCA_Editable, FALSE,
						LBNA_Column, 2,
							LBNCA_CopyText, TRUE,
							LBNCA_Text, current_network->auth,
							LBNCA_MaxChars, 40,
							LBNCA_Editable, FALSE,
						LBNA_Column, 3,
							LBNCA_CopyText, TRUE,
							LBNCA_Text, current_network->channel,
							LBNCA_MaxChars, 40,
							LBNCA_Editable, FALSE,
						LBNA_Column, 4,
							LBNCA_CopyText, TRUE,
							LBNCA_Text, current_network->rssi,
							LBNCA_MaxChars, 40,
							LBNCA_Editable, FALSE,
						TAG_DONE))
		{
			AddTail(list, node);
		}
		else
			break;

		network_index++;
		current_network++;
	}
}


VOID CloseNetworkList() {
	CloseLibrary(ListBrowserBase);
}


/* Function to free an Exec List of ListBrowser nodes.
 */
VOID FreeNetworkList(struct List *list)
{
	struct Node *current_node, *next_node;

	current_node = list->lh_Head;
	while (next_node = current_node->ln_Succ)
	{
		FreeListBrowserNode(current_node);
		current_node = next_node;
	}
	NewList(list);
}


/* Function to open a BOOPSI class library.
 */
struct ClassLibrary * OpenClass(STRPTR name, ULONG version)
{
	struct Library *retval;
	UBYTE buffer[256];

	if ((retval = OpenLibrary(name, version)) == NULL)
	{
		sprintf (buffer, ":classes/%s", name);
		if ((retval = OpenLibrary(buffer, version)) == NULL)
		{
			sprintf(buffer, "classes/%s", name);
			retval = OpenLibrary(buffer, version);
		}
	}
	return((struct ClassLibrary *)retval);
}
