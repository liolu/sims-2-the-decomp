/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

extern "C" s32 FX_Div(s32, s32);

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 &operator=(Fx32 b) {
        v = b.v;
        return *this;
    }
    Fx32 operator+(Fx32 b) const {
        return Fx32(v + b.v);
    }
    Fx32 operator-(Fx32 b) const {
        return Fx32(v - b.v);
    }
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
    Fx32 operator/(Fx32 b) const {
        return Fx32(FX_Div(v, b.v));
    }
};

struct Spr {
    void *vt;
    u8 pad4[0x50 - 4];
    Fx32 x;
    Fx32 y;
    u8 pad58[0x90 - 0x58];
    void *owner;
};

struct Big {
    void *vt;
    u8 pad4[0xa9 - 4];
    u8 fa9;
    u8 padaa[2];
    s32 fac;
};

struct Sub {
    u8 pad[0x60];
};

struct Scene {
    u8 pad0[0x24];
    Fx32 f24;
    u8 pad28[0x38 - 0x28];
    u8 *f38;
    Sub sub;
    s32 state;
    s32 fa0;
    u8 pada4[0xb4 - 0xa4];
    Fx32 fb4;
    Fx32 fb8;
    Fx32 fbc;
    u8 padc0[4];
    Fx32 fc4;
    Fx32 fc8;
    u8 padcc[4];
    Fx32 fd0;
    u8 padd4[4];
    Big *fd8;
    Spr *fdc;
};

extern "C" {
extern u8 *gState;
extern u8 CSliderDepth_vtable[];
extern u8 CButtonPower_vtable[];
extern u8 CButtonRetrieve_vtable[];

void MetalDetector_InitDisplay(Sub *);
void MetalDetector_SetDisplayState(Sub *, s32);
void *Mem_New(s32, s32, s32);
void IActorStylusSlider_Ctor(void *, s32);
void IActorStylus_Ctor(void *, u16);
void IActorStylus_SetRegionBox(void *, Fx32, Fx32, Fx32, Fx32);
void IActorStylus_ShareRegion(void *, void *);
void IActorStylusSlider_SetTrack(void *, u8, Fx32, Fx32, Fx32, Fx32);
void IActorStylusSlider_SetRatio(void *, Fx32);
void MetalDetector_AddSprite(Sub *, void *);
void MetalDetector_SetNeedleTarget(Sub *, Fx32, s32);
void MetalDetector_UpdateNeedle(Sub *);
}

static inline Fx32 Lerp(Fx32 x) {
    Fx32 t = (x - Fx32(0x21000)) / Fx32(-0x58000);
    Fx32 u = t * Fx32(-0x2000);
    return u + Fx32(0xc2000);
}

static inline Fx32 Calc(const Fx32 &x) {
    return Lerp(x);
}

/* Opens the metal detector: reads the energy (State+0x41E4) and the buried map (State+0x31D0), then creates the
 * depth slider and the power and retrieve buttons. */
extern "C" void MD_Controller_Start(Scene *scene) {
    Big *slider;
    Spr *powerBtn;
    Spr *retrieveBtn;

    scene->fbc   = scene->f24;
    scene->fb4   = Fx32(0x1000000);
    scene->fb8   = Fx32(0x1800000);
    scene->state = 1;
    scene->fa0   = 0;
    scene->fc8   = Fx32(0x4d000);
    scene->fc4   = Calc(scene->fc8);
    scene->fd0   = *(Fx32 *) &((GameState *) gState)->unk_41E4;
    scene->f38   = gState + 0x31d0;
    MetalDetector_InitDisplay(&scene->sub);
    MetalDetector_SetDisplayState(&scene->sub, scene->state);
    slider = (Big *) Mem_New(0xb0, 0, 4);
    if (slider != NULL) {
        IActorStylusSlider_Ctor(slider, 2);
        slider->vt  = CSliderDepth_vtable;
        slider->fac = -1;
        slider->fa9 = 1;
    }
    powerBtn = (Spr *) Mem_New(0x94, 0, 4);
    if (powerBtn != NULL) {
        IActorStylus_Ctor(powerBtn, 4);
        powerBtn->vt    = CButtonPower_vtable;
        powerBtn->owner = scene;
    }
    retrieveBtn = (Spr *) Mem_New(0x94, 0, 4);
    if (retrieveBtn != NULL) {
        IActorStylus_Ctor(retrieveBtn, 6);
        retrieveBtn->vt    = CButtonRetrieve_vtable;
        retrieveBtn->owner = scene;
    }
    IActorStylus_SetRegionBox(powerBtn, Fx32(0), Fx32(0), Fx32(0x30000), Fx32(0x20000));
    powerBtn->x = Fx32(0x36000);
    powerBtn->y = Fx32(0x88000);
    IActorStylus_ShareRegion(retrieveBtn, powerBtn);
    retrieveBtn->x = Fx32(0x9c000);
    retrieveBtn->y = Fx32(0x88000);
    IActorStylus_SetRegionBox(slider, Fx32(-0x9000), Fx32(-0xf000), Fx32(0x1d000), Fx32(0x3000));
    IActorStylusSlider_SetTrack(slider, 3, Fx32(0xc2000), Fx32(0x21000), Fx32(0xc4000), Fx32(0x79000));
    IActorStylusSlider_SetRatio(slider, Fx32(0x800));
    MetalDetector_AddSprite(&scene->sub, slider);
    MetalDetector_AddSprite(&scene->sub, powerBtn);
    MetalDetector_AddSprite(&scene->sub, retrieveBtn);
    scene->fd8 = slider;
    scene->fdc = retrieveBtn;
    MetalDetector_SetNeedleTarget(&scene->sub, scene->fd0, 0);
    MetalDetector_UpdateNeedle(&scene->sub);
}
