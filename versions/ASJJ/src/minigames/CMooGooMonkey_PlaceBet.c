/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u8 *p[4];
    u8 pad0[0xb];
    u8 c[4];
    u8 d;
    u8 pad1[0xc];
} G;

typedef struct {
    u8 pad[0x38];
    G g[4];
} S;

void CActorSprite_ReleasePalette(u8 *);
void CActorSprite_SetPaletteSlot(u8 *, s32);
void CActorSprite_SetResource(u8 *, s32);
void Text_SetFont(s32, s32, s32);
s32 Text_FormatNumber(s32, s32 *);
void CActorSprite_SetText(s32, s32);
void Sound_Play(s32);
extern s32 data_ov010_0215276c[];

/* Places a fruit of the current player on monkey monkey (4 spots): shows its icon, raises bets and score,
 * refreshes the 3 scores and plays sound 0x261. */
void CMooGooMonkey_PlaceBet(u8 *self, s32 monkey) {
    S *s;
    u8 curPlayer;
    s32 i;
    s32 k;
    s32 buf[4];

    s         = (S *) self;
    curPlayer = self[0x1E6];
    for (i = 0; i < 4; i++) {
        if (s->g[monkey].p[i][0x80] != 0) {
            continue;
        }
        s->g[monkey].p[i][0x87] = curPlayer;
        CActorSprite_ReleasePalette(s->g[monkey].p[i]);
        if (s->g[monkey].p[i][0x87] == 0) {
            CActorSprite_SetPaletteSlot(s->g[monkey].p[i], 8);
        } else {
            CActorSprite_SetPaletteSlot(s->g[monkey].p[i], 7);
        }
        CActorSprite_SetResource(s->g[monkey].p[i], data_ov010_0215276c[curPlayer]);
        *(u32 *) (s->g[monkey].p[i] + 4) |= 1;
        s->g[monkey].p[i][0x80] = 1;
        s->g[monkey].c[curPlayer] += 1;
        (self + 0x15A)[curPlayer * 0x28] += 1;
        s->g[monkey].d += 1;
        Text_SetFont(3, 0xC, 0);
        for (k = 0; k < 3; k++) {
            CActorSprite_SetText(*(s32 *) (self + 0x138), Text_FormatNumber(self[0x15A], buf));
            self += 0x28;
        }
        Sound_Play(0x261);
        return;
    }
}
