/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u8 x, y;
} P2;
typedef struct {
    P2 p[0x300];
} Blk;
typedef struct {
    u8 pad[0x8c];
    u8 f8c;
} Q;
typedef struct {
    u8 p0[0x2c];
    s32 f2c;
    u8 p1[4];
    s32 f34;
    u8 p2[0x10];
    Blk b48;
    s32 f648;
    u8 f64c, f64d, f64e;
    u8 p3;
    Blk b650;
    s32 fc50;
    u8 fc54, fc55, fc56;
    u8 p4;
    s32 fc58, fc5c, fc60, fc64;
    u8 fc68;
    u8 p5[3];
    s32 fc6c;
    u8 p6[0x28];
    Q *fc98;
    Q *fc9c;
} A;
typedef struct {
    Blk b;
    s32 f600;
    u8 f604, f605, f606;
    u8 p[0x32];
    u8 f639;
} G;
typedef struct {
    G *p;
    u8 pad[0x35];
    u8 f39;
} GG;
typedef struct {
    u8 p0[0xc];
    s32 fc;
    u8 p1[9];
    u8 f19;
} H;
typedef struct {
    u8 f0;
    u8 p[0x29];
    u16 f2a;
    u16 f2c;
} D;

extern H *gGame;
extern D *gStylus;
extern GG gArtGallery;
void Game_ShowPopup(void *, s32, s32, s32, s32, s32);
void CArtGallery_UpdatePlayerAnim(void);
void CArtGallery_DrawCanvas(void *);
void CArtGallery_BrushStroke(void *, s32, s32);
void CArtGallery_UpdateDrag(void *);
void Painting_FloodFill(void *, s32, s32);
void Sound_Stop(void);
s32 Sound_Play(s32);

/* Painting screen loop: stylus on the 192x128 area from (32, 8), undo by swapping with the copy at +0x48, and a
 * done button showing text 0x988. */
void CArtGallery_Update(A *self) {
    u8 clicked;
    G *canvas;
    s32 x, y;
    H *popup;
    Q *button;
    s32 touchX, c1, state;
    popup      = gGame;
    clicked    = popup->f19;
    popup->f19 = 0;
    if (clicked != 0 && popup->fc == 1) {
        gArtGallery.p->f606 = 0;
        return;
    }
    button      = self->fc9c;
    clicked     = button->f8c;
    button->f8c = 0;
    if (clicked != 0) {
        self->b650   = self->b48;
        self->fc50   = self->f648;
        self->fc54   = self->f64c;
        self->fc55   = self->f64d;
        self->fc56   = self->f64e;
        canvas       = gArtGallery.p;
        self->b48    = canvas->b;
        self->f648   = canvas->f600;
        self->f64c   = canvas->f604;
        self->f64d   = canvas->f605;
        self->f64e   = canvas->f606;
        canvas       = gArtGallery.p;
        canvas->b    = self->b650;
        canvas->f600 = self->fc50;
        canvas->f604 = self->fc54;
        canvas->f605 = self->fc55;
        canvas->f606 = self->fc56;
        Sound_Play(0x175);
    }
    button      = self->fc98;
    clicked     = button->f8c;
    button->f8c = 0;
    if (clicked != 0) {
        Game_ShowPopup(gGame, 0x988, -1, 2, 0, 1);
    }
    if (((u32) (gStylus->f0 << 0x1d)) >> 0x1f) {
        s32 inside = 0, b = 0, a = 0;
        self->fc58 = gStylus->f2a;
        self->fc5c = gStylus->f2c;
        touchX     = self->fc58;
        if (touchX >= 0x20 && touchX < 0xe0) {
            a = 1;
        }
        if (a != 0 && self->fc5c >= 8) {
            b = 1;
        }
        if (b != 0 && self->fc5c < 0x88) {
            inside = 1;
        }
        self->fc68 = inside;
        state      = self->f2c;
        switch (state) {
            case 0: {
                if (self->fc68 != 0) {
                    s32 m;
                    self->f2c  = 1;
                    canvas     = gArtGallery.p;
                    self->b650 = canvas->b;
                    self->fc50 = canvas->f600;
                    self->fc54 = canvas->f604;
                    self->fc55 = canvas->f605;
                    self->fc56 = canvas->f606;
                    self->fc60 = (self->fc5c - 8) >> 2;
                    self->fc64 = (self->fc58 - 0x20) >> 2;
                    m          = self->f34;
                    switch (m) {
                        case 0:
                        case 1:
                            CArtGallery_BrushStroke(self, m == 1 ? 1 : 0, 1);
                            self->fc6c = Sound_Play(5);
                            break;
                        case 3: {
                            s32 c60    = self->fc60;
                            s32 c64    = self->fc64;
                            self->fc54 = *(u8 *) ((u8 *) (c60 * 0x30 + (s32) self) + c64 + 0x650);
                            if (self->fc54 != (u8) self->fc50) {
                                Painting_FloodFill((u8 *) self + 0x650, c64, c60);
                            }
                        }
                            Sound_Play(0xe9);
                            break;
                        case 2:
                        case 4:
                        case 5:
                            Sound_Play(0x14e);
                            break;
                        default:
                            break;
                    }
                } else {
                    self->f2c = 2;
                }
                break;
            }
            case 1:
                CArtGallery_UpdateDrag(self);
                break;
        }
        gArtGallery.f39 = self->fc68;
    } else {
        s32 m;
        if (self->f2c == 1 && (self->fc68 != 0 || ((m = self->f34) != 2 && m != 4 && m != 5))) {
            switch (self->f34) {
                case 2:
                case 4:
                case 5:
                    Sound_Play(0x173);
                    break;
                case 0:
                case 1: {
                    enum {
                        MN = -1
                    } mn = MN;
                    if (self->fc6c != mn) {
                        Sound_Stop();
                        self->fc6c = -1;
                    }
                } break;
                default:
                    break;
            }
            canvas       = gArtGallery.p;
            self->b48    = canvas->b;
            self->f648   = canvas->f600;
            self->f64c   = canvas->f604;
            self->f64d   = canvas->f605;
            self->f64e   = canvas->f606;
            canvas       = gArtGallery.p;
            canvas->b    = self->b650;
            canvas->f600 = self->fc50;
            canvas->f604 = self->fc54;
            canvas->f605 = self->fc55;
            canvas->f606 = self->fc56;
        }
        self->f2c       = 0;
        gArtGallery.f39 = 0;
    }
    CArtGallery_DrawCanvas(self);
    CArtGallery_UpdatePlayerAnim();
}
