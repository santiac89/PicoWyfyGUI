#include "command.h"

#define BUFSIZE 4096L
/*
 * Synchronous external command (wait for return)
 * Uses your Input/Output unless you supply other handle
 * Result will be return code of the command, unless the System() call
 * itself fails, in which case the result will be -1
 */
LONG SyncCommand(UBYTE *command, BPTR *output) {
	struct TagItem stags[3];
	stags[0].ti_Tag = SYS_Input;
	stags[0].ti_Data = Input();
	stags[1].ti_Tag = SYS_Output;

	if (output != 0) {
		DeleteFile("RAM:PicoWyfyCtl.out");
		*output = Open("RAM:PicoWyfyCtl.out", MODE_NEWFILE);

		if (*output == 0) {
			Printf("Could not open file\n");
			return -1L;
		}

		stags[1].ti_Data = *output;
	} else {
		stags[1].ti_Data = Output();
	}

	stags[2].ti_Tag = TAG_END;

	LONG result = System(command, stags);

	if (output != 0) {
		Seek(*output, 0, OFFSET_BEGINNING);
	}

	return result;
}

/*
 * Asynchronous external command started with its own autocon Input/Output
 * This routine shows use of the SYS_UserShell tag as well.
 * Result will only reflect whether System() call itself succeeded.
 * If System() call fails, result will be -1L
 * We are using -2L as result if our Open of CON: fails
 */
LONG AsyncCommand(UBYTE *command, UBYTE *title)
{
    UBYTE autocon[256];
    sprintf(autocon, "CON:0/40/640/150/%s/auto/close/wait", title);
    struct TagItem stags[5];
    BPTR file = Open(autocon, MODE_OLDFILE);

    if (file) {
        stags[0].ti_Tag = SYS_Input;
        stags[0].ti_Data = file;
        stags[1].ti_Tag = SYS_Output;
        stags[1].ti_Data = 0;
        stags[2].ti_Tag = SYS_Asynch;
        stags[2].ti_Data = TRUE;
        stags[3].ti_Tag = SYS_UserShell;
        stags[3].ti_Data = TRUE;
        stags[4].ti_Tag = TAG_END;
        return System(command, stags);
    }

    return(WINDOWFAIL);
}


