/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

extern "C" {

typedef struct {
    u16 v;
} S16;

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 &operator=(Fx32 b) {
        v = b.v;
        return *this;
    }
};
struct Vec2 {
    Fx32 x, y;
    Vec2() {}
    Vec2(const Fx32 &ax, const Fx32 &ay) :
        x(ax),
        y(ay) {}
    Vec2 &operator=(const Vec2 &b) {
        x = b.x;
        y = b.y;
        return *this;
    }
};

extern void Bg_ClearMapRect(s32, s32, s32, s32, s32);
extern void Text_DrawLine(s32, s32, s32, u8 *, s32);
extern void Text_SetLineHeight(s32);
extern void Text_SetFont(s32, s32, s32);
extern void Text_SetLayer(S16);
extern u8 *Text_GetString(s32);
extern s32 WH_GetCurrentAid(void);
extern void Sound_Play(s32);
extern void CMooGooMonkey_PlaceBet(u8 *, s32);
extern void CMooGooMonkey_SetCardSprite(u8 *, u8 *, s32);
extern s32 CActorSprite_SetAnimation(u8 *, void *, u16, s32);
extern s32 Text_FormatNumber(s32, u8 *);
extern void CActorSprite_SetText(s32, s32);
extern S16 data_ov010_02152634;
extern u8 data_ov010_02152a00;
extern u8 data_ov010_02152a04;
extern u8 *gPad;
extern u8 *gState;
extern u8 data_ov010_02152760[];
extern u16 data_ov010_02152754[];
extern u8 data_ov010_021526bc[];

static inline void Fade(s32 id) {
    Text_SetLayer(data_ov010_02152634);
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

static inline u8 *Player(s32 idx) {
    u8 *t = *(u8 **) (gState + 0x47a4);
    if (idx < 0) {
        idx = WH_GetCurrentAid();
    }
    return t + idx * 0x4c;
}

typedef struct {
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 b3 : 1;
    u8 b4 : 1;
    u8 b5 : 1;
} Touch;
extern Touch *gStylus;

typedef struct {
    u8 pad[0x38];
    u8 *spr[8];
} Row;
static inline u8 *Slot(Row *r, u32 j) {
    return r->spr[j];
}

static inline void Hide(u8 *e, u32 i) {
    u8 *p            = e + i * 4;
    u8 *q            = *(u8 **) (p + 0x13c);
    *(u32 *) (q + 4) = *(u32 *) (q + 4) & ~1;
    q                = *(u8 **) (*(u8 **) (p + 0x13c) + 0x74);
    *(u32 *) (q + 4) = *(u32 *) (q + 4) & ~1;
}

/* Local play: only the key cancels. The touch test on the other path has no effect and leaves no code, but without a
   dead test there the compiler predicates `return 1` (movne/bne). Which field the original tested is unknown. */
static inline s32 Pressed(s32 idx) {
    s32 btn;
    if (data_ov010_02152a00 == 0) {
        if (!(*(u16 *) (gPad + 6) & 2)) {
            if (gStylus->b4) {
                btn = 1;
            }
        } else {
            return 1;
        }
    }
    if (data_ov010_02152a00 != 0 && (*(s8 *) (Player(idx) + 0x232) == 4 || (*(u16 *) (Player(idx) + 0x220) & 2))) {
        return 1;
    }
    return 0;
}

/* Runs a human player's turn according to step +0xC: 1 bet, 3 choose a card, 5 aim at a monkey, 7 draw, 8 next
 * player; also handles cancelling. */
void CMooGooMonkey_UpdateHumanTurn(u8 *self) {
    u8 *mover;
    u8 monkeyIndex;
    u8 curPlayer;
    u32 localPlayer;
    s32 i0;
    s32 found;
    s32 j0;
    u8 *p0;
    u8 *q;
    u8 *pb;
    s32 m3;
    s32 n3;
    u32 k3;
    u8 *r3;
    s32 i3;
    s32 m5;
    s32 n5;
    s32 m6;
    s32 n6;
    u8 *r6;
    u32 a7;
    u32 b7;
    u8 *e7;
    s32 n7;
    s32 m7;
    u8 *r7;
    s32 j7;
    u8 *p7;
    s32 i8;
    u8 *e8;
    s32 nextPlayer;
    u8 *e4;
    s32 n4;
    u8 buf[20];

    mover       = *(u8 **) (self + 0x1b4);
    curPlayer   = self[0x1e6];
    monkeyIndex = ((CMooGooActor *) mover)->unk_9C;
    localPlayer = (self[0x1ea] & 1) ? 0 : curPlayer;
    switch (*(u32 *) (self + 0xc)) {
        case 1:
        case 9:
            break;
        case 0:
            p0 = self;
            for (i0 = 0; i0 < 6; i0++) {
                found = 0;
                if (!(p0[0x58] & 1)) {
                    for (j0 = 0; j0 < 4; j0++) {
                        if (Slot((Row *) p0, j0)[0x80] == 0) {
                            found = 1;
                            break;
                        }
                    }
                }
                if (found) {
                    break;
                }
                p0 += 0x2c;
            }
            if (i0 < 6) {
                *(u32 *) (self + 0xc) = 1;
                break;
            }
            *(u32 *) (self + 0xc) = 3;
            Fade(0x6d0);
            monkeyIndex         = ((CMooGooActor *) mover)->unk_9C;
            q                   = self + 0x15b;
            q[curPlayer * 0x28] = q[curPlayer * 0x28] | 0x10;
            break;
        case 2:
            CMooGooMonkey_PlaceBet(self, monkeyIndex);
            if (*(s32 *) (self + 0x1c) == 6) {
                ((CMooGooActor *) mover)->flags = (u32) ((CMooGooActor *) mover)->flags & ~1;
                self[0x1ea]                     = self[0x1ea] | 4;
                *(u32 *) (self + 0xc)           = 0;
            } else {
                ((CMooGooActor *) mover)->unk_9D = monkeyIndex;
                *(u32 *) (self + 0xc)            = 3;
                Fade(0x6d0);
                monkeyIndex = ((CMooGooActor *) mover)->unk_9C;
                if (!(self[0x1ea] & 0x20) && data_ov010_02152a04 == 0 && self[0x1e7] == 0 && data_ov010_02152a00 == 0) {
                    *(s32 *) (self + 0x1c) = 2;
                    *(s32 *) (self + 8)    = 0xd;
                    self[0x1e8]            = 2;
                    self[0x1ea]            = self[0x1ea] | 0x20;
                }
            }
            Sound_Play(0x159);
            break;
        case 3:
            if (Pressed(curPlayer)) {
                m3 = curPlayer * 0x28;
                if (!((self + m3)[0x15b] & 0x10)) {
                    monkeyIndex           = ((CMooGooActor *) mover)->unk_9D;
                    n3                    = monkeyIndex * 0x2c;
                    *(u32 *) (self + 0xc) = 1;
                    q                     = self + 0x57;
                    q[n3]                 = q[n3] - 1;
                    k3                    = q[n3];
                    r3                    = self + 0x38 + n3;
                    q                     = ((u8 **) r3)[k3];
                    *(u32 *) (q + 4)      = *(u32 *) (q + 4) & ~1;
                    q                     = self + 0x53 + n3;
                    q[curPlayer]          = q[curPlayer] - 1;
                    q                     = self + 0x15a;
                    q[m3]                 = q[m3] - 1;
                    Text_SetFont(3, 0xc, 0);
                    for (i3 = 0; i3 < 3; i3++) {
                        CActorSprite_SetText(*(s32 *) (self + 0x138), Text_FormatNumber(self[0x15a], buf));
                        self += 0x28;
                    }
                    ((u8 **) r3)[k3][0x80] = 0;
                    Fade(0x6cf);
                    Sound_Play(0x160);
                }
            }
            break;
        case 4:
            e4                                            = self + curPlayer * 0x28;
            n4                                            = ((u32) (e4[0x159] << 24)) >> 28;
            ((CMooGooActor *) mover)->unk_A0              = e4[n4 + 0x154];
            ((Vec2 *) &((CMooGooActor *) mover)->posX)->x = Fx32((data_ov010_02152760[(u32) (n4 + 6)] + 8) << 12);
            ((Vec2 *) &((CMooGooActor *) mover)->posX)->y = Fx32(0x80000);
            *(u32 *) (self + 0xc)                         = 9;
            SetAnim(mover, 1);
            CActorSprite_SetAnimation(mover, data_ov010_021526bc, data_ov010_02152754[1], 0);
            ((CMooGooActor *) mover)->velocity.x = (u32) ((CMooGooActor *) mover)->velocity.x | 0x20000000;
            ((CMooGooActor *) mover)->flags      = (u32) ((CMooGooActor *) mover)->flags | 1;
            break;
        case 5:
            m5 = curPlayer * 0x28;
            n5 = ((u32) ((self + m5)[0x159] << 24)) >> 28;
            if (Pressed(curPlayer)) {
                *(u32 *) (self + 0xc) = 3;
                CActorSprite_SetAnimation(mover, data_ov010_021526bc, data_ov010_02152754[4], 0);
                ((CMooGooActor *) mover)->velocity.x = (u32) ((CMooGooActor *) mover)->velocity.x | 0x20000000;
                SetAnim(mover, 0xb);
                if (data_ov010_02152a00 == 0 || localPlayer == WH_GetCurrentAid()) {
                    q                = *(u8 **) (self + m5 + n5 * 4 + 0x13c);
                    *(u32 *) (q + 4) = *(u32 *) (q + 4) | 1;
                }
                if (data_ov010_02152a00 != 0 && localPlayer != WH_GetCurrentAid()) {
                    ((CMooGooActor *) mover)->flags = (u32) ((CMooGooActor *) mover)->flags & ~1;
                }
                Sound_Play(0x160);
                Fade(0x6d0);
            }
            break;
        case 6:
            m6                               = curPlayer * 0x28;
            n6                               = ((u32) ((self + m6)[0x159] << 24)) >> 28;
            ((CMooGooActor *) mover)->unk_9E = monkeyIndex;
            SetAnim(mover, 2);
            CActorSprite_SetAnimation(mover, data_ov010_021526bc, data_ov010_02152754[2], 0);
            r6                    = self + 0x13c + m6;
            q                     = ((u8 **) r6)[n6];
            *(u32 *) (q + 4)      = *(u32 *) (q + 4) & ~1;
            q                     = *(u8 **) (((u8 **) r6)[n6] + 0x74);
            *(u32 *) (q + 4)      = *(u32 *) (q + 4) & ~1;
            *(u32 *) (self + 0xc) = 9;
            Sound_Play(0x159);
            break;
        case 7:
            b7 = self[0x1e5];
            a7 = self[0x1e4];
            if (a7 < b7) {
                e7                              = self + curPlayer * 0x28;
                (*(u8 **) (self + 0x1b0))[0x9c] = curPlayer;
                (*(u8 **) (self + 0x1b0))[0x9f] = ((u32) (e7[0x159] << 24)) >> 28;
                SetAnim(*(u8 **) (self + 0x1b0), 2);
                *(u32 *) (*(u8 **) (self + 0x1b0) + 4) = *(u32 *) (*(u8 **) (self + 0x1b0) + 4) | 0x10;
                *(u32 *) (self + 0xc)                  = 9;
                break;
            }
            m7 = curPlayer * 0x28;
            n7 = ((u32) ((self + m7)[0x159] << 24)) >> 28;
            if (a7 < b7) {
                q           = self + 0x154 + m7;
                pb          = q + n7;
                q[n7]       = (*(u8 **) (self + 0x1c4))[a7];
                self[0x1e4] = self[0x1e4] + 1;
            } else {
                q     = self + 0x154 + m7;
                q[n7] = 0xff;
                pb    = q + n7;
            }
            r7 = self + 0x13c + m7;
            CMooGooMonkey_SetCardSprite(self, ((u8 **) r7)[n7], *pb);
            if ((data_ov010_02152a00 != 0 && curPlayer != WH_GetCurrentAid()) || (self[m7 + 0x15b] & 1)) {
                q                = ((u8 **) r7)[n7];
                *(u32 *) (q + 4) = *(u32 *) (q + 4) & ~1;
                q                = *(u8 **) (((u8 **) r7)[n7] + 0x74);
                *(u32 *) (q + 4) = *(u32 *) (q + 4) & ~1;
            }
            p7 = self + m7;
            j7 = 0;
            do {
                if (p7[0x154] != 0xff) {
                    break;
                }
                j7 = j7 + 1;
                p7 = p7 + 1;
            } while (j7 < 5);
            if (j7 >= 5) {
                q     = self + 0x15b;
                q[m7] = q[m7] | 4;
            }
            if ((*(u8 **) (self + 0x1b0))[0xa0] == 1 && !(self[m7 + 0x15b] & 4)) {
                monkeyIndex                     = ((CMooGooActor *) mover)->unk_9C;
                *(u32 *) (self + 0xc)           = 3;
                (*(u8 **) (self + 0x1b0))[0xa0] = 0;
            } else {
                *(u32 *) (self + 0xc) = 8;
            }
            break;
        case 8:
            e8 = self + curPlayer * 0x28;
            for (i8 = 0; i8 < 5; i8++) {
                if ((self[0x1ea] & 1) && !(e8[0x15b] & 1)) {
                    Hide(e8, i8);
                }
            }
            nextPlayer = curPlayer + 1;
            if (nextPlayer > 2) {
                nextPlayer = 0;
            }
            self[0x1ea]           = self[0x1ea] | 2;
            self[0x1e6]           = nextPlayer;
            *(u32 *) (self + 0xc) = 0;
            Fade(0x6cf);
            ((CMooGooActor *) mover)->flags = (u32) ((CMooGooActor *) mover)->flags & ~1;
            break;
    }
    if (monkeyIndex != ((CMooGooActor *) mover)->unk_9C) {
        ((CMooGooActor *) mover)->unk_9C = monkeyIndex;
        Sound_Play(0x161);
    }
}
}
