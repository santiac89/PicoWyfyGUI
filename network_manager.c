#include "network_manager.h"

#define BUFSIZE 256

struct Network * scanned_networks = NULL;
UBYTE scanned_networks_count = 0;
STRPTR connected_network = NULL;
BOOL connected = FALSE;

VOID FreeNetworkManager() {
	FreeNetworks();
	FreeConnectedNetwork();
}


VOID FreeConnectedNetwork() {
	if (connected_network != NULL) {
		FreeVec(connected_network);
		connected_network = NULL;
	}
}

VOID FreeNetworks() {
	if (scanned_networks != NULL) {
		struct Network * current_network = scanned_networks;

		UBYTE count = 0;

		while (count < scanned_networks_count) {
			if (current_network->auth != NULL) FreeVec(current_network->auth);
			if (current_network->channel != NULL) FreeVec(current_network->channel);
			if (current_network->mac != NULL) FreeVec(current_network->mac);
			if (current_network->ssid != NULL) FreeVec(current_network->ssid);
			if (current_network->rssi != NULL) FreeVec(current_network->rssi);
			current_network++;
			count++;
		}

		FreeVec(scanned_networks);
		scanned_networks = NULL;
	}
}

LONG RefreshConnectedNetwork() {
	FreeConnectedNetwork();

	UBYTE buffer[BUFSIZE];
	BPTR pico_wyfy_output;
	
	LONG command_result = SyncCommand("C:PicoWyfyCtl status", &pico_wyfy_output);

	// LONG command_result;
	// if (!connected) {
	// 	 command_result = SyncCommand("C:execute A1200:PicoWyfyGUI/disconnected_example", &pico_wyfy_output);
	// } else {
	// 	 command_result = SyncCommand("C:execute A1200:PicoWyfyGUI/connected_example", &pico_wyfy_output);
	// }

	if (command_result != 0) {
		printf("Error retrieving status\n");
		return command_result;
	}

	UBYTE count_lines = 0;

	while (FGets(pico_wyfy_output, buffer, BUFSIZE)) {
		if (count_lines == 6) {
			UBYTE *token = strtok(buffer, " ");
			token = strtok(NULL, " ");
			connected_network = AllocVec(strlen(token), 0);
			Strncpy(connected_network, token, strlen(token));
			Close(pico_wyfy_output);
			return 0;
		}

		count_lines++;
	}

	Close(pico_wyfy_output);

	return -1L;
}

LONG ConnectNetwork(struct Network *network, STRPTR pass) {
	if (SyncCommand("C:NetShutdown", NULL) != 0) {
		printf("Cannot NetShutdown\n");
	}

	UBYTE picoWyfyCommand[256];
	sprintf(picoWyfyCommand, "C:PicoWyfyCtl connect %s KEY %s", network->ssid, pass);

	if (SyncCommand(picoWyfyCommand, NULL) != 0) {
		printf("Cannot connect PicoWyFy\n");
		return -1L;
	}
	
	if (SyncCommand("C:AddNetInterface PicoWyFy", NULL) != 0) {
		printf("Cannot AddNetInterface\n");
		return -1L;
	}

	return 0;
}

LONG DisconnectNetwork() {
	FreeConnectedNetwork();
	if (SyncCommand("C:NetShutdown", NULL) != 0) {
		return -1L;
	}

	return SyncCommand("C:PicoWyfyCtl disconnect", NULL);
}

LONG ScanNetworks() {
	FreeNetworks();

	UBYTE buffer[BUFSIZE];
	BPTR pico_wyfy_output;
	
	LONG command_result = SyncCommand("C:PicoWyfyCtl scan", &pico_wyfy_output);
	// LONG command_result = SyncCommand("C:execute A1200:PicoWyfyGUI/scan_example", &pico_wyfy_output);

	if (command_result != 0) {
		printf("Error scanning networks\n");
		Close(pico_wyfy_output);
		return command_result;
	}

	UBYTE count = 0;

	while (FGets(pico_wyfy_output, buffer, BUFSIZE))
                count++;

	scanned_networks_count = count - 2; // Discarding the two first lines that contain headers
	scanned_networks = AllocVec(sizeof(struct Network)*scanned_networks_count, 0);
	struct Network * current_network = scanned_networks;
	
	Seek(pico_wyfy_output, 0, OFFSET_BEGINNING);

	count = 0;

	while (FGets(pico_wyfy_output, buffer, BUFSIZE)) {
		if (count >= 2) {
			UBYTE *token = strtok(buffer, " ");
			current_network->mac = AllocVec(strlen(token)+1, 0);
			Strncpy(current_network->mac, token, strlen(token)+1);
			token = strtok(NULL, " ");
			current_network->channel = AllocVec(strlen(token)+1, 0);
			Strncpy(current_network->channel, token, strlen(token)+1);
			token = strtok(NULL, " ");
			current_network->rssi = AllocVec(strlen(token)+1, 0);
			Strncpy(current_network->rssi, token, strlen(token)+1);
			token = strtok(NULL, " ");
			current_network->auth = AllocVec(strlen(token)+1, 0);
			Strncpy(current_network->auth, token, strlen(token)+1);
			token = strtok(NULL, " ");
			current_network->ssid = AllocVec(strlen(token), 0);
			Strncpy(current_network->ssid, token, strlen(token));

			current_network++;
		}

		count++;
	}

	Close(pico_wyfy_output);
	return command_result;
}

