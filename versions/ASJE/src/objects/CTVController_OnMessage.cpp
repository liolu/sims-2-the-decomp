/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 &operator=(Fx32 b) {
        v = b.v;
        return *this;
    }
};

struct Vec3 {
    Fx32 x, y, z;
    Vec3() {}
    Vec3 &operator=(const Vec3 &b) {
        x = b.x;
        y = b.y;
        z = b.z;
        return *this;
    }
};

struct Actor {
    u8 pad0[0x78];
    Vec3 pos;
    u8 pad84[0xe0 - 0x84];
    u8 queue[0x1a4 - 0xe0];
    u8 sprite[4];
};

struct Msg03 {
    u8 base[0x10];
    u8 pad10[0x1c - 0x10];
    Actor *actor;
    u8 pad20[0x30 - 0x20];
    u16 anim;
    u8 rest[0x3c - 0x32];
};

struct Msg08 {
    u8 base[0x10];
    u8 pad10[0x1c - 0x10];
    u16 f1c;
    u8 pad1e[0x24 - 0x1e];
    s32 f24;
    s32 f28;
    u8 pad2c[4];
    u16 f30;
    u8 rest[0x4c - 0x32];
};

struct Msg10 {
    u8 base[0x10];
    Vec3 pos;
    u8 rest[0x30 - 0x1c];
};

struct Msg1b {
    u8 base[0x10];
    u8 pad10[0x1c - 0x10];
    Actor *actor;
    u8 pad20[0x2f - 0x20];
    u8 f2f;
    u8 rest[0x34 - 0x30];
};

struct Msg21 {
    u8 base[0x10];
    Actor *actor;
    u16 id;
    s32 arg;
};

struct Msg26 {
    u8 base[0x10];
    s32 val;
    u8 rest[0x1c - 0x14];
};

struct Msg2d {
    u8 base[0x10];
    u16 f10;
    u16 snd;
    u8 pad14[4];
    Vec3 pos;
    u8 pad24[4];
};

struct Cell {
    s32 w[9];
};

struct Self {
    void *vt;
    Actor *actor;
    u8 pad8[0x28 - 8];
    u8 on;
    u8 busy;
    u8 pad2a[2];
    s32 sound;
    u8 frame;
    u8 idx;
    u8 pad32[2];
    s32 timer;
};

extern "C" {
extern s32 data_0211e14c[];
extern u16 *gTvFrames[];
extern u8 gTvChannels[];

void CAnimationControllerParams_Ctor(Msg03 *);
void CMessageControllerParams_Ctor(Msg21 *);
void CWaitForControllerParams_Ctor(Msg08 *);
void CGradualLookAtControllerParams_Ctor(Msg10 *);
void CWaypointControllerParams_Ctor(Msg1b *);
void CCoreStateControllerParams_Ctor(Msg26 *);
void CSFXControllerParams_Ctor(Msg2d *);
void CControllerManager_PushController(void *, s32, void *, s32);
void Actor_PushController(void *, s32, void *, void *);
void ControllerParams_Dtor(void *);
s32 Sound_PlayAt(s32, const Vec3 *);
void Sound_Stop(s32);
void TexImage_Ctor(Cell *, s32);
void TexImage_LoadRawWithPalette(Cell *, u32, s32, s32, s32);
void ModelRes_SetImage(void *, Cell *);
void TexImage_Dtor(Cell *);

/* 0x4F, 0x50, 0x59: turn on, turn off, change channel (5); 0x51: watch; 0x52 and 0x53: set or clear the picture
 * and sound; 0x4E: read the state; 10: animation 0xD5. */
s32 CTVController_OnMessage(Self *self, s32 msg, Actor *sim) {
    switch (msg) {
        case 10: {
            Msg26 m26;
            Msg03 m03;
            CCoreStateControllerParams_Ctor(&m26);
            m26.val = 0;
            Actor_PushController(sim, 0x26, &m26, self);
            CAnimationControllerParams_Ctor(&m03);
            m03.anim  = 0xd5;
            m03.actor = self->actor;
            CControllerManager_PushController(sim->queue, 3, &m03, 0);
            ControllerParams_Dtor(&m03);
            ControllerParams_Dtor(&m26);
            return 0;
        }
        case 0x4e:
            *(u8 *) sim = self->on;
            return 0;
        case 0x53: {
            Cell c;
            self->on   = 0;
            self->busy = 0;
            if (self->sound != 0) {
                Sound_Stop(self->sound);
                self->sound = 0;
            }
            self->frame = 0;
            TexImage_Ctor(&c, 0xffff);
            TexImage_LoadRawWithPalette(&c, 0x2039, 0x20, 0x20, 4);
            ModelRes_SetImage(self->actor->sprite, &c);
            TexImage_Dtor(&c);
            return 0;
        }
        case 0x52: {
            Cell c;
            self->busy = 1;
            if (self->sound != 0) {
                Sound_Stop(self->sound);
                self->sound = 0;
            }
            self->sound = Sound_PlayAt(data_0211e14c[self->idx], &self->actor->pos);
            self->frame = 0;
            TexImage_Ctor(&c, 0xffff);
            TexImage_LoadRawWithPalette(&c, gTvFrames[self->idx][self->frame], 0x20, 0x20, 4);
            ModelRes_SetImage(self->actor->sprite, &c);
            self->timer = gTvChannels[self->idx];
            TexImage_Dtor(&c);
            return 0;
        }
        case 0x59: {
            Cell c;
            self->idx++;
            if (self->idx >= 5) {
                self->idx = 0;
            }
            self->frame = 0;
            TexImage_Ctor(&c, 0xffff);
            TexImage_LoadRawWithPalette(&c, gTvFrames[self->idx][self->frame], 0x20, 0x20, 4);
            ModelRes_SetImage(self->actor->sprite, &c);
            if (self->sound != 0) {
                Sound_Stop(self->sound);
                self->sound = 0;
            }
            self->sound = Sound_PlayAt(data_0211e14c[self->idx], &self->actor->pos);
            self->timer = gTvChannels[self->idx];
            TexImage_Dtor(&c);
            return 0;
        }
        case 0x4f: {
            Msg1b m1b;
            Msg21 m21;
            Msg2d m2d;
            Msg03 m03;
            Msg10 m10;
            self->on = 1;
            CWaypointControllerParams_Ctor(&m1b);
            m1b.f2f   = 1;
            m1b.actor = self->actor;
            CMessageControllerParams_Ctor(&m21);
            m21.actor = self->actor;
            m21.id    = 0x52;
            CSFXControllerParams_Ctor(&m2d);
            m2d.snd = 0xbf;
            m2d.pos = self->actor->pos;
            CAnimationControllerParams_Ctor(&m03);
            m03.anim = 0x1a;
            Actor_PushController(sim, 3, &m03, 0);
            Actor_PushController(sim, 0x21, &m21, 0);
            Actor_PushController(sim, 0x2d, &m2d, 0);
            m03.anim = 0x18;
            Actor_PushController(sim, 3, &m03, 0);
            CGradualLookAtControllerParams_Ctor(&m10);
            m10.pos = self->actor->pos;
            Actor_PushController(sim, 0x10, &m10, 0);
            Actor_PushController(sim, 0x1b, &m1b, 0);
            ControllerParams_Dtor(&m10);
            ControllerParams_Dtor(&m03);
            ControllerParams_Dtor(&m2d);
            ControllerParams_Dtor(&m21);
            ControllerParams_Dtor(&m1b);
            return 0;
        }
        case 0x50: {
            Msg1b m1b;
            Msg21 m21;
            Msg2d m2d;
            Msg03 m03;
            Msg10 m10;
            self->on = 0;
            CWaypointControllerParams_Ctor(&m1b);
            m1b.f2f   = 1;
            m1b.actor = self->actor;
            CMessageControllerParams_Ctor(&m21);
            m21.actor = self->actor;
            m21.id    = 0x53;
            CSFXControllerParams_Ctor(&m2d);
            m2d.snd = 0xbf;
            m2d.pos = self->actor->pos;
            CAnimationControllerParams_Ctor(&m03);
            m03.anim = 0x1a;
            Actor_PushController(sim, 3, &m03, 0);
            Actor_PushController(sim, 0x21, &m21, 0);
            Actor_PushController(sim, 0x2d, &m2d, 0);
            m03.anim = 0x18;
            Actor_PushController(sim, 3, &m03, 0);
            CGradualLookAtControllerParams_Ctor(&m10);
            m10.pos = self->actor->pos;
            Actor_PushController(sim, 0x10, &m10, 0);
            Actor_PushController(sim, 0x1b, &m1b, 0);
            ControllerParams_Dtor(&m10);
            ControllerParams_Dtor(&m03);
            ControllerParams_Dtor(&m2d);
            ControllerParams_Dtor(&m21);
            ControllerParams_Dtor(&m1b);
            return 0;
        }
        case 0x51: {
            Msg26 m26;
            Msg1b m1b;
            Msg03 m03;
            Msg10 m10;
            Msg08 m08;
            CCoreStateControllerParams_Ctor(&m26);
            m26.val = 0;
            Actor_PushController(self->actor, 0x26, &m26, self);
            CWaypointControllerParams_Ctor(&m1b);
            m1b.f2f   = 1;
            m1b.actor = self->actor;
            CWaitForControllerParams_Ctor(&m08);
            m08.f1c = 0;
            m08.f28 = 0;
            m08.f30 = 0x91;
            m08.f24 = 5;
            CAnimationControllerParams_Ctor(&m03);
            m03.anim = 0x92;
            Actor_PushController(sim, 3, &m03, 0);
            Actor_PushController(sim, 8, &m08, 0);
            m03.anim = 0x90;
            Actor_PushController(sim, 3, &m03, 0);
            CGradualLookAtControllerParams_Ctor(&m10);
            m10.pos = self->actor->pos;
            Actor_PushController(sim, 0x10, &m10, 0);
            Actor_PushController(sim, 0x1b, &m1b, 0);
            ControllerParams_Dtor(&m10);
            ControllerParams_Dtor(&m03);
            ControllerParams_Dtor(&m08);
            ControllerParams_Dtor(&m1b);
            ControllerParams_Dtor(&m26);
            return 0;
        }
    }
    return 0;
}
}
