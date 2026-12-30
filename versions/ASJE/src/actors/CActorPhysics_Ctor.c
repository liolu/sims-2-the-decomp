/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"
extern u8 CActorPhysics_vtable;
void CActor_Ctor(void *);
void CObjBgCollision_Ctor(void *);
void Mtx_CtorEmpty(void *);
void Vec3_Set(void *, void *, void *, void *);
void Fx_FromInt(void *, s32);
void Vec3_CtorZero(void *);
void Vec3_Clear(void *);
void Collision_TranslateDataCtor(void *);
void GroundMover_Ctor(void *);
void MIi_CpuClear32(s32, void *, s32);

/* CActorPhysics constructor: zero velocity (+0x10), position (+0x78), rotation (+0x84), scale (+0x90) and
 * collision set (+0x24). */
void *CActorPhysics_Ctor(CActorPhysics *self) {
    volatile s32 zero;
    s32 scaleX;
    s32 scaleY;
    s32 scaleZ;

    CActor_Ctor(self);
    self->vtable     = &CActorPhysics_vtable;
    self->velocity.x = 0;
    self->velocity.y = 0;
    self->velocity.z = 0;
    CObjBgCollision_Ctor((u8 *) self + 0x24);
    GroundMover_Ctor((u8 *) self + 0x34);
    self->unk_5C = 0;
    self->unk_60 = 0;
    self->unk_64 = 0;
    Collision_TranslateDataCtor((u8 *) self + 0x68);
    Vec3_Clear((u8 *) &self->pos.x);
    Vec3_CtorZero((u8 *) &self->rot.x);
    Fx_FromInt(&scaleZ, 1);
    Fx_FromInt(&scaleY, 1);
    Fx_FromInt(&scaleX, 1);
    Vec3_Set((u8 *) &self->scale.x, &scaleX, &scaleY, &scaleZ);
    Mtx_CtorEmpty((u8 *) self + 0x9C);
    *((u8 *) &self->transformDirty) = 1;
    self->classLevel                = 2;
    zero                            = 0;
    MIi_CpuClear32(zero, (u8 *) &self->unk_1C, 8);
    return self;
}
