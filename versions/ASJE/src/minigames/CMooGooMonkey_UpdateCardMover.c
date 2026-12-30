/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

typedef struct {
    u16 v;
} S16;

extern void Bg_ClearMapRect(s32, s32, s32, s32, s32);
extern void Text_DrawLine(s32, s32, s32, u8 *, s32);
extern void Text_SetLineHeight(s32);
extern void Text_SetFont(s32, s32, s32);
extern void Text_SetLayer(S16);
extern u8 *Text_GetString(s32);
extern s32 WH_GetCurrentAid(void);
extern void Sound_Play(s32);
extern void CMooGooMonkey_PlayCard(u8 *, s32);
extern void CMooGooMonkey_SetCardSprite(u8 *, u8 *, s32);
extern void CMooGooMonkey_AttachCardToMover(u8 *, s32, s32);
extern void CMooGooMonkey_MoveCardMover(u8 *, u8 *, s32);
extern s32 CActorSprite_SetAnimation(u8 *, void *, u16, s32);
extern S16 data_ov010_021529d4;
extern u8 data_ov010_02152da0;
extern u8 data_ov010_02152da4;
extern u8 data_ov010_02152b00[];
extern u8 data_ov010_02152a2c[];
extern u16 data_ov010_02152af4[];
extern u8 data_ov010_02152a5c[];
extern u16 data_ov010_02152a28;
extern u8 data_ov010_02152abc[];
extern u16 data_ov010_02152a1c;
extern u8 data_ov010_02152ac4[];

static inline void Fade(s32 id) {
    Text_SetLayer(data_ov010_021529d4);
    Text_SetFont(3, 0, -1);
    Text_SetLineHeight(0xc);
    Bg_ClearMapRect(0, 0, 0, 0x20, 2);
    Text_DrawLine(0xa, 0x80, 2, Text_GetString(id), 1);
}

static inline void SetAnim(u8 *s, s32 a) {
    if (s[0x80] != a) {
        s[0x80] = a;
        s[0x82] = s[0x82] | 1;
        s[0x81] = 0;
    }
}

static inline s32 Done(u8 *s) {
    return (*(u32 *) (s + 4) & 0x400000) ? 1 : 0;
}

/* State machine (+0x80, 1 to 11) of the icon that carries the played card to the monkey: pickup, travel,
 * placement, Bonko and King Gorilla effects. */
void CMooGooMonkey_UpdateCardMover(u8 *mover) {
    volatile s32 tmp[29];
    u8 *game;
    u8 moverState;
    s32 card;
    u8 monkeyIndex;
    u8 curPlayer;
    s32 m;
    s32 n;
    u8 *q;
    u8 *e;
    CMooGooActor *handCard;
    s32 v;
    s32 x;
    s32 y;
    u8 *pb;
    u8 *r;
    u8 *p;
    s32 j;
    u32 b;
    u8 f;

    game        = (u8 *) ((CMooGooActor *) mover)->scale.x;
    moverState  = mover[0x80];
    card        = ((CMooGooActor *) mover)->unk_A0;
    monkeyIndex = ((CMooGooActor *) mover)->unk_A1;
    curPlayer   = game[0x1e6];
    switch (moverState) {
        case 1:
            if (Done(mover) == 0) {
                return;
            }
            if (card >= 0x30 && card <= 0x33) {
                *(s32 *) (game + 0xc) = 5;
                SetAnim(mover, 0);
                Fade(0x6d4);
                return;
            }
            m = curPlayer * 0x28;
            n = ((u32) ((game + m)[0x159] << 24)) >> 28;
            SetAnim(mover, 2);
            if (card < 0x34) {
                CActorSprite_SetAnimation(mover, data_ov010_02152a5c, data_ov010_02152af4[2], 0);
            } else {
                CActorSprite_SetAnimation(mover, data_ov010_02152a5c, data_ov010_02152af4[4], 0);
            }
            q                = *(u8 **) ((u8 *) ((CMooGooActor *) mover)->scale.x + m + n * 4 + 0x13c);
            *(u32 *) (q + 4) = *(u32 *) (q + 4) & ~1;
            q                = *(u8 **) (*(u8 **) ((u8 *) ((CMooGooActor *) mover)->scale.x + m + n * 4 + 0x13c) + 0x74);
            *(u32 *) (q + 4) = *(u32 *) (q + 4) & ~1;
            return;
        case 2:
            if (Done(mover) == 0) {
                return;
            }
            CMooGooMonkey_PlayCard(game, card);
            return;
        case 3:
            v      = ((CMooGooActor *) mover)->rot.y;
            tmp[1] = v;
            if (((CMooGooActor *) mover)->posX == v) {
                SetAnim(mover, 0);
                *(s32 *) ((u8 *) ((CMooGooActor *) mover)->scale.x + 0xc) = mover[0x86];
                return;
            }
            CMooGooMonkey_MoveCardMover(game, mover, ((CMooGooActor *) mover)->unk_A3);
            return;
        case 4:
            if (Done(mover) == 0) {
                return;
            }
            SetAnim(mover, 5);
            x                               = (data_ov010_02152b00[monkeyIndex] + 8) << 12;
            tmp[0]                          = x;
            tmp[2]                          = x;
            ((CMooGooActor *) mover)->rot.y = x;
            game                            = (u8 *) ((CMooGooActor *) mover)->scale.x;
            CMooGooMonkey_AttachCardToMover(game, curPlayer, ((u32) ((game + curPlayer * 0x28)[0x159] << 24)) >> 28);
            return;
        case 5:
            v      = ((CMooGooActor *) mover)->rot.y;
            tmp[3] = v;
            if (((CMooGooActor *) mover)->posX == v) {
                if (card < 0x30) {
                    SetAnim(mover, 0xb);
                    *(s32 *) ((u8 *) ((CMooGooActor *) mover)->scale.x + 0xc) = 7;
                    game                                                      = (u8 *) ((CMooGooActor *) mover)->scale.x;
                    if (!(game[0x1ea] & 0x40) && data_ov010_02152da4 == 0 && game[0x1e7] == 0 && curPlayer == 0 &&
                        data_ov010_02152da0 == 0) {
                        *(s32 *) (game + 0x1c)                                  = 2;
                        *(s32 *) ((u8 *) ((CMooGooActor *) mover)->scale.x + 8) = 0xd;
                        ((u8 *) ((CMooGooActor *) mover)->scale.x)[0x1e8]       = 3;
                        ((u8 *) ((CMooGooActor *) mover)->scale.x)[0x1ea] =
                            ((u8 *) ((CMooGooActor *) mover)->scale.x)[0x1ea] | 0x40;
                    }
                    CMooGooMonkey_SetCardSprite((u8 *) ((CMooGooActor *) mover)->scale.x, ((CMooGooActor *) mover)->unk_74,
                                                card);
                    CActorSprite_SetAnimation(mover, data_ov010_02152a5c, data_ov010_02152af4[4], 0);
                    e                                  = (u8 *) ((CMooGooActor *) mover)->scale.x + curPlayer * 0x28;
                    n                                  = ((u32) (e[0x159] << 24)) >> 28;
                    ((u8 *) handCard)                  = *(u8 **) (e + n * 4 + 0x13c);
                    x                                  = 0x89000;
                    tmp[4]                             = x;
                    tmp[16]                            = x;
                    handCard->posY                     = x;
                    tmp[5]                             = x;
                    tmp[17]                            = x;
                    *(s32 *) (handCard->unk_74 + 0x54) = x;
                    y                                  = (data_ov010_02152a2c[n] + 8) << 12;
                    tmp[6]                             = y;
                    tmp[18]                            = y;
                    handCard->posX                     = y;
                    tmp[7]                             = y;
                    tmp[19]                            = y;
                    *(s32 *) (handCard->unk_74 + 0x50) = y;
                    handCard->velocity.y               = (handCard->velocity.y & ~0xc00) | 0xc00;
                    q                                  = handCard->unk_74;
                    *(s32 *) (q + 0x14)                = (*(s32 *) (q + 0x14) & ~0xc00) | 0x800;
                    handCard->flags                    = (u32) handCard->flags & ~1;
                    q                                  = handCard->unk_74;
                    *(u32 *) (q + 4)                   = *(u32 *) (q + 4) & ~1;
                    ((CMooGooActor *) mover)->unk_74   = 0;
                    return;
                } else if (card < 0x32) {
                    SetAnim(mover, 6);
                    return;
                } else {
                    SetAnim(mover, 8);
                    return;
                }
            }
            CMooGooMonkey_MoveCardMover(game, mover, 1);
            return;
        case 6:
            SetAnim(mover, 7);
            CMooGooMonkey_SetCardSprite((u8 *) ((CMooGooActor *) mover)->scale.x, ((CMooGooActor *) mover)->unk_74, card);
            CActorSprite_SetAnimation(((CMooGooActor *) mover)->unk_74, data_ov010_02152abc, data_ov010_02152a28, 0);
            q                                  = ((CMooGooActor *) mover)->unk_74;
            *(u32 *) (q + 4)                   = *(u32 *) (q + 4) | 0x10;
            e                                  = (u8 *) ((CMooGooActor *) mover)->scale.x + curPlayer * 0x28;
            n                                  = ((u32) (e[0x159] << 24)) >> 28;
            ((u8 *) handCard)                  = *(u8 **) (e + n * 4 + 0x13c);
            x                                  = 0x89000;
            tmp[8]                             = x;
            tmp[20]                            = x;
            handCard->posY                     = x;
            tmp[9]                             = x;
            tmp[21]                            = x;
            *(s32 *) (handCard->unk_74 + 0x54) = x;
            y                                  = (data_ov010_02152a2c[n] + 8) << 12;
            tmp[10]                            = y;
            tmp[22]                            = y;
            handCard->posX                     = y;
            tmp[11]                            = y;
            tmp[23]                            = y;
            *(s32 *) (handCard->unk_74 + 0x50) = y;
            handCard->velocity.y               = (handCard->velocity.y & ~0xc00) | 0xc00;
            q                                  = handCard->unk_74;
            *(s32 *) (q + 0x14)                = (*(s32 *) (q + 0x14) & ~0xc00) | 0x800;
            handCard->flags                    = (u32) handCard->flags & ~1;
            q                                  = handCard->unk_74;
            *(u32 *) (q + 4)                   = *(u32 *) (q + 4) & ~1;
            Sound_Play(0x25c);
            return;
        case 7:
            if (Done(((CMooGooActor *) mover)->unk_74) == 0) {
                return;
            }
            ((CMooGooActor *) mover)->unk_74 = 0;
            SetAnim(mover, 0xb);
            CActorSprite_SetAnimation(mover, data_ov010_02152a5c, data_ov010_02152af4[4], 0);
            *(s32 *) ((u8 *) ((CMooGooActor *) mover)->scale.x + 0xc) = 7;
            return;
        case 8:
            SetAnim(mover, 9);
            CMooGooMonkey_SetCardSprite((u8 *) ((CMooGooActor *) mover)->scale.x, ((CMooGooActor *) mover)->unk_74, card);
            CActorSprite_SetAnimation(((CMooGooActor *) mover)->unk_74, data_ov010_02152ac4, data_ov010_02152a1c, 0);
            q                                  = ((CMooGooActor *) mover)->unk_74;
            *(u32 *) (q + 4)                   = *(u32 *) (q + 4) | 0x10;
            e                                  = (u8 *) ((CMooGooActor *) mover)->scale.x + curPlayer * 0x28;
            n                                  = ((u32) (e[0x159] << 24)) >> 28;
            ((u8 *) handCard)                  = *(u8 **) (e + n * 4 + 0x13c);
            x                                  = 0x89000;
            tmp[12]                            = x;
            tmp[24]                            = x;
            handCard->posY                     = x;
            tmp[13]                            = x;
            tmp[25]                            = x;
            *(s32 *) (handCard->unk_74 + 0x54) = x;
            y                                  = (data_ov010_02152a2c[n] + 8) << 12;
            tmp[14]                            = y;
            tmp[26]                            = y;
            handCard->posX                     = y;
            tmp[15]                            = y;
            tmp[27]                            = y;
            *(s32 *) (handCard->unk_74 + 0x50) = y;
            handCard->velocity.y               = (handCard->velocity.y & ~0xc00) | 0xc00;
            q                                  = handCard->unk_74;
            *(s32 *) (q + 0x14)                = (*(s32 *) (q + 0x14) & ~0xc00) | 0x800;
            handCard->flags                    = (u32) handCard->flags & ~1;
            q                                  = handCard->unk_74;
            *(u32 *) (q + 4)                   = *(u32 *) (q + 4) & ~1;
            Sound_Play(0x25f);
            return;
        case 9: {
            u8 *o9;
            s32 n9;
            s32 m9;
            u8 *r9;
            u8 *o2;
            s32 j9;
            u8 *p9;

            if (Done(((CMooGooActor *) mover)->unk_74) == 0) {
                return;
            }
            SetAnim(mover, 0);
            ((u8 *) ((CMooGooActor *) mover)->scale.x + monkeyIndex * 0x2c)[0x56] = 0;
            q                                                                     = ((CMooGooActor *) mover)->unk_74;
            m9                                                                    = curPlayer * 0x28;
            *(u32 *) (q + 4)                                                      = *(u32 *) (q + 4) & ~1;
            q                                = *(u8 **) (((CMooGooActor *) mover)->unk_74 + 0x74);
            *(u32 *) (q + 4)                 = *(u32 *) (q + 4) & ~1;
            ((CMooGooActor *) mover)->unk_74 = 0;
            o9                               = (u8 *) ((CMooGooActor *) mover)->scale.x;
            e                                = o9 + m9;
            if (e[0x15b] & 1) {
                n9 = ((u32) (e[0x159] << 24)) >> 28;
                b  = o9[0x1e4];
                if (b < o9[0x1e5]) {
                    q         = o9 + 0x154 + m9;
                    pb        = q + n9;
                    q[n9]     = (*(u8 **) (o9 + 0x1c4))[b];
                    o9[0x1e4] = o9[0x1e4] + 1;
                } else {
                    q     = o9 + 0x154 + m9;
                    q[n9] = 0xff;
                    pb    = q + n9;
                }
                r9 = o9 + 0x13c + m9;
                CMooGooMonkey_SetCardSprite(o9, ((u8 **) r9)[n9], *pb);
                if ((data_ov010_02152da0 != 0 && curPlayer != WH_GetCurrentAid()) || ((o9 + m9)[0x15b] & 1)) {
                    q                = ((u8 **) r9)[n9];
                    *(u32 *) (q + 4) = *(u32 *) (q + 4) & ~1;
                    q                = *(u8 **) (((u8 **) r9)[n9] + 0x74);
                    *(u32 *) (q + 4) = *(u32 *) (q + 4) & ~1;
                }
                o2 = (u8 *) ((CMooGooActor *) mover)->scale.x;
                p9 = o2 + m9;
                j9 = 0;
                do {
                    if (p9[0x154] != 0xff) {
                        break;
                    }
                    j9 = j9 + 1;
                    p9 = p9 + 1;
                } while (j9 < 5);
                if (j9 >= 5) {
                    q     = o2 + 0x15b;
                    q[m9] = q[m9] | 4;
                }
            } else {
                *(s32 *) (o9 + 0xc) = 7;
            }
            o9 = (u8 *) ((CMooGooActor *) mover)->scale.x;
            f  = (o9 + m9)[0x15b];
            if (!(f & 4)) {
                if (f & 1) {
                    *(s32 *) (o9 + 0xc)                                        = 4;
                    *(s32 *) ((u8 *) ((CMooGooActor *) mover)->scale.x + 0x18) = 0x1e;
                } else {
                    (*(u8 **) (o9 + 0x1b0))[0xa0] = 1;
                }
                Fade(0x6d0);
            }
            CActorSprite_SetAnimation(mover, data_ov010_02152a5c, data_ov010_02152af4[4], 0);
            SetAnim(mover, 0xb);
            return;
        }
        case 10:
            if ((*(u16 *) &((CMooGooActor *) mover)->rot.x)-- != 0) {
                return;
            }
            SetAnim(mover, 0);
            *(s32 *) ((u8 *) ((CMooGooActor *) mover)->scale.x + 0xc) = 7;
            return;
        case 11:
            if (Done(mover) == 0) {
                return;
            }
            SetAnim(mover, 0);
            ((CMooGooActor *) mover)->flags = (u32) ((CMooGooActor *) mover)->flags & ~1;
            return;
    }
}
