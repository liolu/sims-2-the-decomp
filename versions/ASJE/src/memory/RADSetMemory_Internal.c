/* compiler: 1.2/sp2p3 -nointerworking */
#include "m2c.h"

extern void *gRadAlloc;
extern void *gRadFree;

/* Registers the allocation (gRadAlloc) and release (gRadFree) functions used by radmalloc and radfree. */
void RADSetMemory_Internal(void *allocFunc, void *freeFunc) {
    gRadAlloc = allocFunc;
    gRadFree  = freeFunc;
}
