/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK Sound_Play(s32);
s32 Random_GetRange(s32, s32);
M2C_UNK CMooGooMonkey_CreateShuffleEffect(void *, s32);

/* Rainbow Gibbon effect: randomly replaces the top card under each of the 6 monkeys and starts the visual effect;
 * plays sound 0x262. */
void CMooGooMonkey_RandomizeTopCards(u8 *self) {
    s32 i         = 0;
    u8 *p         = self;
    s32 firstCard = i;
    s32 cardCount;

    for (; i < 6; i++) {
        cardCount = p[0x56];
        if (cardCount > 0) {
            u8 *q   = (u8 *) ((u32) p + (u32) (cardCount - 1));
            s32 v   = Random_GetRange(0, 6);
            q[0x48] = (u8) (v + firstCard);
            CMooGooMonkey_CreateShuffleEffect(self, i);
        }
        p += 0x2C;
        firstCard += 8;
    }
    Sound_Play(0x262);
}
