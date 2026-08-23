#ifndef NETWORK_LIST_H
#define NETWORK_LIST_H

// Tu código aquí (variables, funciones, estructuras)

#include <proto/exec.h>
#include <proto/intuition.h>
#include <proto/alib.h>
#include <proto/listbrowser.h>
#include <stdio.h>
#include "network_manager.h"
#include "password_manager.h"

VOID FreeNetworkGadget();
VOID MakeEmptyNetworkList(struct List *); 
VOID RefreshNetworkList(struct Window *window, struct Gadget *gadget);
VOID MakeNetworkList(struct List *);
VOID FreeNetworkList(struct List *);
struct ClassLibrary * OpenClass(STRPTR, ULONG);
struct Gadget * BuildNetworkListGadget(struct Window *, struct Gadget *, UWORD);

#endif // MI_ARCHIVO_H
