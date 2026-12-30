/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"
/* CGhostController_OnMessage: switch on arg1 (0x1F, 0x0E, 0x57), dead stack copies kept in a frame array */
extern void CWaypointControllerParams_Ctor(void *p);
extern void CKillControllerParams_Ctor(void *p, s32 z);
extern void CControllerManager_KillChildren(void *a, void *b);
extern void Actor_PushController(void *a, s32 b, void *c, void *d);
extern s32 CActor_GetBasicAnim(void *a, s32 b);
extern void Actor_PlayAnim(void *a, s32 b, s32 c, s32 d, s32 e);
extern void ControllerParams_Dtor(void *p);
extern void CControllerManager_SendMessage(void *a, s32 b, void *c, s32 d);

/* Ghost reactions: 0x1F leave the room, 0xE use the fridge (controller 0x20), 0x57 fridge reached, then sends it
 * message 0xA. */
s32 CGhostController_OnMessage(void *self, s32 message, void *data) {
    u8 paramsBuf[0x70];
    s32 coord;
    u8 *bytes = (u8 *) self;

    switch (message) {
        case 0x1F:
            CWaypointControllerParams_Ctor(paramsBuf + 0xc);
            coord                                                     = ((s32 *) data)[0];
            *(s32 *) (paramsBuf + 0x0)                                = coord;
            ((CWaypointControllerParams *) (paramsBuf + 0xC))->unk_10 = coord;
            coord                                                     = ((s32 *) data)[1];
            *(s32 *) (paramsBuf + 0x4)                                = coord;
            ((CWaypointControllerParams *) (paramsBuf + 0xC))->unk_14 = coord;
            coord                                                     = ((s32 *) data)[2];
            *(s32 *) (paramsBuf + 0x8)                                = coord;
            ((CWaypointControllerParams *) (paramsBuf + 0xC))->unk_18 = coord;
            CKillControllerParams_Ctor(paramsBuf + 0x40, coord);
            CControllerManager_KillChildren(((u8 *) ((CGhostController *) bytes)->actor) + 0xe0, self);
            Actor_PushController(((CGhostController *) bytes)->actor, 0x1e, paramsBuf + 0x40, self);
            Actor_PlayAnim(((CGhostController *) bytes)->actor, CActor_GetBasicAnim(((CGhostController *) bytes)->actor, 0), 1,
                           1, 0);
            Actor_PushController(((CGhostController *) bytes)->actor, 0x1b, paramsBuf + 0xc, self);
            ControllerParams_Dtor(paramsBuf + 0x40);
            ControllerParams_Dtor(paramsBuf + 0xc);
            return 0;
        case 0xE:
            ((CWaypointControllerParams *) (paramsBuf + 0xC))->unk_4C = *(u16 *) data;
            ((CWaypointControllerParams *) (paramsBuf + 0xC))->unk_4E = ((u8 *) data)[2];
            ((CWaypointControllerParams *) (paramsBuf + 0xC))->unk_50 = *(s32 *) ((u8 *) data + 4);
            ((CWaypointControllerParams *) (paramsBuf + 0xC))->unk_54 = *(s32 *) ((u8 *) data + 8);
            ((CWaypointControllerParams *) (paramsBuf + 0xC))->unk_58 = *(s32 *) ((u8 *) data + 0xc);
            ((CWaypointControllerParams *) (paramsBuf + 0xC))->unk_5C = *(s32 *) ((u8 *) data + 0x10);
            ((CWaypointControllerParams *) (paramsBuf + 0xC))->unk_60 = ((u8 *) data)[0x14];
            Actor_PushController(((CGhostController *) bytes)->actor, 0x20, paramsBuf + 0x58, self);
            ((CGhostController *) bytes)->unk_34 = 1;
            ControllerParams_Dtor(paramsBuf + 0x58);
            return 0;
        case 0x57:
            ((CGhostController *) bytes)->fridge = data;
            if (((CGhostController *) bytes)->fridge->user != 0) {
                return 2;
            }
            ((CGhostController *) bytes)->fridge->user = ((CGhostController *) bytes)->actor;
            ((CGhostController *) bytes)->actor->user  = ((CGhostController *) bytes)->fridge;
            CControllerManager_KillChildren(((u8 *) ((CGhostController *) bytes)->actor) + 0xe0, self);
            CControllerManager_SendMessage(((u8 *) ((CGhostController *) bytes)->fridge) + 0x128, 0xa,
                                           ((CGhostController *) bytes)->actor, 2);
            return 2;
        default:
            return 0;
    }
}
