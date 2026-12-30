#include "m2c.h"

/* Connects the message link (actor +0x128) to its controller manager. */
void ControllerLink_Set(s32 *link, s32 manager) {
    *link = manager;
}
