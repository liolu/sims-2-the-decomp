/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"
#include "nds_regs.h"

extern u8 gGame;
extern u8 data_027e1ec8;
typedef struct {
    u8 pad[0xfc];
    u32 f;
} G1;
extern G1 NNS_G3dGlb;

void NNS_G3dGeBufferOP_N(u32, const u32 *, u32);
void NNS_G3dGlbSetBaseScale(void *);
void NNS_G3dGlbSetBaseTrans(void *);
void MTX_ScaleApply44(void *, void *, s32, s32, s32);
void NNS_G3dGlbPolygonAttr(s32, s32, s32, s32, s32, s32);
void NNS_G3dGlbFlushP(void);
void NNS_G3dGeFlushBuffer(void);
void Mtx_SetRotation();
void MTX_Identity44_();
void MTX_Copy44To33_();

static inline u8 *ylink(u8 *r3) {
    s32 off = *(volatile u16 *) (r3 + 0xe);
    u8 *p   = r3 + off;
    return r3 + *(volatile s32 *) (p + 0xc);
}

/* Sends a bounding box test to the 3D processor to find out whether the door is visible. */
void CActorMapExit_StartBoxTest(CActorMapExit *self) {
    u8 cmdBuffer[0x28];
    u8 *resource;
    u8 *modelInfo;
    u8 *resource2;
    s32 boxScale;
    s32 menuType;
    s32 *scaleVec;
    s32 *posVec;

    menuType = *(s32 *) &gGame;
    menuType = *(s32 *) (menuType + 0xda8);
    if (menuType != 0) {
        menuType = *(s32 *) (menuType + 4);
    } else {
        menuType = 0x32;
    }
    if (menuType != 2) {
        return;
    }
    if (self->type == 3) {
        return;
    }
    if (self->type == 1) {
        return;
    }
    resource                    = self->modelData;
    modelInfo                   = ylink(resource);
    *(s16 *) (cmdBuffer + 0x12) = *(s16 *) (modelInfo + 0x32);
    modelInfo                   = ylink(resource);
    *(s16 *) (cmdBuffer + 0x14) = *(s16 *) (modelInfo + 0x34);
    modelInfo                   = ylink(resource);
    *(s16 *) (cmdBuffer + 0x16) = *(s16 *) (modelInfo + 0x36);
    modelInfo                   = ylink(resource);
    *(s16 *) (cmdBuffer + 0xc)  = *(s16 *) (modelInfo + 0x2c);
    modelInfo                   = ylink(resource);
    *(s16 *) (cmdBuffer + 0xe)  = *(s16 *) (modelInfo + 0x2e);
    modelInfo                   = ylink(resource);
    *(s16 *) (cmdBuffer + 0x10) = *(s16 *) (modelInfo + 0x30);
    *(s32 *) (cmdBuffer)        = 3;
    NNS_G3dGeBufferOP_N(0x10, (const u32 *) (cmdBuffer), 1);
    NNS_G3dGeBufferOP_N(0x15, 0, 0);
    *(s32 *) (cmdBuffer + 0x4) = 2;
    NNS_G3dGeBufferOP_N(0x10, (const u32 *) (cmdBuffer + 0x4), 1);
    resource2                   = self->modelData;
    modelInfo                   = ylink(resource2);
    boxScale                    = *(s32 *) (modelInfo + 0x38);
    *(s32 *) (cmdBuffer + 0x18) = boxScale;
    *(s32 *) (cmdBuffer + 0x1c) = boxScale;
    *(s32 *) (cmdBuffer + 0x20) = boxScale;
    NNS_G3dGlbSetBaseScale(cmdBuffer + 0x18);
    NNS_G3dGlbSetBaseTrans((u8 *) &self->pos.x);
    if (self->transformDirty == 1) {
        self->transformDirty = 0;
        MTX_Identity44_((u8 *) self + 0x9c);
        scaleVec = (s32 *) &self->scale.x;
        MTX_ScaleApply44((u8 *) self + 0x9c, (u8 *) self + 0x9c, scaleVec[0], scaleVec[1], scaleVec[2]);
        Mtx_SetRotation((u8 *) self + 0x9c, (u8 *) &self->rot.x);
        posVec       = (s32 *) &self->pos.x;
        self->unk_CC = posVec[0];
        self->unk_D0 = posVec[1];
        self->unk_D4 = posVec[2];
    }
    MTX_Copy44To33_((u8 *) self + 0x9c, &data_027e1ec8);
    NNS_G3dGlb.f = NNS_G3dGlb.f & ~0xa4;
    NNS_G3dGlbPolygonAttr(1, 0, 3, 0, 0, 0x3000);
    *(s32 *) (cmdBuffer + 0x8) = 0;
    NNS_G3dGeBufferOP_N(0x40, (const u32 *) (cmdBuffer + 0x8), 1);
    NNS_G3dGeBufferOP_N(0x41, 0, 0);
    NNS_G3dGlbFlushP();
    NNS_G3dGeFlushBuffer();
    *(volatile u32 *) REG_BOX_TEST = *(u32 *) (cmdBuffer + 0xc);
    *(volatile u32 *) REG_BOX_TEST = *(u32 *) (cmdBuffer + 0x10);
    *(volatile u32 *) REG_BOX_TEST = *(u32 *) (cmdBuffer + 0x14);
    self->unk_20D                  = 1;
    self->boxTestPending           = 1;
}
