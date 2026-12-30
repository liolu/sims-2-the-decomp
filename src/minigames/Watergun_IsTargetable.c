/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct FuncOv018_02149B8CObj {
    u8 unk_00[0xA];
    u16 unk_0A;
    u16 unk_0C;
    u8 unk_0E[0x122];
    s32 unk_130;
} FuncOv018_02149B8CObj;

/* Returns 1 if actor actor can be targeted with the water gun: interaction at +0x130, character (type 2) or fire
 * (object 0x104). */
s32 Watergun_IsTargetable(void *actor) {
    FuncOv018_02149B8CObj *obj = (FuncOv018_02149B8CObj *) actor;

    if (obj->unk_130 != 0 || (obj->unk_0C == 0xB && obj->unk_0A == 0x104) || obj->unk_0C == 2) {
        return 1;
    }
    return 0;
}
