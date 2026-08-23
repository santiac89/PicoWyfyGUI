#ifndef PASSWORD_MANAGER_H
#define PASSWORD_MANAGER_H 

#include <proto/exec.h>
#include <proto/alib.h>
#include <proto/dos.h>
#include <proto/utility.h>
#include <stdio.h>
#include <string.h>

STRPTR GetPassword(UBYTE *ssid);
BOOL HasPassword(UBYTE *ssid);
BOOL RemovePassword(UBYTE *ssid); 
VOID UpsertPassword(UBYTE *ssid, UBYTE *pass);
VOID PersistPasswords();
VOID LoadPasswords();

#endif
