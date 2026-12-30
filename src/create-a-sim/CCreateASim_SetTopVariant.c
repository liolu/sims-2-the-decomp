/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct FuncOv0030214A2ECObj {
    u8 unk_00[0x48];
    s32 unk_48[11];
    u16 unk_74;
    u16 unk_76;
} FuncOv0030214A2ECObj;

s32 CActorHero_GetPartBaseNode(s32);
void CActorHero_SetPartNode(s32, s32, s32);

/* Shows variant topVariant of the top model (part 1) of the displayed Sim, adding it to the base node of that
 * part. */
void CCreateASim_SetTopVariant(void *self, s32 topVariant) {
    FuncOv0030214A2ECObj *obj = self;
    s32 baseNode;
    u32 gender;
    baseNode   = CActorHero_GetPartBaseNode(1);
    gender     = obj->unk_76;
    topVariant = topVariant + baseNode;
    CActorHero_SetPartNode(obj->unk_48[gender], 1, (u8) topVariant);
}
