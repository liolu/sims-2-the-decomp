/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Vec2_020347e8 {
    s32 x;
    s32 y;
} Vec2_020347e8;

typedef struct Child020347e8 {
    s32 unk0[5];
    s32 unk14;
} Child020347e8;

typedef struct Unk020347e8 {
    s32 unk0;
    Child020347e8 *child;
    u8 unk8[0x70];
    u16 unk78;
} Unk020347e8;

extern u32 *gState;
void CBasePlayerController_UpdateMovement(void *);
void CBasePlayerController_UpdateModelSwap(void *);

/* Every frame: normal movement if the controls are not locked (State flag 0x80), then model swap if +0x78 is not
 * zero. */
void CBasePlayerController_Update(Unk020347e8 *self) {
    if (!(*gState & 0x80)) {
        CBasePlayerController_UpdateMovement(self);
    } else {
        volatile Vec2_020347e8 zeroVec;
        zeroVec.x          = 0;
        zeroVec.y          = 0;
        self->child->unk14 = 0;
    }
    if (self->unk78 == 0) {
        return;
    }
    CBasePlayerController_UpdateModelSwap(self);
}
