/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

typedef struct {
    u16 v;
} H;

u8 *CMooGooMonkey_ChooseBetMonkey(u8 *, s32 *);
s32 Random_GetRange(s32, s32);
void CMooGooMonkey_PlaceBet(u8 *, s32);
void Text_SetLayer(H);
void Text_SetFont(s32, s32, s32);
void Text_SetLineHeight(s32);
void Bg_ClearMapRect(s32, s32, s32, s32, s32);
u8 *Text_GetString(s32);
void Text_DrawLine(s32, s32, s32, u8 *, s32);
s32 CMooGooMonkey_ChooseAttackCard(u8 *, s32 *, s32 *);
s32 CMooGooMonkey_ChooseProtectiveCard(u8 *, s32 *, s32 *);
void CMooGooMonkey_ChooseUsefulCard(u8 *, s32 *, s32 *);
void CMooGooMonkey_PlayCard(u8 *, s32);
void CMooGooMonkey_SetCardSprite(u8 *, u8 *, s32);
u16 WH_GetCurrentAid(void);
extern H data_ov010_02152634;
extern u8 data_ov010_02152a00;

/* Runs a computer player's turn according to step +0xC, with 30 frame pauses: bet, choice and play of the card,
 * draw, next player. */
void CMooGooMonkey_UpdateCpuTurn(u8 *self) {
    u8 f[8];
    s32 monkeyIndex;
    s32 chosenCard;
    s32 chosenSlot;
    u8 *x;
    s32 curPlayer;
    s32 i;
    s32 busy;
    s32 j;
    u8 *p;
    u8 *q;
    u8 *r;
    s32 hi;
    s32 m;
    s32 *w;
    s32 *z;
    s32 v;
    u8 *pp;

    curPlayer   = ((CMooGooMonkey *) self)->currentPlayer;
    x           = 0;
    monkeyIndex = 0;
    switch (((CMooGooMonkey *) self)->turnStep) {
        case 0:
            pp = f;
            i  = 0;
            p  = self;
            for (; i < 6; i++) {
                busy = 0;
                if ((p[0x58] & 1) == 0) {
                    for (j = 0; j < 4; j++) {
                        if (((u8 **) (p + 0x38))[j][0x80] == 0) {
                            busy = 1;
                            break;
                        }
                    }
                }
                if (busy != 0) {
                    *pp = 1;
                } else {
                    *pp         = 0;
                    monkeyIndex = monkeyIndex + 1;
                }
                p += 0x2c;
                pp++;
            }
            if (monkeyIndex < 6) {
                if (((CMooGooMonkey *) self)->state != 6) {
                    x = CMooGooMonkey_ChooseBetMonkey(self, &monkeyIndex);
                }
                if (x == 0) {
                    q = f;
                    r = self + curPlayer;
                    for (i = 0; i < 6; i++) {
                        if (*q != 0) {
                            monkeyIndex = r[0x53];
                            if (monkeyIndex > 0) {
                                monkeyIndex = i;
                                break;
                            }
                        }
                        q++;
                        r += 0x2c;
                    }
                    if (i >= 6) {
                        do {
                            monkeyIndex = Random_GetRange(0, 5);
                            if (f[monkeyIndex] != 0) {
                                x = (u8 *) 1;
                            }
                        } while (x == 0);
                    }
                }
                CMooGooMonkey_PlaceBet(self, monkeyIndex);
                q                                   = self + 0x159;
                v                                   = q[curPlayer * 0x28];
                q[curPlayer * 0x28]                 = (v & ~0xf) | ((u8) monkeyIndex & 0xf);
                ((CMooGooMonkey *) self)->waitTimer = 0x1e;
            } else {
                ((CMooGooMonkey *) self)->waitTimer = 0;
            }
            if (((CMooGooMonkey *) self)->state == 6) {
                ((CMooGooMonkey *) self)->turnStep = 2;
            } else {
                ((CMooGooMonkey *) self)->turnStep = 4;
            }
            return;
        case 2:
            v                                   = ((CMooGooMonkey *) self)->waitTimer;
            ((CMooGooMonkey *) self)->waitTimer = v - 1;
            if (v == 0) {
                ((CMooGooMonkey *) self)->gameFlags |= 4;
                ((CMooGooMonkey *) self)->turnStep = (s32) x;
            }
            return;
        case 4:
            v                                   = ((CMooGooMonkey *) self)->waitTimer;
            ((CMooGooMonkey *) self)->waitTimer = v - 1;
            if (v != 0) {
                return;
            }
            Text_SetLayer(data_ov010_02152634);
            Text_SetFont(3, 0, -1);
            Text_SetLineHeight(0xc);
            Bg_ClearMapRect(0, 0, 0, 0x20, 2);
            Text_DrawLine(0xa, 0x80, 2, Text_GetString(0x6d0), 1);
            if (CMooGooMonkey_ChooseAttackCard(self, &chosenCard, &chosenSlot) == 0) {
                if (CMooGooMonkey_ChooseProtectiveCard(self, &chosenCard, &chosenSlot) == 0) {
                    CMooGooMonkey_ChooseUsefulCard(self, &chosenCard, &chosenSlot);
                }
            }
            q                   = self + 0x159;
            v                   = q[curPlayer * 0x28];
            q[curPlayer * 0x28] = (v & ~0xf0) | (((u8) chosenSlot & 0xf) << 4);
            CMooGooMonkey_PlayCard(self, chosenCard);
            ((CMooGooMonkey *) self)->turnStep = 9;
            return;
        case 7:
            m  = curPlayer * 0x28;
            hi = (u32) (self[m + 0x159] << 24) >> 28;
            if (((CMooGooMonkey *) self)->drawIndex < ((CMooGooMonkey *) self)->deckSize) {
                v                                   = (((CMooGooMonkey *) self)->deck)[((CMooGooMonkey *) self)->drawIndex];
                q                                   = self + 0x154 + m;
                r                                   = q + hi;
                q[hi]                               = v;
                ((CMooGooMonkey *) self)->drawIndex = ((CMooGooMonkey *) self)->drawIndex + 1;
            } else {
                q     = self + 0x154 + m;
                q[hi] = 0xff;
                r     = q + hi;
            }
            w = (s32 *) (self + 0x13c + m);
            CMooGooMonkey_SetCardSprite(self, (u8 *) ((s32 **) w)[hi], *r);
            if ((data_ov010_02152a00 != 0 && curPlayer != WH_GetCurrentAid()) || (self[m + 0x15b] & 1)) {
                z = ((s32 **) w)[hi];
                z[1] &= ~1;
                z = ((s32 **) w)[hi];
                z = (s32 *) z[0x74 / 4];
                z[1] &= ~1;
            }
            q = self + m;
            j = 0;
            do {
                if (q[0x154] != 0xff) {
                    break;
                }
                j++;
                q++;
            } while (j < 5);
            if (j >= 5) {
                q = (u8 *) &((CMooGooMonkey *) self)->player0Flags;
                q[m] |= 4;
            }
            ((CMooGooMonkey *) self)->turnStep  = 8;
            ((CMooGooMonkey *) self)->waitTimer = 0x1e;
            return;
        case 8:
            v                                   = ((CMooGooMonkey *) self)->waitTimer;
            ((CMooGooMonkey *) self)->waitTimer = v - 1;
            if (v != 0) {
                return;
            }
            m = curPlayer * 0x28;
            p = self + m;
            q = (u8 *) &((CMooGooMonkey *) self)->player0Flags;
            q[m] &= ~2;
            do {
                if ((((CMooGooMonkey *) self)->gameFlags & 1) && (p[0x15b] & 1) == 0) {
                    r = p + (s32) x * 4;
                    z = *(s32 **) (r + 0x13c);
                    z[1] &= ~1;
                    z = *(s32 **) (r + 0x13c);
                    z = (s32 *) z[0x74 / 4];
                    z[1] &= ~1;
                }
                x = x + 1;
            } while ((s32) x < 5);
            v = curPlayer + 1;
            if (v > 2) {
                v = 0;
            }
            ((CMooGooMonkey *) self)->gameFlags |= 2;
            ((CMooGooMonkey *) self)->currentPlayer = v;
            ((CMooGooMonkey *) self)->turnStep      = 0;
            Text_SetLayer(data_ov010_02152634);
            Text_SetFont(3, 0, -1);
            Text_SetLineHeight(0xc);
            Bg_ClearMapRect(0, 0, 0, 0x20, 2);
            Text_DrawLine(0xa, 0x80, 2, Text_GetString(0x6cf), 1);
            return;
        case 9:
        default:
            return;
    }
}
