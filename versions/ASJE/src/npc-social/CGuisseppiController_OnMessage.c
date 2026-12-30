/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"
typedef struct {
    u16 a[7];
} H7;
typedef struct {
    H7 h;
    u16 pad;
} H8;
typedef struct {
    u8 p0[4];
    u8 *f4;
    u8 p8[0x2c];
    u8 f34;
    u8 p35[3];
    s32 f38;
    u8 p3c[8];
    s32 f44;
} Obj;
typedef struct {
    u8 p0[0xf4];
    s32 f_f4;
    u8 pf8[4];
    s32 f_fc;
} Sc;
typedef struct {
    u16 a;
    u8 b;
    u8 pad;
    s32 c, d, e, f;
    u8 g;
} Cp;
void CControllerManager_KillChildren(u8 *, Obj *);
s32 CControllerManager_HasController(u8 *, s32, Obj *);
s32 CControllerManager_IsControllerActive(u8 *, s32, s32);
void CActorMapExit_Open(void *);
void Actor_AddController(u8 *, s32, u8 *, Obj *);
void Actor_PushController(u8 *, s32, u8 *, Obj *);
void ControllerParams_Dtor(u8 *);
void CControllerManager_SendMessage(u8 *, s32, u8 *, s32);
void CRandomWalkControllerParams_Ctor(u8 *);
void CAnimationControllerParams_Ctor(u8 *);
void CGuisseppiController_StartLookAtObject(Obj *);
s32 CGuisseppiController_StartLeaveByDoor(Obj *, s32);
s32 CGuisseppiController_StartConversation(Obj *, s32);
s32 CGuisseppiController_StartUseObject(Obj *, s32);
s32 CGuisseppiController_OnReachObject(Obj *, s32);
void CSocialControllerParams_Ctor(u8 *);
void CNPCConverseControllerParams_Ctor(u8 *);
s32 Random_Chance(s32);
s32 Random_GetRange(s32, s32);
s32 Npc_GetVoiceSound(u8 *, s32);
void CScene_PlayMusic(s32);
void Bubble_Show(u8 *, u8 *, s32, u16, s32);
void ModelAnim_Stop(u8 *);
void Sound_PlayAt(s32, u8 *);
extern s32 data_0211d654[];
extern H7 data_02130490;
extern u8 *gState;
extern Sc *gWorld;

/* Hotel NPC reactions: 8 meeting, 0xB conversation, 0xD use an object, 0x1F leave, 0x57 object reached, 0x5E
 * change the music, 0x5F mood. */
s32 CGuisseppiController_OnMessage(Obj *self, s32 message, s32 data) {
    u8 walkParams[0x28];
    u8 socialParams[0x18];
    u8 walkParams2[0x28];
    u8 converseParams[0x14];
    Cp copiedParams;
    H8 moodAnims;
    u8 animParams[0x40];
    u8 *g;
    s32 idx, scratch, b;
    u8 *q, *pp;
    switch (message) {
        case 3:
            if (self->f34 == 0 && self->f38 == 0) {
                CControllerManager_KillChildren(self->f4 + 0xe0, self);
                CRandomWalkControllerParams_Ctor(walkParams);
                Actor_AddController(self->f4, 10, walkParams, self);
                self->f34 = 1;
                ControllerParams_Dtor(walkParams);
            } else {
                if (CControllerManager_HasController(self->f4 + 0xe0, 3, self) == 0) {
                    CControllerManager_SendMessage((u8 *) data + 0x128, 3, 0, 2);
                }
            }
            return 0;
        case 4:
            return 0;
        case 8:
            if (*(u16 *) ((u8 *) data + 0xc) == 1) {
                CSocialControllerParams_Ctor(socialParams);
                CControllerManager_KillChildren(self->f4 + 0xe0, self);
                ModelAnim_Stop(self->f4 + 0x14c);
                ((CSocialControllerParams *) socialParams)->unk_10 = 0;
                ((CSocialControllerParams *) socialParams)->unk_14 = 0;
                Actor_PushController(self->f4, 0xd, socialParams, self);
                ControllerParams_Dtor(socialParams);
            }
            return 0;
        case 0xb:
            return CGuisseppiController_StartConversation(self, data);
        case 0xd:
            return CGuisseppiController_StartUseObject(self, data);
        case 0xa:
            CControllerManager_SendMessage((u8 *) data + 0x128, 0xc, self->f4, 2);
            return 0;
        case 5:
            self->f38 = 0x64;
            return 0;
        case 0x1e:
            if (CControllerManager_HasController(self->f4 + 0xe0, 0x18, 0) != 0) {
                return 0;
            }
            CControllerManager_KillChildren(self->f4 + 0xe0, self);
            CRandomWalkControllerParams_Ctor(walkParams2);
            Actor_AddController(self->f4, 10, walkParams2, self);
            CNPCConverseControllerParams_Ctor(converseParams);
            ((CNPCConverseControllerParams *) converseParams)->partner = data;
            Actor_PushController(self->f4, 0x17, converseParams, self);
            ControllerParams_Dtor(converseParams);
            ControllerParams_Dtor(walkParams2);
            return 0;
        case 0x1f:
            return CGuisseppiController_StartLeaveByDoor(self, data);
        case 0xe:
            copiedParams.a = ((Cp *) data)->a;
            copiedParams.b = ((Cp *) data)->b;
            copiedParams.c = ((Cp *) data)->c;
            copiedParams.d = ((Cp *) data)->d;
            copiedParams.e = ((Cp *) data)->e;
            copiedParams.f = ((Cp *) data)->f;
            copiedParams.g = ((Cp *) data)->g;
            Actor_PushController(self->f4, 0x20, (u8 *) &copiedParams, self);
            self->f34 = 1;
            ControllerParams_Dtor((u8 *) &copiedParams);
            return 0;
        case 0x5f:
            moodAnims.h = data_02130490;
            if (CControllerManager_IsControllerActive(self->f4 + 0xe0, 3, 0) == 0) {
                scratch = moodAnims.h.a[data];
                if (scratch != 0x135) {
                    CAnimationControllerParams_Ctor(animParams);
                    ((CAnimationControllerParams *) animParams)->animId = scratch;
                    Actor_PushController(self->f4, 3, animParams, self);
                    ControllerParams_Dtor(animParams);
                }
                Bubble_Show(self->f4 + 0x214, self->f4, 0, (u16) data, 0x3c);
                q = self->f4;
                Sound_PlayAt(Npc_GetVoiceSound(gState + 0x21dc + *(u16 *) (q + 0xa) * 0x2c, data + 4), q + 0x78);
            }
            return 2;
        case 0x57:
            return CGuisseppiController_OnReachObject(self, data);
        case 0x58:
            self->f44 = data;
            CControllerManager_KillChildren(self->f4 + 0xe0, self);
            CGuisseppiController_StartLookAtObject(self);
            return 0;
        case 0x5e:
            if (Random_Chance(0x5a) != 0) {
                idx                 = *(u16 *) (self->f4 + 0xa);
                g                   = gState + gWorld->f_f4;
                (g + 0x4000)[0x49c] = data_0211d654[idx];
            } else if (Random_Chance(0x5a) != 0) {
                scratch                            = gWorld->f_f4;
                b                                  = Random_GetRange(0, 3);
                (gState + scratch + 0x4000)[0x49c] = b;
                scratch                            = (*(volatile __typeof__(((Sc *) 0)->f_f4) *) ((u8 *) ((gWorld)) + 0xf4));
                g                                  = gState;
                q                                  = g + 0x449c;
                b                                  = q[scratch];
                pp                                 = q + scratch;
                if ((g + b * 16 + 0x4000)[0x6bb] != 0) {
                    *pp = b + 0x2a;
                } else {
                    *pp = data_0211d654[*(u16 *) (self->f4 + 0xa)];
                }
            } else {
                scratch                            = gWorld->f_f4;
                b                                  = Random_GetRange(1, 0x13);
                (gState + scratch + 0x4000)[0x49c] = b;
            }
            CScene_PlayMusic(gWorld->f_fc);
            return 0;
        case 0x26:
            CActorMapExit_Open((void *) data);
            return 2;
        default:
            return 0;
    }
}
