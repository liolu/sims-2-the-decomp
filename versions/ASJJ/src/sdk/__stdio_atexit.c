#include "m2c.h"

/* Empty function called on the first write to a file; in the C library it registers the flushing of files at exit. */
void __stdio_atexit(void) {}
