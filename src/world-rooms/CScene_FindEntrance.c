#include "m2c.h"

typedef struct Func0208484CObj {
    u8 unk_00[0x3C];
    s32 unk_3C;
} Func0208484CObj;

M2C_UNK RoomScripts_FindEntrance(s32);

/* Returns the requested entrance of the room's script file; a simple relay to RoomScripts_FindEntrance. */
void CScene_FindEntrance(void *self) {
    Func0208484CObj *obj = self;

    RoomScripts_FindEntrance(obj->unk_3C);
}
