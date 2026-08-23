
#ifndef NETWORK_MANAGER_H
#define NETWORK_MANAGER_H

#include <proto/exec.h>
#include <proto/intuition.h>
#include <proto/alib.h>
#include <proto/listbrowser.h>
#include <proto/utility.h>
#include <string.h>
#include <stdio.h>
#include "command.h"

struct Network {
	UBYTE *mac;
	UBYTE *channel;
	UBYTE *rssi;
	UBYTE *auth;
	UBYTE *ssid;
};

VOID FreeConnectedNetwork();
LONG RefreshConnectedNetwork();
VOID FreeNetworks();
VOID FreeNetworkManager();
LONG ConnectNetwork(struct Network *network, STRPTR pass);
LONG DisconnectNetwork();
LONG ScanNetworks();

#endif
