/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct FuncOv003_0214a464Obj {
    u8 unk_00[0x48];
    s32 unk_48[11];
    u16 unk_74;
    u16 unk_76;
} FuncOv003_0214a464Obj;

s32 CActorHero_SetSpecialOutfit(s32, s32);

/* Makes the displayed Sim wear special outfit specialOutfit (1 or 2), or removes it with 0. */
s32 CCreateASim_SetSpecialOutfit(void *self, s32 specialOutfit) {
    FuncOv003_0214a464Obj *obj = self;

    return CActorHero_SetSpecialOutfit(obj->unk_48[obj->unk_76], specialOutfit);
}
