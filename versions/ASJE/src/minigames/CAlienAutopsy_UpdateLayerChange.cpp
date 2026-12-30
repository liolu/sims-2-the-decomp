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
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
};

struct U16One {
    u16 a;
};

struct Bits {
    u32 pad0 : 8;
    u32 mode : 2;
    u32 pad1 : 22;
};

struct ModelView {
    virtual void f0();
    virtual void Release();
    u8 pad4[0xc];
    Bits bits;
};

struct Def {
    u8 x;
    u8 y;
    u8 pad2[4];
    u16 x6;
    u8 x8[8];
    u8 x10[8];
    u16 x18;
    u8 pad1a[2];
    Fx32 scale;
};

struct Ent {
    ModelView *model;
    void *pal;
    s32 f8;
    u16 t;
    u8 id;
    u8 pad;
};

struct Obj {
    u8 pad0[0x28];
    Ent ent[3];
    u8 pad58[0x120 - 0x58];
    u8 buf[0xc000];
    u8 padc120[0xc9f4 - 0xc120];
    u8 c9f4;
    u8 c9f5;
    u8 c9f6;
    u8 padc9f7[0xca0e - 0xc9f7];
    u8 ca0e;
    u8 ca0f;
    u8 ca10;
};

extern "C" {
extern u16 data_ov000_0214e824;
extern Def gAutopsyOrgans[];
void Screen_SetBlendPlanes(s32, s32);
void Screen_SetBlendAlpha(u16, u16);
void Bg_HideLayer(s32);
void Bg_SetControl(s32, U16One);
void Bg_SetControlHidden(s32, U16One);
void RomBin_Unload(u16);
void Palette_StopAnimation(void *);
void Mem_Delete(void *);
void CAlienAutopsy_LoadOrgans(Obj *, s32);
void Mem_Set(void *, s32, s32);
void CActorSprite_SetResource(ModelView *, void *);
void CActorSprite_SetScale(ModelView *, Fx32, Fx32, s32);
void CActorSprite_StartScaleTween(ModelView *, Fx32, Fx32, s32);

static inline void SetPos2(ModelView *m, const Fx32 &p) {
    Fx32 q = p;
    CActorSprite_StartScaleTween(m, q, q, 0x20);
}

static inline void SetPos(ModelView *m, Fx32 p) {
    SetPos2(m, p);
}

/* Goes to the next layer: shrinks the lost organs, fades the cut, frees the three organs, then loads those of the
 * next layer +0xC9F6. */
void CAlienAutopsy_UpdateLayerChange(Obj *self) {
    u16 control;
    Ent *organ;
    s32 alpha;
    u32 i;
    void *anim;
    s32 j;
    Def *organDef;

    if (self->ca0e == 0) {
        if (self->ca0f == 0) {
            self->c9f4 = 4;
            Screen_SetBlendPlanes(6, 0x18);
            Screen_SetBlendAlpha(0x10, 0);
            Bg_HideLayer(1);
            control = data_ov000_0214e824;
            Bg_SetControl(2, *(U16One *) &control);
            Bg_SetControlHidden(1, *(U16One *) &control);
            self->ca10 = 0x80;
            for (i = 0; i < 3; i++) {
                organ = &self->ent[i];
                if (organ->id != 5) {
                    if (organ->model != 0) {
                        if (organ->model != 0) {
                            organ->model->Release();
                        }
                        organ->model = 0;
                    }
                    if (organ->pal != 0) {
                        RomBin_Unload(gAutopsyOrgans[organ->id].x18);
                        anim = organ->pal;
                        if (anim != 0) {
                            Palette_StopAnimation(anim);
                            Mem_Delete(anim);
                        }
                        organ->pal = 0;
                    }
                    if (organ->f8 != 0) {
                        RomBin_Unload(gAutopsyOrgans[organ->id].x6);
                        organ->f8 = 0;
                    }
                    organ->id = 5;
                }
            }
            self->c9f6++;
            CAlienAutopsy_LoadOrgans(self, self->c9f6);
            Mem_Set(self->buf, 0, 0xc000);
            return;
        }
        self->ca0f -= 4;
        alpha = self->ca0f >> 3;
        Screen_SetBlendAlpha(alpha, 0x10 - alpha);
        return;
    }
    self->ca0e--;
    if (self->ca0e != 0) {
        return;
    }
    for (j = 0; j < 3; j++) {
        organ = &self->ent[j];
        if (organ->id != 5 && organ->t >= 0xa00) {
            organDef = &gAutopsyOrgans[organ->id];
            CActorSprite_SetResource(organ->model, organDef->x10);
            {
                Fx32 smallScale = organDef->scale * Fx32(0xccc);
                CActorSprite_SetScale(organ->model, smallScale, smallScale, 0);
            }
            SetPos(organ->model, organDef->scale * Fx32(0x28));
            organ->model->bits.mode = 3;
        }
    }
}
}
