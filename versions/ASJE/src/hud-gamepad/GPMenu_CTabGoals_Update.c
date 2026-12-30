/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

extern u8 *gState;

void GPMenu_CTabGoals_RebuildList(u8 *);
void Bg_SetScrollY(s32, s32);

/* Updates the Goals tab: rebuilds the list if it changed (State+0x2EE4) and animates the scrolling by 4 pixels per
 * frame. */
void GPMenu_CTabGoals_Update(GPMenu_CTabGoals *self) {
    volatile s32 scratch[13];
    u8 changed;
    GameState *state;
    s32 scrollGoal;

    ((u8 *) state) = gState;
    if (self->needsRebuild != 0 || (changed = state->unk_2EE4, state->unk_2EE4 = 0, changed != 0)) {
        GPMenu_CTabGoals_RebuildList(((u8 *) self));
    }
    scrollGoal  = self->scrollTarget;
    scratch[11] = scrollGoal;
    scratch[2]  = scrollGoal;
    if (self->scrollPos < scrollGoal) {
        scratch[0]      = 0x4000;
        scratch[3]      = 0x4000;
        self->scrollPos = self->scrollPos + 0x4000;
        scrollGoal      = self->scrollTarget;
        scratch[10]     = scrollGoal;
        scratch[4]      = scrollGoal;
        if (self->scrollPos > scrollGoal) {
            scratch[5]      = scrollGoal;
            self->scrollPos = scrollGoal;
        }
    } else {
        scratch[6] = scrollGoal;
        if (self->scrollPos > scrollGoal) {
            scratch[1]      = 0x4000;
            scratch[7]      = 0x4000;
            self->scrollPos = self->scrollPos - 0x4000;
            scrollGoal      = self->scrollTarget;
            scratch[12]     = scrollGoal;
            scratch[8]      = scrollGoal;
            if (self->scrollPos < scrollGoal) {
                scratch[9]      = scrollGoal;
                self->scrollPos = scrollGoal;
            }
        }
    }
    Bg_SetScrollY(3, (0 - ((self->scrollPos >> 0xC) + 0x35)) << 0x10);
    Bg_SetScrollY(1, (0 - ((self->scrollPos >> 0xC) + 0x32)) << 0x10);
    self->needsRebuild = 0;
}
