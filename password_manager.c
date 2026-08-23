#include "password_manager.h"

struct List password_list;

#define NT_PASSWORD_MANAGER_NODE NT_USER

struct PasswordManagerNode {
    struct Node mn_Node;  // Exec Node must be the first element
    STRPTR mn_Password;       // Custom data
};

STRPTR GetPassword(UBYTE *ssid) {
	struct PasswordManagerNode *existing_node = (struct PasswordManagerNode*) FindName(&password_list, ssid);

	if (existing_node != NULL) {	
		return existing_node->mn_Password;
	}

	return NULL;
}

BOOL HasPassword(UBYTE *ssid) {
	return FindName(&password_list, ssid) != NULL;
}

BOOL RemovePassword(UBYTE *ssid) {
	struct PasswordManagerNode *existing_node = (struct PasswordManagerNode*) FindName(&password_list, ssid);

	BOOL result = FALSE;

	if (existing_node != NULL) {	
		Remove((struct Node*)existing_node);
		FreeVec(existing_node->mn_Node.ln_Name);
		FreeVec(existing_node->mn_Password);
		FreeVec(existing_node);
		result = TRUE;
	}

	PersistPasswords();

	return result;
}

VOID UpsertPassword(UBYTE *ssid, UBYTE *pass) {
	struct PasswordManagerNode *existing_node = (struct PasswordManagerNode*) FindName(&password_list, ssid);

	if (existing_node == NULL) {
		struct PasswordManagerNode *new_node = AllocVec(sizeof(struct PasswordManagerNode), 0);
		new_node->mn_Node.ln_Type = NT_PASSWORD_MANAGER_NODE;
		new_node->mn_Node.ln_Name = AllocVec(strlen(ssid)+1, 0);
		Strncpy(new_node->mn_Node.ln_Name, ssid, strlen(ssid)+1);
		new_node->mn_Password = AllocVec(strlen(pass)+1, 0);
		Strncpy(new_node->mn_Password, pass, strlen(pass)+1);
		AddTail(&password_list, (struct Node*)new_node);
	} else {
		FreeVec(existing_node->mn_Password);
		existing_node->mn_Password = AllocVec(strlen(pass), 0);
		Strncpy(existing_node->mn_Password, pass, strlen(pass));
	}

	PersistPasswords();
}

VOID PersistPasswords() {
	BPTR file = Open("picowyfy_password.config", MODE_NEWFILE);

	struct PasswordManagerNode *current_node, *next_node;
	current_node = (struct PasswordManagerNode *)password_list.lh_Head;
	
	while (next_node = (struct PasswordManagerNode *) current_node->mn_Node.ln_Succ) {
		UBYTE buffer[256];
		STRPTR ssid = current_node->mn_Node.ln_Name;
		STRPTR pass = current_node->mn_Password;
		sprintf(buffer, "%s=%s\n", ssid, pass);
		Write(file, buffer, strlen(buffer));
		current_node = next_node;
	}

	Close(file);
}

VOID LoadPasswords() {
	BPTR file = Open("picowyfy_password.config", MODE_OLDFILE);
	UBYTE buffer[256];
	UBYTE count = 0;

	NewList(&password_list);

	while (FGets(file, buffer, 256)) {
		struct PasswordManagerNode *new_node = AllocVec(sizeof(struct PasswordManagerNode), 0);
		new_node->mn_Node.ln_Type = NT_PASSWORD_MANAGER_NODE;

		UBYTE *token = strtok(buffer, "=");
		new_node->mn_Node.ln_Name = AllocVec(strlen(token)+1, 0);
		Strncpy(new_node->mn_Node.ln_Name, token, strlen(token)+1);

		token = strtok(0, "=");
		new_node->mn_Password = AllocVec(strlen(token), 0);
		Strncpy(new_node->mn_Password, token, strlen(token));

		AddTail(&password_list, (struct Node*)new_node);
	}

	Close(file);
}

