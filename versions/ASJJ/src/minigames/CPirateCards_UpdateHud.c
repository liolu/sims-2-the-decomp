/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    s32 p;
    u8 pad[0x10];
} Slot;

typedef struct {
    u8 pad0[0xc0];
    Slot a[10];
    Slot b[10];
    u8 pad1[0x2cc - 0x250];
    s32 x2cc;
    s32 x2d0;
    u8 pad2[0x2e4 - 0x2d4];
    s32 x2e4;
    u8 pad3[0x2f4 - 0x2e8];
    u8 x2f4;
    u8 pad4[0x358 - 0x2f5];
    s32 x358;
    s32 x35c;
    u8 pad5[0x368 - 0x360];
    s32 x368;
    u8 pad6[0x3b8 - 0x36c];
    s32 x3b8;
    u8 pad7[0x3cc - 0x3bc];
    s32 x3cc;
    s32 x3d0;
    u8 x3d4;
    u8 x3d5;
} Obj;

extern char data_0212f4a0[];
extern char data_0212f4a8[];
extern char data_0212f4b0[];
extern char data_0212f4b8[];

void Text_SetFont(s32 a, s32 b, s32 c);
int sprintf(char *buf, const char *fmt, ...);
s32 strlen(const char *s);
void CActorSprite_SetText(s32 a, char *s);
s32 WH_GetLinkLevel(void);
void CActorSprite_SetFrame(s32 a, u8 b);

/* Rewrites every frame each player's card count and score, the chest points (+0x2E4) and, every 20 frames, the
 * wireless link level. */
void CPirateCards_UpdateHud(Obj *self) {
    char buf[56];
    u8 i;
    u8 oppCards;
    u8 j;
    u8 myCards;
    s32 linkLevel;

    Text_SetFont(3, 0, 0);
    oppCards = 0;
    for (i = 0; i < 10; i++) {
        if (self->b[i].p != 0) {
            oppCards++;
        }
    }
    if (oppCards <= 9) {
        sprintf(buf, data_0212f4a0);
    } else {
        sprintf(buf, data_0212f4a8);
    }
    sprintf(buf + strlen(buf), data_0212f4b0, self->x2d0);
    CActorSprite_SetText(self->x35c, buf);
    sprintf(buf, data_0212f4b8, self->x2e4);
    CActorSprite_SetText(self->x368, buf);
    if (self->x2f4) {
        self->x3cc++;
        if (self->x3cc >= 20) {
            self->x3cc = 0;
            linkLevel  = WH_GetLinkLevel();
            if (linkLevel != self->x3d0) {
                self->x3d0 = linkLevel;
                CActorSprite_SetFrame(self->x3b8, self->x3d0 + 1);
            }
        }
    }
    myCards = 0;
    for (j = 0; j < 10; j++) {
        if (self->a[j].p != 0) {
            myCards++;
        }
    }
    if (myCards <= 9) {
        sprintf(buf, data_0212f4a0);
    } else {
        sprintf(buf, data_0212f4a8);
    }
    sprintf(buf + strlen(buf), data_0212f4b0, self->x2cc);
    CActorSprite_SetText(self->x358, buf);
    self->x3d5 = 0;
}
