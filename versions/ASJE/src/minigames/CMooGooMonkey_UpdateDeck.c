/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

typedef struct {
    u16 v;
} S16;

extern void CActorSprite_SetFrame(u8 *, s32);
extern void Bg_ClearMapRect(s32, s32, s32, s32, s32);
extern void Text_DrawLine(s32, s32, s32, u8 *, s32);
extern void Text_SetLineHeight(s32);
extern void Text_SetFont(s32, s32, s32);
extern void Text_SetLayer(S16);
extern u8 *Text_GetString(s32);
extern s32 WH_GetCurrentAid(void);
extern void Sound_Play(s32);
extern void CMooGooMonkey_SetCardSprite(u8 *, u8 *, s32);
extern S16 data_ov010_021529d4;
extern u8 data_ov010_02152da0;

static inline void stepA(u8 *arg0, s32 off) {
    u8 *r9;
    u32 r8;
    s32 r7;
    u32 r6;
    u8 *r5;
    u8 *q;
    u8 *pb;
    u32 r2;

    r9 = *(u8 **) (arg0 + 0x90);
    r6 = arg0[0x9f];
    r2 = r9[0x1e4];
    r8 = arg0[off];
    if (r2 < r9[0x1e5]) {
        r7        = r8 * 0x28;
        q         = r9 + 0x154 + r7;
        pb        = q + r6;
        q[r6]     = (*(u8 **) (r9 + 0x1c4))[r2];
        r9[0x1e4] = r9[0x1e4] + 1;
    } else {
        r7    = r8 * 0x28;
        q     = r9 + 0x154 + r7;
        q[r6] = 0xff;
        pb    = q + r6;
    }
    r5 = r9 + 0x13c + r7;
    CMooGooMonkey_SetCardSprite(r9, ((u8 **) r5)[r6], *pb);
    if ((data_ov010_02152da0 != 0 && r8 != WH_GetCurrentAid()) || (r9[r7 + 0x15b] & 1)) {
        q                = ((u8 **) r5)[r6];
        *(u32 *) (q + 4) = *(u32 *) (q + 4) & ~1;
        q                = *(u8 **) (((u8 **) r5)[r6] + 0x74);
        *(u32 *) (q + 4) = *(u32 *) (q + 4) & ~1;
    }
}

static inline void stepB(u8 *r3, u32 ix, u32 r0) {
    u8 *q;
    u8 *r2p;
    s32 m;

    if (r3[0x1ea] & 1) {
        m = ix * 0x28;
        if (!(r3[m + 0x15b] & 1)) {
            r3                 = r3 + 0x13c + m;
            r2p                = ((u8 **) r3)[r0];
            *(u32 *) (r2p + 4) = *(u32 *) (r2p + 4) & ~1;
            q                  = *(u8 **) (((u8 **) r3)[r0] + 0x74);
            *(u32 *) (q + 4)   = *(u32 *) (q + 4) & ~1;
        }
    }
}

/* Animates the draw pile: state 1 deals 5 cards to each of the 3 players; state 2 gives player +0x9C a card to
 * replace the one they played. */
void CMooGooMonkey_UpdateDeck(CMooGooMonkey *self) {
    u8 *game;
    u32 playerIndex;
    s32 r7;
    u32 cardSlot;
    u8 *r5;
    u8 *q;
    u8 *pb;
    u32 ix;
    u8 *r3;
    s32 m;
    u8 *r2p;
    u32 r2;
    u32 r0;
    s32 w;
    s32 c3;
    u8 *r1p;

    switch (self->unk_80) {
        case 0:
            return;
        case 1:
            w = ((u32) self->menuId & 0x400000) ? 1 : 0;
            if (w == 0) {
                return;
            }
            Sound_Play(0x263);

            stepA(((u8 *) self), 0x9c);
            stepB(self->game, self->unk_9C, self->unk_9F);
            stepA(((u8 *) self), 0x9d);
            stepB(self->game, self->unk_9D, self->unk_9F);
            stepA(((u8 *) self), 0x9e);
            stepB(self->game, self->unk_9E, self->unk_9F);

            self->unk_9F = self->unk_9F + 1;
            if (self->unk_9F < 5) {
                self->menuId = (u32) self->menuId & ~0x400000;
                return;
            }
            if (self->unk_80 != 0) {
                self->unk_80 = 0;
                self->unk_82 = self->unk_82 | 1;
                self->unk_81 = 0;
            }
            CActorSprite_SetFrame(((u8 *) self), 0);
            self->menuId                 = (u32) self->menuId & 0xffbfffef;
            *(s32 *) (self->game + 0x1c) = 9;
            Text_SetLayer(data_ov010_021529d4);
            Text_SetFont(3, 0, -1);
            Text_SetLineHeight(0xc);
            Bg_ClearMapRect(0, 0, 0, 0x20, 2);
            Text_DrawLine(0xa, 0x80, 2, Text_GetString(0x6cf), 1);
            return;
        case 2:
            w = ((u32) self->menuId & 0x400000) ? 1 : 0;
            if (w == 0) {
                return;
            }
            Sound_Play(0x122);

            game        = self->game;
            cardSlot    = self->unk_9F;
            r2          = game[0x1e4];
            playerIndex = self->unk_9C;
            if (r2 < game[0x1e5]) {
                r7          = playerIndex * 0x28;
                q           = game + 0x154 + r7;
                pb          = q + cardSlot;
                q[cardSlot] = (*(u8 **) (game + 0x1c4))[r2];
                game[0x1e4] = game[0x1e4] + 1;
            } else {
                r7          = playerIndex * 0x28;
                q           = game + 0x154 + r7;
                q[cardSlot] = 0xff;
                pb          = q + cardSlot;
            }
            r5 = game + 0x13c + r7;
            CMooGooMonkey_SetCardSprite(game, ((u8 **) r5)[cardSlot], *pb);
            if ((data_ov010_02152da0 != 0 && playerIndex != WH_GetCurrentAid()) || (game[r7 + 0x15b] & 1)) {
                q                = ((u8 **) r5)[cardSlot];
                *(u32 *) (q + 4) = *(u32 *) (q + 4) & ~1;
                q                = *(u8 **) (((u8 **) r5)[cardSlot] + 0x74);
                *(u32 *) (q + 4) = *(u32 *) (q + 4) & ~1;
            }

            r3  = self->game;
            r2  = self->unk_9C * 0x28;
            r1p = r3 + r2;
            c3  = 0;
            do {
                if (r1p[0x154] != 0xff) {
                    break;
                }
                c3  = c3 + 1;
                r1p = r1p + 1;
            } while (c3 < 5);
            if (c3 >= 5) {
                q     = r3 + 0x15b;
                q[r2] = q[r2] | 4;
            }
            if (self->unk_80 != 0) {
                self->unk_80 = 0;
                self->unk_82 = self->unk_82 | 1;
                self->unk_81 = 0;
            }
            CActorSprite_SetFrame(((u8 *) self), 0);
            self->menuId = (u32) self->menuId & 0xffbfffef;
            if (self->unk_A0 != 1) {
                *(s32 *) (self->game + 0xc) = 8;
                return;
            }
            *(s32 *) (self->game + 0xc) = 3;
            self->unk_A0                = 0;
            return;
    }
}
