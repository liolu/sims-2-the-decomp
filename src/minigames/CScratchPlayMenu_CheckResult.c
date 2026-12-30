/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

typedef struct {
    u16 a;
    u16 b;
} U16Pair;

extern u8 gGame;
extern u8 data_ov013_0214b010;
void Text_SetNumberParam(void *, s32);
void Game_ShowPopup(void *, s32, s32, s32, s32, s32);
void Sound_Play(s32);

/* Counts the revealed symbols: 3 identical shows the prize (text 0x13D, returns 2); 5 boxes without a triple shows
 * the loss (0x13E, returns 3). */
s32 CScratchPlayMenu_CheckResult(CScratchPlayMenu *self) {
    volatile U16Pair matches;
    volatile u16 *q;
    u16 i;
    u16 revealed;
    s32 r0 = self->ticketState;

    if (r0 != 1) {
        return r0;
    }
    if (self->revealedCount > 2) {
        q        = (volatile u16 *) &matches;
        revealed = 0;
        q[0]     = revealed;
        q[1]     = revealed;
        i        = revealed;
        do {
            u8 *box = (u8 *) self + i * 12;
            if (*(s8 *) (box + 0x2D) == 2) {
                revealed++;
                if (*(s32 *) (box + 0x24) == self->symbolA) {
                    matches.a++;
                }
                if (*(s32 *) (box + 0x24) == self->symbolB) {
                    matches.b++;
                }
            }
            i++;
        } while (i < 8);

        if (matches.a == 3 || matches.b == 3) {
            Text_SetNumberParam((void *) self->prize, 0);
            Game_ShowPopup(*(void **) &gGame, 0x13D, -1, 0, 1, 1);
            Sound_Play(*(s32 *) ((u8 *) &data_ov013_0214b010 + self->unk_8 * 16));
            return 2;
        }
        if (revealed == 5) {
            Game_ShowPopup(*(void **) &gGame, 0x13E, -1, 0, 2, 1);
            return 3;
        }
    }
    return 1;
}
