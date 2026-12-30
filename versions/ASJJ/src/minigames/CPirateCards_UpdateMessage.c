/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Sprite {
    u32 pad0;
    u32 flags;
} Sprite;

typedef struct Touch {
    u8 bits;
    u8 pad1[0x29];
    u16 x;
    u16 y;
} Touch;

typedef struct Obj {
    u8 pad0[0x2f4];
    u8 f2f4;
    u8 pad2f5[2];
    s8 f2f7;
    u8 f2f8;
    s8 f2f9;
    u8 pad2fa[0x306 - 0x2fa];
    u8 f306;
    u8 f307;
    u8 pad308[0x3bc - 0x308];
    Sprite *s0;
    Sprite *s2;
    Sprite *s1;
    Sprite *s3;
    u8 pad3cc[0x3d6 - 0x3cc];
    u8 f3d6;
    u8 pad3d7[2];
    s8 f3d9;
} Obj;

void CPirateCards_UpdateStatusText(Obj *);
void Bg_ClearLayer(s32);
s32 *Game_GetPreviousMenu(s32, s32);
s32 Game_GetPreviousMenuId(s32, s32);
void Game_OpenMenu(s32, s32, s32, s32, s32, s32);
void WirelessSession_Close(void);
extern s32 gGame;
extern Touch *gStylus;

/* Closes the message on touch; at the end of the game, handles the confirmation buttons then leaves to the map
 * (menu 2) or the title screen (menu 0x18) and closes the session. */
void CPirateCards_UpdateMessage(Obj *self) {
    u32 x;
    u32 y;

    if (((u32) (gStylus->bits << 27) >> 31) != 0 && self->f2f7 != 0 && self->f306 != 0 && self->f2f8 == 0) {
        CPirateCards_UpdateStatusText(self);
        if (self->f307 == 0) {
            self->f2f7 = 0;
            Bg_ClearLayer(3);
            self->f306 = 0;
            self->f2f9 = 0;
        }
        if (self->f307 != 0) {
            x = (u8) gStylus->x;
            y = (u8) gStylus->y;
            if (x >= 0x93 && x <= 0xb3 && y >= 0x4d && y <= 0x6d && self->f3d6 != 0) {
                self->s0->flags &= ~1;
                self->s1->flags &= ~1;
                self->s2->flags &= ~1;
                self->s3->flags &= ~1;
                self->f2f7 = 0;
                Bg_ClearLayer(3);
                self->f306 = 0;
                self->f2f9 = 0;
                self->f307 = 0;
            } else if ((x >= 0x4d && x <= 0x6d && y >= 0x4d && y <= 0x6d) || self->f3d6 == 0) {
                if (self->f3d6 != 0) {
                    self->s0->flags &= ~1;
                    self->s1->flags &= ~1;
                    self->s2->flags &= ~1;
                    self->s3->flags &= ~1;
                }
                self->f2f7 = 0;
                Bg_ClearLayer(3);
                self->f306 = 0;
                self->f2f9 = 0;
                if (self->f2f4 != 0 && self->f3d6 == 0) {
                    self->f3d9 = 1;
                } else {
                    self->f3d9 = 1;
                    if (Game_GetPreviousMenuId(gGame, 0) == 2) {
                        Game_OpenMenu(gGame, 2, 0, 0xf, Game_GetPreviousMenu(gGame, 0)[2], 0);
                        Game_OpenMenu(gGame, 0xc, 1, 0, 0, 0);
                    } else {
                        Game_OpenMenu(gGame, 0x18, 0, 0, 0, 0);
                        Game_OpenMenu(gGame, 0, 1, 0, 0, 0);
                    }
                    WirelessSession_Close();
                }
            }
        }
    }
    if (self->f2f8 != 0) {
        self->f2f8 = 0;
    }
}
