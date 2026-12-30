/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u16 v;
} S16;
typedef struct {
    u16 a, b;
} A16;
typedef struct {
    u8 a, b, c, d;
} B8;

typedef struct {
    u8 frame;
    u8 timer;
    u8 id;
    u8 active;
} Anim;

typedef struct {
    void *f0;
    Anim a[3];
    u8 f10;
} G;

typedef struct {
    u8 p0[4];
    u32 f4;
} O;

typedef struct {
    u8 p0[0x24];
    O **objs;
} P;

extern G *data_0213e234;
extern s32 gScreen;
extern u16 data_02125b00[][5];
extern S16 data_02125ac0[];

void SocialGame_ResolveChoice(void *, s32);
void Bg_LoadFileWithControl(S16, u16, u16, s32, s32, s32, s32, A16, B8, s32);
void Bg_SetControlHidden(s32, S16);

/* Plays the 5 press frames of the three action buttons by alternating the layers; at the end, passes the choice to
 * the social game. */
void CSocialScreen_UpdateButtonAnims(P *self) {
    s32 i;
    Anim *button;
    A16 bgPos;
    B8 bgRect;
    u8 *pb;
    u16 *pa;
    u8 oldPlane;
    u8 pressFrame;
    s32 loadFlags;

    for (i = 0; i < 3; i++) {
        button = &data_0213e234->a[i];
        if (button->active != 0) {
            button->timer--;
            if (button->timer == 0) {
                button->timer = 1;
                button->frame++;
                if (button->frame >= 5) {
                    button->frame  = 0;
                    button->active = 0;
                    self->objs[(u32) (i + 6)]->f4 &= ~1;
                    if (gScreen == 0) {
                        gScreen = 1;
                    } else {
                        gScreen = 0;
                    }
                    SocialGame_ResolveChoice(data_0213e234->f0, i);
                    if (gScreen == 0) {
                        gScreen = 1;
                    } else {
                        gScreen = 0;
                    }
                }
                pressFrame = button->frame;
                if (i == 2) {
                    loadFlags = 0x200;
                } else {
                    loadFlags = 0;
                }
                pb      = (u8 *) &bgRect;
                pb[0]   = 0;
                pb[1]   = 0;
                pb[2]   = 0;
                pb[3]   = 0;
                bgPos.a = 0;
                bgPos.b = 0;
                Bg_LoadFileWithControl(data_02125ac0[data_0213e234->f10], data_02125b00[i][pressFrame], 1, 0, 0, 0, 0, bgPos,
                                       bgRect, loadFlags | 1);
                Bg_SetControlHidden(i, data_02125ac0[data_0213e234->f10]);
                oldPlane               = data_0213e234->a[i].id;
                data_0213e234->a[i].id = data_0213e234->f10;
                data_0213e234->f10     = oldPlane;
            }
        }
    }
}
