/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    s32 x, y, z;
} Vec;

typedef struct {
    u8 pad0[0xc];
    u16 kind;
    u8 padE[0x16];
    u8 list[0x54];
    Vec pos;
} Ent;

typedef struct {
    s32 id;
    Vec pos;
} Node;

typedef struct {
    u8 base[0x10];
    Ent *ent;
    u16 kind;
    s32 val;
} M21;

typedef struct {
    u8 base[0x20];
    Ent *ent;
    u8 pad24[0xc];
    u16 anim;
    u8 pad32;
    u8 f33;
    u8 pad34[4];
    u8 f38;
    u8 pad39[3];
} M03;

typedef struct {
    u8 base[0x10];
    Vec pos;
    u8 pad1c[0x14];
} M10;

typedef struct {
    u8 base[0x10];
    Vec pos;
    s32 scale;
    u8 pad20[0xc];
} M06;

typedef struct {
    u8 base[0x10];
    Vec pos;
    u8 pad1c[0x18];
} M1b;

typedef struct {
    u8 base[0x12];
    u16 snd;
    u8 pad14[4];
    Vec pos;
    void *handle;
} M2d;

typedef struct {
    u8 base[0x10];
    Ent *ent;
    s32 mode;
    u8 on;
    u8 pad19[3];
} M36;

typedef struct {
    u8 base[0x10];
    s32 val;
    u8 pad14[8];
} M26;

typedef struct {
    u8 base[0x1c];
    u16 f1c;
    u8 pad1e[6];
    s32 f24;
    s32 f28;
    u8 pad2c[4];
    u16 f30;
    u8 pad32[6];
    u8 f38;
    u8 pad39[0x13];
} M08;

typedef struct {
    void *vt;
    Ent *ent;
    u8 pad8[0x20];
    Ent *target;
    u8 state;
    u8 next;
    u8 pad2e[2];
    u8 handle[4];
} Obj;

void Actor_PushController(Ent *, s32, void *, s32);
void ControllerParams_Dtor(void *);
void CGradualLookAtControllerParams_Ctor(void *);
void CMoveToControllerParams_Ctor(void *);
void CWaypointControllerParams_Ctor(void *);
void CActorFlagControllerParams_Ctor(void *);
void CAnimationControllerParams_Ctor(void *);
void CWaitForControllerParams_Ctor(void *);
void CCoreStateControllerParams_Ctor(void *);
void CMessageControllerParams_Ctor(void *);
void CSFXControllerParams_Ctor(void *);
Node *CObjBgCollision_FindShape(void *, s32, s32);
u32 CActor_GetBasicAnim(Ent *, s32);

/* 10: the Sim value gets on the treadmill, runs (animation 0x3F) and gets off, with sounds 0xDC, 0x10F and 0xDB;
 * 0x3B: pushes the Sim for 6 frames, 1 getting on, 2 getting off. */
s32 CTreadmillController_OnMessage(Obj *self, s32 msg, u32 value) {
    struct {
        s32 s0, s1;
        Vec v[7];
        M21 m21;
        M03 m03;
        M10 m10;
        M06 m06;
        M1b m1b;
        M2d m2d;
        M36 m36;
        M26 m26;
        M08 m08;
    } f;
    Vec *srcPos;
    s32 coord;

    switch (msg) {
        case 0xa:
            self->target = (Ent *) value;
            CWaitForControllerParams_Ctor(&f.m08);
            CMessageControllerParams_Ctor(&f.m21);
            CAnimationControllerParams_Ctor(&f.m03);
            CGradualLookAtControllerParams_Ctor(&f.m10);
            CMoveToControllerParams_Ctor(&f.m06);
            CWaypointControllerParams_Ctor(&f.m1b);
            CSFXControllerParams_Ctor(&f.m2d);
            CActorFlagControllerParams_Ctor(&f.m36);
            CCoreStateControllerParams_Ctor(&f.m26);
            f.m26.val = 0;
            Actor_PushController(self->target, 0x26, &f.m26, 0);
            f.m36.mode = 4;
            f.m36.on   = 1;
            f.m36.ent  = self->target;
            Actor_PushController(self->target, 0x36, &f.m36, 0);

            srcPos      = &CObjBgCollision_FindShape(self->ent->list, 2, 0)->pos;
            coord       = srcPos->x;
            f.v[0].x    = coord;
            f.m06.pos.x = coord;
            coord       = srcPos->y;
            f.v[0].y    = coord;
            f.m06.pos.y = coord;
            coord       = srcPos->z;
            f.v[0].z    = coord;
            f.m06.pos.z = coord;
            f.s0        = 0x800;
            f.s1        = 0x800;
            f.m06.scale = 0x800;
            Actor_PushController(self->target, 6, &f.m06, 0);

            f.m21.ent  = self->ent;
            f.m21.kind = 0x3b;
            f.m21.val  = 2;
            Actor_PushController(self->target, 0x21, &f.m21, 0);

            f.m03.ent  = self->ent;
            f.m03.anim = 0x135;
            f.m03.f33  = 0;
            f.m03.f38  = 1;
            Actor_PushController(self->target, 3, &f.m03, 0);

            f.m2d.snd   = 0xdb;
            srcPos      = &self->ent->pos;
            coord       = srcPos->x;
            f.v[1].x    = coord;
            f.m2d.pos.x = coord;
            coord       = srcPos->y;
            f.v[1].y    = coord;
            f.m2d.pos.y = coord;
            coord       = srcPos->z;
            f.v[1].z    = coord;
            f.m2d.pos.z = coord;
            Actor_PushController(self->target, 0x2d, &f.m2d, 0);

            f.m03.f33  = 0;
            f.m03.anim = 0x52;
            f.m03.ent  = self->target;
            Actor_PushController(self->target, 3, &f.m03, 0);

            f.m2d.snd    = 0x2a0;
            f.m2d.handle = self->handle;
            Actor_PushController(self->target, 0x2d, &f.m2d, 0);

            f.m08.f1c = 0x1fe;
            f.m08.f38 = 1;
            f.m08.f28 = 1;
            f.m08.f24 = 5;
            if (self->target->kind == 1) {
                f.m08.f30 = 0x3f;
            } else {
                f.m08.f30 = CActor_GetBasicAnim(self->target, 0);
            }
            Actor_PushController(self->target, 8, &f.m08, 0);

            f.m03.ent  = self->ent;
            f.m03.anim = 0xc9;
            f.m03.f38  = 0;
            f.m03.f33  = 1;
            Actor_PushController(self->target, 3, &f.m03, 0);

            f.m2d.snd    = 0xdc;
            srcPos       = &self->ent->pos;
            coord        = srcPos->x;
            f.v[2].x     = coord;
            f.m2d.pos.x  = coord;
            coord        = srcPos->y;
            f.v[2].y     = coord;
            f.m2d.pos.y  = coord;
            coord        = srcPos->z;
            f.v[2].z     = coord;
            f.m2d.pos.z  = coord;
            f.m2d.handle = 0;
            Actor_PushController(self->target, 0x2d, &f.m2d, 0);

            srcPos       = &self->ent->pos;
            coord        = srcPos->x;
            f.v[3].x     = coord;
            f.m2d.pos.x  = coord;
            coord        = srcPos->y;
            f.v[3].y     = coord;
            f.m2d.pos.y  = coord;
            coord        = srcPos->z;
            f.v[3].z     = coord;
            f.m2d.pos.z  = coord;
            f.m2d.handle = self->handle;
            f.m2d.snd    = 0x10f;
            Actor_PushController(self->target, 0x2d, &f.m2d, 0);

            f.m03.f33  = 0;
            f.m03.anim = 0x52;
            f.m03.ent  = self->target;
            Actor_PushController(self->target, 3, &f.m03, 0);

            srcPos      = &self->ent->pos;
            coord       = srcPos->x;
            f.v[4].x    = coord;
            f.m10.pos.x = coord;
            coord       = srcPos->y;
            f.v[4].y    = coord;
            f.m10.pos.y = coord;
            coord       = srcPos->z;
            f.v[4].z    = coord;
            f.m10.pos.z = coord;
            Actor_PushController(self->target, 0x10, &f.m10, 0);

            srcPos      = &CObjBgCollision_FindShape(self->ent->list, 2, 1)->pos;
            coord       = srcPos->x;
            f.v[5].x    = coord;
            f.m06.pos.x = coord;
            coord       = srcPos->y;
            f.v[5].y    = coord;
            f.m06.pos.y = coord;
            coord       = srcPos->z;
            f.v[5].z    = coord;
            f.m06.pos.z = coord;
            Actor_PushController(self->target, 6, &f.m06, 0);

            f.m21.ent  = self->ent;
            f.m21.kind = 0x3b;
            f.m21.val  = 1;
            Actor_PushController(self->target, 0x21, &f.m21, 0);

            f.m36.on = 0;
            Actor_PushController(self->target, 0x36, &f.m36, 0);
            Actor_PushController(self->target, 0x10, &f.m10, 0);

            srcPos      = &CObjBgCollision_FindShape(self->ent->list, 2, 0)->pos;
            coord       = srcPos->x;
            f.v[6].x    = coord;
            f.m1b.pos.x = coord;
            coord       = srcPos->y;
            f.v[6].y    = coord;
            f.m1b.pos.y = coord;
            coord       = srcPos->z;
            f.v[6].z    = coord;
            f.m1b.pos.z = coord;
            Actor_PushController(self->target, 0x1b, &f.m1b, 0);

            ControllerParams_Dtor(&f.m26);
            ControllerParams_Dtor(&f.m36);
            ControllerParams_Dtor(&f.m2d);
            ControllerParams_Dtor(&f.m1b);
            ControllerParams_Dtor(&f.m06);
            ControllerParams_Dtor(&f.m10);
            ControllerParams_Dtor(&f.m03);
            ControllerParams_Dtor(&f.m21);
            ControllerParams_Dtor(&f.m08);
            return 2;
        case 0x3b:
            self->state = value;
            switch (self->state) {
                case 0:
                    break;
                case 1:
                case 2:
                    self->next = 6;
                    break;
            }
            return 2;
        default:
            return 0;
    }
}
