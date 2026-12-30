/* compiler: 1.2/sp2p3 */
#include "m2c.h"
typedef struct Obj {
    void *vtbl;
    u8 *actor;
    u8 unk8[0x2c];
    u8 unk34;
    u8 unk35;
    u8 unk36;
    u8 unk37;
    s32 unk38;
    u8 unk3C[8];
    u8 unk44;
    u8 unk45;
    u8 unk46;
} Obj;
typedef struct Vec2 {
    s32 x;
    s32 y;
} Vec2;
typedef struct Msg3 {
    u8 unk0[0x10];
    s32 unk10;
    u8 unk14[0x1c];
    u16 unk30;
    u8 unk32[0xa];
} Msg3;
typedef struct MsgD {
    u8 unk0[0x10];
    s32 unk10;
    s32 unk14;
} MsgD;
typedef struct MsgA {
    u8 unk0[0x20];
    s32 unk20;
    u8 unk24;
    u8 unk25[3];
} MsgA;
typedef struct Msg17 {
    u8 unk0[0x10];
    s32 unk10;
} Msg17;
typedef struct Icon {
    s32 unk0[10];
} Icon;
void CControllerManager_KillChildren(void *, void *);
void Actor_AddController(void *, s32, void *, void *);
void Actor_PushController(void *, s32, void *, void *);
void ControllerParams_Dtor(void *);
void CControllerManager_SendMessage(void *, s32, void *, s32);
void CRandomWalkControllerParams_Ctor(void *);
void CAnimationControllerParams_Ctor(void *);
s32 CCowController_RestartWander(Obj *, s32);
s32 CCowController_StartTipping(Obj *, s32);
void CSocialControllerParams_Ctor(void *);
void CNPCConverseControllerParams_Ctor(void *);
void ModelAnim_Stop(void *);
void ModelRes_SetImage(void *, void *);
void TexImage_LoadRawWithPalette(void *, s32, s32, s32, s32);
void TexImage_Dtor(void *);
void TexImage_Ctor(void *, s32);

/* Cow reactions: 0x4A tip it over, 0x5B fall animations, 0x5A with chocolate (0x13E) changes its skin (file
 * 0x7FB), 8 encounter. */
s32 CCowController_OnMessage(Obj *self, s32 code, s32 arg) {
    volatile Vec2 speed;
    Msg3 animParams;
    MsgD socialParams;
    MsgA walkParams;
    Msg17 converseParams;
    Icon skinImage;
    switch (code) {
        case 3:
            return CCowController_RestartWander(self, arg);
        case 0x5b:
            if (*(u16 *) (self->actor + 0xa) == 0x35 && self->unk46 == 0) {
                self->unk46 = 1;
                CAnimationControllerParams_Ctor(&animParams);
                if (self->unk44 != 0) {
                    animParams.unk30 = 0x9f;
                } else {
                    animParams.unk30 = 0xa2;
                }
                Actor_PushController(self->actor, 3, &animParams, 0);
                if (self->unk44 != 0) {
                    animParams.unk30 = 0xa0;
                } else {
                    animParams.unk30 = 0xa3;
                }
                Actor_PushController(self->actor, 3, &animParams, 0);
                if (self->unk44 != 0) {
                    animParams.unk30 = 0x9e;
                } else {
                    animParams.unk30 = 0xa1;
                }
                animParams.unk10 = 0x48;
                Actor_PushController(self->actor, 3, &animParams, 0);
                ControllerParams_Dtor(&animParams);
            }
            self->unk36 = 0;
            return 0;
        case 8:
            if (*(u16 *) ((u8 *) arg + 0xc) == 1) {
                CSocialControllerParams_Ctor(&socialParams);
                CControllerManager_KillChildren(self->actor + 0xe0, self);
                ModelAnim_Stop(self->actor + 0x14c);
                socialParams.unk10 = 0;
                socialParams.unk14 = 0;
                Actor_PushController(self->actor, 0xd, &socialParams, self);
                ControllerParams_Dtor(&socialParams);
            }
            return 0;
        case 10:
            CControllerManager_SendMessage((u8 *) arg + 0x128, 0xc, self->actor, 2);
            return 0;
        case 5:
            self->unk38 = 0x64;
            return 0;
        case 0x1e:
            CControllerManager_KillChildren(self->actor + 0xe0, self);
            CRandomWalkControllerParams_Ctor(&walkParams);
            walkParams.unk24 = 0;
            speed.x          = 0x4cc;
            speed.y          = 0x4cc;
            walkParams.unk20 = 0x4cc;
            Actor_AddController(self->actor, 10, &walkParams, self);
            CNPCConverseControllerParams_Ctor(&converseParams);
            converseParams.unk10 = arg;
            Actor_PushController(self->actor, 0x17, &converseParams, self);
            ControllerParams_Dtor(&converseParams);
            ControllerParams_Dtor(&walkParams);
            return 0;
        case 0x4a:
            return CCowController_StartTipping(self, arg);
        case 0x5a:
            if (*(u16 *) (self->actor + 0xa) == 0x35 && self->unk45 == 0 && arg == 0x13e) {
                TexImage_Ctor(&skinImage, 0xffff);
                TexImage_LoadRawWithPalette(&skinImage, 0x7fb, 0x40, 0x40, 4);
                ModelRes_SetImage(self->actor + 0x1a4, &skinImage);
                self->unk45                            = 1;
                (*(u8 **) (self->actor + 0x130))[0x1e] = 1;
                TexImage_Dtor(&skinImage);
            }
            return 0;
        default:
            return 0;
    }
}
