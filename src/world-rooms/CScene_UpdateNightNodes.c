/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

u16 Room_GetNightNodes(s32);
s32 State_IsRaining(s32);
s32 CollisionFade_SetSpecialNodes(void *, u8, s32, s32);
void NNS_G3dMdlSetMdlAlpha(void *, u32, u32);
extern s32 gState;

static inline void *GetMdl(u8 *set) {
    return set + *(s32 *) (set + *(u16 *) (set + 0xe) + 0xc);
}

/* At night shows only two parts of the scenery (Room_GetNightNodes); by day, sets the transparency of a material
 * of model 1 in rooms 2 and 20. */
void CScene_UpdateNightNodes(CScene *self) {
    s32 nodes;
    if (Room_GetNightNodes(self->roomId) != 0xFFFF) {
        nodes = Room_GetNightNodes(self->roomId);
        CollisionFade_SetSpecialNodes(self->secondFade, nodes & 0xff, nodes >> 8, State_IsRaining(gState));
        return;
    }
    if (State_IsRaining(gState) != 0) {
        return;
    }
    if (self->roomId == 20) {
        NNS_G3dMdlSetMdlAlpha(GetMdl(*(u8 **) (self->secondModel + 0x1a8)), 10, 0);
    } else if (self->roomId == 2) {
        NNS_G3dMdlSetMdlAlpha(GetMdl(*(u8 **) (self->secondModel + 0x1a8)), 13, 0);
    }
}
