#include "m2c.h"

/* Clears the link to the controller manager, which stops message delivery. */
void ControllerLink_Clear(s32 *link) {
    *link = 0;
}
