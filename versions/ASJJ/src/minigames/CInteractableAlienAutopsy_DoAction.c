/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

typedef struct {
    u16 type;
    u8 a;
    u8 b;
    u16 w;
    u8 c;
    u8 f0 : 1;
    u8 f1 : 1;
    u8 f2 : 1;
    u8 rest : 5;
} MsgS;
typedef union {
    MsgS s;
    s32 w[2];
} Msg;

typedef struct {
    u8 unk_00[0x28];
    u16 slot[6];
} G;

void Pocket_RemoveItemAt(u8 *a, s32 i);
void IInteractable_RemoveAction(u8 *a, s32 b);
void CAnimationControllerParams_Ctor(u8 *a);
void CGradualLookAtControllerParams_Ctor(u8 *a);
void CWaitForControllerParams_Ctor(u8 *a);
void CWaypointControllerParams_Ctor(u8 *a);
void CMenuSwitchControllerParams_Ctor(u8 *a);
void CKillControllerParams_Ctor(u8 *a);
void CActorFlagControllerParams_Ctor(u8 *a);
u8 *Mem_New(s32 size, s32 b, s32 c);
u8 *CActorObject_CtorFromId(u8 *a, s32 b);
void Actor_PushController(u8 *ctx, s32 id, u8 *obj, s32 owner);
u8 *Actor_FindNearestUsePoint(u8 *a, u8 *b);
void ControllerParams_Dtor(u8 *a);
void Game_OpenMenu();

extern G *gState;
extern GameWorld *gWorld;
extern u8 *gGame;
extern s32 gScreen;

typedef struct {
    u8 unk_00[0x10];
    u16 slot[6];
    u8 unk_1c[0x214c - 0x1c];
    s32 count;
} Bag;
s32 Pocket_FindItem(Bag *a, s32 b);

static inline s32 Has(Bag *g, s32 id) {
    return Pocket_FindItem(g, id) != 6;
}

/* Autopsy table: action 0x28 consumes a "Mummified alien" (0x131) from the pockets and plays the animation then
 * menu 21 CAlienAutopsy; action 0x5D shows the rules (text 0xBC). */
s32 CInteractableAlienAutopsy_DoAction(u8 *self, s32 action) {
    u8 frame[0x1a4];
    struct {
        u8 lo[0x10];
        Msg msg;
    } L;
    CActor *hero;
    CActorObject *prop;
    u8 *point;
    u8 *ownerPos;
    s32 posX;
    s32 posY;
    s32 posZ;
    s32 k;
    s32 rotX;
    s32 turnedY;
    s32 rotZ;
    s32 tmp;
    s32 sameRot;
    s32 isSame;

    switch (self[action + 0x10]) {
        case 0x28: {
            u8 *s = (u8 *) gState;
            s32 i;
            s32 n = *(s32 *) (s + 0x2164);
            for (i = 0; i < n; i++) {
                if (gState->slot[i] == 0x131) {
                    Pocket_RemoveItemAt((u8 *) gState + 0x18, i);
                    break;
                }
            }
        }
            if (!Has((Bag *) ((u8 *) gState + 0x18), 0x131)) {
                IInteractable_RemoveAction(self, 0x28);
            }
            hero = gWorld->player;
            CAnimationControllerParams_Ctor(frame + 0x44);
            CGradualLookAtControllerParams_Ctor(frame + 0x80);
            CWaitForControllerParams_Ctor(frame + 0x15c);
            CWaypointControllerParams_Ctor(frame + 0xb0);
            CMenuSwitchControllerParams_Ctor(frame + 0xe4);
            CKillControllerParams_Ctor(frame + 0x11c);
            CActorFlagControllerParams_Ctor(frame + 0x134);
            if (gScreen == 0) {
                gScreen = 1;
            } else {
                gScreen = 0;
            }
            ((u8 *) prop) = Mem_New(0x214, 3, 4);
            if (prop != 0) {
                ((u8 *) prop) = CActorObject_CtorFromId(((u8 *) prop), 0x32);
            }
            prop->flags &= ~1;
            *(u8 **) (frame + 0x12c) = ((u8 *) prop);
            Actor_PushController(((u8 *) hero), 0x1e, frame + 0x11c, 0);
            ((CAnimationControllerParams *) (frame + 0x44))->animId = 0x30;
            Actor_PushController(((u8 *) hero), 3, frame + 0x44, 0);
            ((CWaitForControllerParams *) (frame + 0x15C))->waitAnim = 0x2f;
            ((CWaitForControllerParams *) (frame + 0x15C))->duration = 0;
            ((CWaitForControllerParams *) (frame + 0x15C))->exitKeys = 0;
            Actor_PushController(((u8 *) hero), 8, frame + 0x15c, 0);
            ((CActorFlagControllerParams *) (frame + 0x134))->setMode  = 1;
            ((CActorFlagControllerParams *) (frame + 0x134))->flagMask = 1;
            *(u8 **) (frame + 0x144)                                   = ((u8 *) prop);
            Actor_PushController(((u8 *) hero), 0x36, frame + 0x134, 0);
            ((CAnimationControllerParams *) (frame + 0x44))->animId = 0x2e;
            Actor_PushController(((u8 *) hero), 3, frame + 0x44, 0);
            ((CMenuSwitchControllerParams *) (frame + 0xE4))->firstMenuId = 0x15;
            ((CMenuSwitchControllerParams *) (frame + 0xE4))->firstScreen = 1;
            Actor_PushController(((u8 *) hero), 0x37, frame + 0xe4, 0);
            point                                                         = *(u8 **) (self + 4);
            isSame                                                        = 0;
            ownerPos                                                      = point + 0x78;
            posX                                                          = *(s32 *) (point + 0x78);
            *(s32 *) (frame + 0x0)                                        = posX;
            ((CGradualLookAtControllerParams *) (frame + 0x80))->targetX  = posX;
            posY                                                          = *(s32 *) (ownerPos + 4);
            *(s32 *) (frame + 0x4)                                        = posY;
            ((CGradualLookAtControllerParams *) (frame + 0x80))->targetY  = posY;
            posZ                                                          = *(s32 *) (ownerPos + 8);
            *(s32 *) (frame + 0x8)                                        = posZ;
            ((CGradualLookAtControllerParams *) (frame + 0x80))->targetZ  = posZ;
            ((CGradualLookAtControllerParams *) (frame + 0x80))->faceAway = isSame;
            k                                                             = 0x199;
            *(s32 *) (L.lo + 0x4)                                         = k;
            *(s32 *) (frame + 0xc)                                        = k;
            turnedY                                                       = hero->rot.y + k;
            *(s32 *) (L.lo + 0x0)                                         = turnedY;
            rotX                                                          = hero->rot.x;
            *(s32 *) (frame + 0x40)                                       = rotX;
            *(s32 *) (frame + 0x1c)                                       = rotX;
            ((CActorFlagControllerParams *) (frame + 0x134))->unk_1C      = rotX;
            *(s32 *) (frame + 0x20)                                       = turnedY;
            ((CActorFlagControllerParams *) (frame + 0x134))->unk_20      = turnedY;
            rotZ                                                          = hero->rot.z;
            *(s32 *) (frame + 0x24)                                       = rotZ;
            ((CActorFlagControllerParams *) (frame + 0x134))->unk_24      = rotZ;
            sameRot                                                       = isSame;
            tmp                                                           = rotX;
            *(s32 *) (frame + 0x28)                                       = tmp;
            if (((CActorFlagControllerParams *) (frame + 0x134))->unk_1C == tmp) {
                tmp                     = hero->rot.y;
                *(s32 *) (frame + 0x2c) = tmp;
                if (((CActorFlagControllerParams *) (frame + 0x134))->unk_20 == tmp) {
                    sameRot = 1;
                }
            }
            if (sameRot != 0) {
                tmp                     = hero->rot.z;
                *(s32 *) (frame + 0x30) = tmp;
                if (((CActorFlagControllerParams *) (frame + 0x134))->unk_24 == tmp) {
                    isSame = 1;
                }
            }
            if (isSame == 0) {
                tmp                     = ((CActorFlagControllerParams *) (frame + 0x134))->unk_1C;
                *(s32 *) (frame + 0x34) = tmp;
                hero->rot.x             = tmp;
                tmp                     = ((CActorFlagControllerParams *) (frame + 0x134))->unk_20;
                *(s32 *) (frame + 0x38) = tmp;
                hero->rot.y             = tmp;
                tmp                     = ((CActorFlagControllerParams *) (frame + 0x134))->unk_24;
                *(s32 *) (frame + 0x3c) = tmp;
                hero->rot.z             = tmp;
                hero->transformDirty    = 1;
            }
            Actor_PushController(((u8 *) hero), 0x10, frame + 0x80, 0);
            point                   = Actor_FindNearestUsePoint(*(u8 **) (self + 4), ((u8 *) hero) + 0x78);
            posX                    = *(s32 *) (point + 4);
            *(s32 *) (frame + 0x10) = posX;
            ((CWaypointControllerParams *) (frame + 0xB0))->unk_10        = posX;
            posY                                                          = *(s32 *) (point + 8);
            *(s32 *) (frame + 0x14)                                       = posY;
            ((CWaypointControllerParams *) (frame + 0xB0))->unk_14        = posY;
            posZ                                                          = *(s32 *) (point + 0xc);
            ((CWaypointControllerParams *) (frame + 0xB0))->unk_2E        = 1;
            *(s32 *) (frame + 0x18)                                       = posZ;
            ((CWaypointControllerParams *) (frame + 0xB0))->unk_18        = posZ;
            k                                                             = 0x1000;
            *(s32 *) (L.lo + 0x8)                                         = k;
            *(s32 *) (L.lo + 0xc)                                         = k;
            ((CWaypointControllerParams *) (frame + 0xB0))->arrivalRadius = k;
            Actor_PushController(((u8 *) hero), 0x1b, frame + 0xb0, 0);
            if (gScreen == 0) {
                gScreen = 1;
            } else {
                gScreen = 0;
            }
            ControllerParams_Dtor(frame + 0x134);
            ControllerParams_Dtor(frame + 0x11c);
            ControllerParams_Dtor(frame + 0xe4);
            ControllerParams_Dtor(frame + 0xb0);
            ControllerParams_Dtor(frame + 0x15c);
            ControllerParams_Dtor(frame + 0x80);
            ControllerParams_Dtor(frame + 0x44);
            return 6;
        case 0x5d:
            L.msg.s.f0   = 0;
            L.msg.s.f1   = 0;
            L.msg.s.c    = 0x3f;
            L.msg.s.w    = 0x58;
            L.msg.s.f2   = 0;
            L.msg.s.type = 0xbc;
            L.msg.s.a    = 0;
            L.msg.s.b    = 0;
            Game_OpenMenu(gGame, 0xe, 1, gWorld->player, L.msg.w[0], L.msg.w[1]);
            return 6;
        default:
            return 0;
    }
}
