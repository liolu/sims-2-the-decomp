/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

extern u8 data_ov010_02152c34[];
extern u8 data_ov010_02152b9c[];
s32 Random_GetRange(s32, s32);
s32 CActorSprite_SetAnimation(void *, s32, u16, s32);
void CMooGooMonkey_RandomizeTopCards(void *);
s32 Sound_Play(s32);

/* Plays card card: 0 to 0x2F = monkey x 8 + value, 0x30/0x31 Bonko, 0x32/0x33 King Gorilla, 0x34/0x35 Rainbow
 * Gibbon; stacks it and starts the animation. */
void CMooGooMonkey_PlayCard(u8 *self, s32 card) {
    u8 *mover;
    u8 *monkeyRec;
    s32 monkeyIndex;
    s32 playedCard;
    s32 cardCount;
    s32 off;
    s32 animId;

    playedCard = card;
    mover      = *(u8 **) (self + 0x1B4);
    if (playedCard < 0x30) {
        monkeyIndex = playedCard / 8;
        if (playedCard % 8 == 7) {
            playedCard = Random_GetRange(0, 6) + monkeyIndex * 8;
        }
    } else {
        if (playedCard < 0x34) {
            monkeyIndex = ((CMooGooActor *) mover)->unk_9E;
        } else {
            monkeyIndex = 0;
        }
    }
    if (playedCard < 0x32) {
        off                              = monkeyIndex * 0x2C;
        cardCount                        = self[0x56 + off];
        self[0x56 + off]                 = cardCount + 1;
        *(self + off + cardCount + 0x48) = playedCard;
    }
    monkeyRec                        = self + monkeyIndex * 0x2C;
    ((CMooGooActor *) mover)->unk_A0 = playedCard;
    ((CMooGooActor *) mover)->unk_A1 = monkeyIndex;
    *(s32 *) (mover + 0x74)          = *(s32 *) (monkeyRec + 0x34);
    if (playedCard < 0x34) {
        CActorSprite_SetAnimation(mover, (s32) data_ov010_02152b9c, *(u16 *) (data_ov010_02152c34 + 6), 0);
        ((CMooGooActor *) mover)->velocity.x &= ~0x20000000;
        ((CMooGooActor *) mover)->flags |= 1;
        animId = 4;
    } else {
        CMooGooMonkey_RandomizeTopCards(self);
        *(s16 *) &((CMooGooActor *) mover)->rot.x = 0x28;
        ((CMooGooActor *) mover)->flags &= ~1;
        animId = 0xA;
    }
    if (mover[0x80] != (u8) animId) {
        mover[0x80] = (u8) animId;
        mover[0x82] |= 1;
        mover[0x81] = 0;
    }
    Sound_Play(0x25D);
}
