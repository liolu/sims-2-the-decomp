#include "classes.h"
#include "m2c.h"

M2C_UNK RoomScripts_FindEntrance(s32);

/* Returns the requested entrance of the room's script file; a simple relay to RoomScripts_FindEntrance. */
void CScene_FindEntrance(CScene *self) {
    RoomScripts_FindEntrance(self->scripts);
}
