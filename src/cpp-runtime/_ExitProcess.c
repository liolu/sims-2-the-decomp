#include "m2c.h"

M2C_UNK sys_exit();

/* Ends the program by handing control to the debugger exit (sys_exit). */
void _ExitProcess(void) {
    sys_exit();
}
