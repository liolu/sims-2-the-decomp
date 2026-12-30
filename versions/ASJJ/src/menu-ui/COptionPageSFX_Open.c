/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

extern u8 gState[];
extern u8 CVolumeSlider_vtable[];
extern u8 data_0211e360[];

typedef struct {
    s32 v;
} W;
typedef enum {
    K1 = 0x10000
} E1;
typedef enum {
    K2 = 0x72000
} E2;
typedef enum {
    K3 = 0xd4000
} E3;
typedef enum {
    K4 = 0x54000
} E4;

void *Mem_New(s32, s32, s32);
void IActorStylusSlider_Ctor(void *, s32);
void CActorSprite_SetResource(void *, void *);
void CActorSprite_SetFrame(void *, s32);
void IActorStylus_SetRegionBox(void *, W, W, W, s32);
void IActorStylusSlider_SetTrack(void *, s32, W, W, s32, s32);
void IActorStylusSlider_SetRatio(void *, W);

/* Creates the sound effects volume slider (y = 0x72, x from 0x54 to 0xD4), positions it from gState +0x2F7C and
 * shows the page title. */
void COptionPageSFX_Open(COptionPageSFX *self) {
    s32 p[4];
    s32 q[4];
    u8 *slider;
    u8 *volumePtr;
    u32 x;
    E1 a;
    E3 b;
    E2 c;
    E4 d;
    s32 nb;

    slider = (u8 *) Mem_New(0xb4, 0, 4);
    if (slider != 0) {
        volumePtr = *(u8 **) gState + 0x2f7c;
        IActorStylusSlider_Ctor(slider, 0);
        *(u8 **) slider          = CVolumeSlider_vtable;
        *(u8 **) (slider + 0xac) = volumePtr;
        slider[0xb0]             = 0;
        x                        = *(u32 *) (slider + 0x14);
        x                        = (x & ~0xf000) | 0x3000;
        *(u32 *) (slider + 0x14) = x;
        x                        = *(u32 *) (slider + 0x14);
        x                        = (x & ~0xc00) | 0x400;
        *(u32 *) (slider + 0x14) = x;
        x                        = *(u32 *) (slider + 0x10);
        x                        = x & ~0xc00;
        *(u32 *) (slider + 0x10) = x;
        CActorSprite_SetResource(slider, data_0211e360);
        *(u16 *) (slider + 0x24) = 0xffff;
        x                        = *(u32 *) (slider + 4);
        *(u32 *) (slider + 4)    = x | 1;
        CActorSprite_SetFrame(slider, 0);
        a    = K1;
        nb   = -a;
        q[3] = a;
        q[2] = a;
        q[1] = nb;
        q[0] = nb;
        IActorStylus_SetRegionBox(slider, *(W *) &q[0], *(W *) &q[1], *(W *) &q[2], a);
    }
    self->volumeSlider = slider;
    c                  = K2;
    b                  = K3;
    d                  = K4;
    p[3]               = c;
    p[1]               = c;
    p[2]               = b;
    p[0]               = d;
    IActorStylusSlider_SetTrack(self->volumeSlider, 0, *(W *) &p[0], *(W *) &p[1], b, p[3]);
    IActorStylusSlider_SetRatio(self->volumeSlider, *(W *) (*(u8 **) gState + 0x2f7c));
    x                                      = *(u32 *) ((u8 *) self->titleActor + 4);
    *(u32 *) ((u8 *) self->titleActor + 4) = x | 1;
}
