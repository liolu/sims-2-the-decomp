/* compiler: 1.2/sp2p3 -nointerworking */
#include "m2c.h"

void RADSetMemory_Internal(void *a, void *b);

/* Gives Bink the game's allocation (allocFn) and free (freeFn) functions; call before opening a video. */
void RADSetMemory(void *allocFn, void *freeFn) {
    RADSetMemory_Internal(allocFn, freeFn);
}
