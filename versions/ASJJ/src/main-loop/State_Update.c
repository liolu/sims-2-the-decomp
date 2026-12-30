/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

extern M2C_UNK gState;
extern M2C_UNK gWorld;
void Sanity_Update(u8 *);
void Hotel_Update(u8 *);
void Bills_Update(u8 *);
void CActorHero_SetSkinTone(void *, u16, s32);
void Sound_Play(s32);
void Bubble_Show(void *, void *, s32, s32, s32);

/* Per-frame update of State: Sanity (+0x2164), construction work (+0x41F8), tan removed after one hour (+0x47C0,
 * +0x47C4), effect and sound 0x172 when money is earned. */
void State_Update(GameState *state) {
    CActor *hero;
    s32 elapsed;

    Sanity_Update((u8 *) &state->sanity);
    state->unk_21E1 = 0;
    Hotel_Update(state->hotel);
    Bills_Update((u8 *) state + 0x41ec);
    if (state->unk_47C8 != 0xFFFF) {
        elapsed = (s32) ((s64) * (s32 *) &state->now - state->unk_47CC);
        if (elapsed >= 0xE10) {
            hero = (*(GameWorld **) &gWorld)->player;
            CActorHero_SetSkinTone(hero, *(u16 *) &state->playerLook[18], 1);
            state->unk_47C8 = 0xFFFF;
        }
    }
    if (*(u8 *) (*(u8 **) &gState + 0x2008 + 0xF6C) == 0) {
        return;
    }
    Sound_Play(0x172);
    hero = (*(GameWorld **) &gWorld)->player;
    Bubble_Show((u8 *) hero + 0x214, hero, 3, 2, 0x24);
    *(u8 *) (*(u8 **) &gState + 0x2008 + 0xF6C) = 0;
}
