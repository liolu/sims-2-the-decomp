/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct FuncOv0030214A364Obj {
    u8 unk_00[0x48];
    s32 unk_48[11];
    u16 unk_74;
    u16 unk_76;
} FuncOv0030214A364Obj;

s32 CActorHero_GetPartBaseNode(s32);
void CActorHero_SetPartNode(s32, s32, s32);

/* Shows variant bottomVariant of the bottom model (part 2) of the displayed Sim, adding it to the base node of
 * that part. */
void CCreateASim_SetBottomVariant(void *self, s32 bottomVariant) {
    FuncOv0030214A364Obj *obj = self;
    s32 baseNode;
    u32 gender;
    baseNode      = CActorHero_GetPartBaseNode(2);
    gender        = obj->unk_76;
    bottomVariant = bottomVariant + baseNode;
    CActorHero_SetPartNode(obj->unk_48[gender], 2, (u8) bottomVariant);
}
