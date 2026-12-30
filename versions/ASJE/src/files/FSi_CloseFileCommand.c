#include "m2c.h"

/* File close command of the file system: nothing to do for a normal archive, returns 0 (success). */
s32 FSi_CloseFileCommand(void) {
    return 0;
}
