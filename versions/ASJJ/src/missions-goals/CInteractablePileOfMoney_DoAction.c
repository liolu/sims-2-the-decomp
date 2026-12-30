/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

extern u8 gScreen;
extern s32 gState;
extern u8 gWorld;

u32 Random_GetUpTo(u32 n);
void State_SetFlag(s32 a, s32 b, s32 c);
void Actor_PushController(void *obj, s32 kind, void *buf, s32 zero);
void ControllerParams_Dtor(void *p);
void CAnimationControllerParams_Ctor(void *p);
void CCoreStateControllerParams_Ctor(void *p);
void CGradualLookAtControllerParams_Ctor(void *p);
void CWaitForControllerParams_Ctor(void *p);
void CWaypointControllerParams_Ctor(void *p);
void CMoneyControllerParams_Ctor(void *p);

typedef struct {
    volatile s32 s1[2];
    volatile s32 v1[3];
    volatile s32 v2[3];
    u8 buf20[0x3c];
    u8 buf5c[0x1c];
    u8 buf78[0x30];
    u8 bufA8[0x34];
    u8 bufDC[0x14];
    u8 bufF0[0x4c];
} Fr;

/* Takes 100 money from the vault pallet with an animation; 10% risk, plus more if the last theft is under 24 h
 * old, of setting flag 0x55 (probably the alarm). */
s32 CInteractablePileOfMoney_DoAction(u8 *self) {
    Fr frame;
    u8 *state;
    s32 lastTheft;
    s32 now;
    s32 elapsed;
    u8 *player;
    s32 *posPtr;
    s32 t0, t1, t2;

    state                   = *(u8 **) &gState;
    now                     = *(s32 *) (state + 0x4814);
    lastTheft               = *(s32 *) (state + 0x40);
    *(s32 *) (state + 0x40) = now;
    elapsed                 = now - lastTheft;
    if (Random_GetUpTo(100) < 10 || (elapsed < 0x15180 && (s32) Random_GetUpTo(0x5460) > elapsed / 4)) {
        State_SetFlag(gState, 0x55, 1);
        return 6;
    }
    player = *(u8 **) (*(u8 **) &gWorld + 0xf8);
    CAnimationControllerParams_Ctor(frame.buf20);
    CCoreStateControllerParams_Ctor(frame.buf5c);
    CGradualLookAtControllerParams_Ctor(frame.buf78);
    CWaitForControllerParams_Ctor(frame.bufF0);
    CWaypointControllerParams_Ctor(frame.bufA8);
    CMoneyControllerParams_Ctor(frame.bufDC);
    if (*(s32 *) &gScreen == 0) {
        *(s32 *) &gScreen = 1;
    } else {
        *(s32 *) &gScreen = 0;
    }
    *(s32 *) (frame.buf5c + 0x10) = 0;
    Actor_PushController(player, 0x26, frame.buf5c, 0);
    *(u16 *) (frame.buf20 + 0x30) = 0;
    *(u8 *) (frame.buf20 + 0x33)  = 1;
    Actor_PushController(player, 3, frame.buf20, 0);
    *(s32 *) (frame.bufDC + 0x10) = 100;
    Actor_PushController(player, 0x4a, frame.bufDC, 0);
    *(u16 *) (frame.buf20 + 0x30) = 0x52;
    *(u8 *) (frame.buf20 + 0x33)  = 0;
    Actor_PushController(player, 3, frame.buf20, 0);
    posPtr                        = (s32 *) &((CInteractablePileOfMoney *) self)->actor->pos.x;
    t0                            = posPtr[0];
    frame.v1[0]                   = t0;
    *(s32 *) (frame.buf78 + 0x10) = t0;
    t1                            = posPtr[1];
    frame.v1[1]                   = t1;
    *(s32 *) (frame.buf78 + 0x14) = t1;
    t2                            = posPtr[2];
    frame.v1[2]                   = t2;
    *(s32 *) (frame.buf78 + 0x18) = t2;
    *(u16 *) (frame.buf78 + 0x1c) = 7;
    Actor_PushController(player, 0x10, frame.buf78, 0);
    posPtr                        = (s32 *) &((CInteractablePileOfMoney *) self)->actor->pos.x;
    t0                            = posPtr[0];
    frame.v2[0]                   = t0;
    *(s32 *) (frame.bufA8 + 0x10) = t0;
    t1                            = posPtr[1];
    frame.v2[1]                   = t1;
    *(s32 *) (frame.bufA8 + 0x14) = t1;
    t2                            = posPtr[2];
    frame.s1[0]                   = 0xa000;
    frame.s1[1]                   = 0xa000;
    *(s32 *) (frame.bufA8 + 0x24) = 0xa000;
    frame.v2[2]                   = t2;
    *(s32 *) (frame.bufA8 + 0x18) = t2;
    Actor_PushController(player, 0x1b, frame.bufA8, 0);
    if (*(s32 *) &gScreen == 0) {
        *(s32 *) &gScreen = 1;
    } else {
        *(s32 *) &gScreen = 0;
    }
    ControllerParams_Dtor(frame.bufDC);
    ControllerParams_Dtor(frame.bufA8);
    ControllerParams_Dtor(frame.bufF0);
    ControllerParams_Dtor(frame.buf78);
    ControllerParams_Dtor(frame.buf5c);
    ControllerParams_Dtor(frame.buf20);
    return 6;
}
