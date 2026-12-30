#include "classes.h"
#include "m2c.h"

/* Returns the script file of the room (RoomScripts, +0x3C). */
s32 CScene_GetScripts(CScene *self) {
    return self->scripts;
}
