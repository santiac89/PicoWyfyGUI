#ifndef COMMAND_H
#define COMMAND_H

#include <proto/dos.h>
#include <proto/exec.h>
#include <proto/intuition.h>
#include <proto/graphics.h>
#include <dos/dostags.h>
#include <stdio.h>

/* our function error codes */
#define SYSTEMFAIL      (-1L)
#define WINDOWFAIL      (-2L)

/* function prototypes */
LONG AsyncCommand(UBYTE *command, UBYTE *title);
LONG SyncCommand(UBYTE *command, BPTR *output);
VOID EndCommand(BPTR output);

#endif
