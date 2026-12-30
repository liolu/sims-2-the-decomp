/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

extern u8 gScreen;
extern u8 gWorld;

void Actor_PushController(void *obj, s32 kind, void *buf, s32 zero);
void *Actor_FindNearestUsePoint(void *a, void *b);
void ControllerParams_Dtor(void *p);
void CGradualLookAtControllerParams_Ctor(void *p);
void CWaypointControllerParams_Ctor(void *p);
void CWaitForControllerParams_Ctor(void *p);
void CMenuSwitchControllerParams_Ctor(void *p);
s32 IInteractablePlaceable_DoAction(void *a, s32 b);

typedef struct {
    volatile s32 s1[2];
    volatile s32 v1[3];
    volatile s32 v2[3];
    u8 buf20[0x38];
    u8 buf58[0x30];
    u8 buf88[0x34];
    u8 bufBC[0x48];
} Fr;

/* "XAM Satellite Stereo": 0x1C "Examine" brings the player in front of it then opens menu 0x22 CHotelMusicMenu. */
s32 CInteractableXamStereo_DoAction(CInteractableXamStereo *self, s32 action) {
    Fr frame;
    u8 *player;
    s32 *position;
    s32 *usePoint;
    s32 t0, t1, t2;

    if (*(u8 *) ((u8 *) self + action + 0x10) == 0x1c) {
        if (*(s32 *) &gScreen == 0) {
            *(s32 *) &gScreen = 1;
        } else {
            *(s32 *) &gScreen = 0;
        }
        player            = *(u8 **) &gWorld;
        player            = *(u8 **) (player + 0xf8);
        self->actor->user = player;
        CWaitForControllerParams_Ctor(frame.bufBC);
        *(u8 **) (frame.bufBC + 0x10) = *(u8 **) (((u8 *) self) + 4);
        *(s16 *) (frame.bufBC + 0x1c) = 0;
        Actor_PushController(player, 8, frame.bufBC, 0);
        CMenuSwitchControllerParams_Ctor(frame.buf20);
        *(s32 *) (frame.buf20 + 0x10) = 0x22;
        *(u8 **) (frame.buf20 + 0x18) = *(u8 **) (((u8 *) self) + 4);
        Actor_PushController(player, 0x37, frame.buf20, 0);
        CGradualLookAtControllerParams_Ctor(frame.buf58);
        position                      = (s32 *) &self->actor->pos.x;
        t0                            = position[0];
        frame.v1[0]                   = t0;
        *(s32 *) (frame.buf58 + 0x10) = t0;
        t1                            = position[1];
        frame.v1[1]                   = t1;
        *(s32 *) (frame.buf58 + 0x14) = t1;
        t2                            = position[2];
        frame.v1[2]                   = t2;
        *(s32 *) (frame.buf58 + 0x18) = t2;
        Actor_PushController(player, 0x10, frame.buf58, 0);
        CWaypointControllerParams_Ctor(frame.buf88);
        frame.s1[0]                   = 0x1000;
        frame.s1[1]                   = 0x1000;
        *(s32 *) (frame.buf88 + 0x24) = 0x1000;
        usePoint                      = (s32 *) Actor_FindNearestUsePoint(self->actor, player + 0x78);
        position                      = usePoint + 1;
        t0                            = position[0];
        frame.v2[0]                   = t0;
        *(s32 *) (frame.buf88 + 0x10) = t0;
        t1                            = position[1];
        frame.v2[1]                   = t1;
        *(s32 *) (frame.buf88 + 0x14) = t1;
        t2                            = position[2];
        frame.v2[2]                   = t2;
        *(s32 *) (frame.buf88 + 0x18) = t2;
        Actor_PushController(player, 0x1b, frame.buf88, 0);
        if (*(s32 *) &gScreen == 0) {
            *(s32 *) &gScreen = 1;
        } else {
            *(s32 *) &gScreen = 0;
        }
        ControllerParams_Dtor(frame.buf88);
        ControllerParams_Dtor(frame.buf58);
        ControllerParams_Dtor(frame.buf20);
        ControllerParams_Dtor(frame.bufBC);
        return 6;
    }
    return IInteractablePlaceable_DoAction(self, action);
}
