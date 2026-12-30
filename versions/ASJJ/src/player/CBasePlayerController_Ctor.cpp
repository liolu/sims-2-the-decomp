/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct Arg {
    s32 unk_00;
    s32 unk_04;
};

struct Obj {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3(s32 a);
    u8 pad_04[0xC];
    u16 unk_10;
    u8 pad_12[6];
    u8 sub[0x10]; /* 0x18 */
    s32 unk_28;
    s32 unk_2C;
    u8 unk_30;
    u8 unk_31;
    u8 unk_32;
    u8 unk_33;
    char name[0x44]; /* 0x34 */
    u16 unk_78;
    u16 unk_7A;
    u16 unk_7C;
    u16 unk_7E;
    s32 unk_80;
};

extern "C" {
/* Compiler intrinsic: with a constant size it is expanded inline as a byte pair loop. */
void *__memcpy(void *dst, const void *src, u32 size);

void CController_Ctor(void *, void *, void *);
void ControllerParams_Ctor(void *);
void ControllerParams_SetType(void *, s32);
extern u8 CBasePlayerController_vtable[];
extern u32 *gState;
extern char data_02130f9c[]; /* "EMPTY STRING" */

/* Constructs controller 7: unlocks the controls (State 0x80), camera-relative movement (+0x31 = 1), animations
 * +0x7A to +0x7E = 4, 5, 6. */
Obj *CBasePlayerController_Ctor(Obj *self, Arg *createInfo) {
    u8 *params;

    CController_Ctor(self, createInfo, self->sub);
    params          = self->sub;
    *(void **) self = CBasePlayerController_vtable;
    ControllerParams_Ctor(params);
    ControllerParams_SetType(params, 7);
    self->unk_10 = 7;
    self->f3(createInfo->unk_04);
    self->unk_30 = 0;
    *gState &= ~0x80;
    self->unk_31 = 1;
    self->unk_28 = 0;
    self->unk_32 = 0;
    __memcpy(self->name, data_02130f9c, 13);
    self->unk_7A = 4;
    self->unk_7C = 5;
    self->unk_7E = 6;
    self->unk_80 = 0;
    self->unk_78 = 0;
    self->unk_2C = 0;
    self->unk_33 = 6;
    return self;
}
}
