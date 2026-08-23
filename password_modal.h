#ifndef PASSWORD_MODAL_H
#define PASSWORD_MODAL_H
#include <proto/exec.h>
#include <proto/intuition.h>
#include <proto/dos.h>
#include <proto/utility.h>
#include <proto/gadtools.h>
#include <string.h>
#include <stdio.h>

BOOL OpenPasswordModal(struct Screen *scr, struct Window *mainWindow, UBYTE *ssid);

#endif
