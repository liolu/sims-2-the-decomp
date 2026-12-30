/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"
extern u8 *gGame;
void Sound_Play(s32 a);

/* Unlocks goal goal (bit 1), plays sound 0x15A and shows text 0x990; script = script run on closing. No effect in
 * mission 4. */
void Goal_Unlock(GoalData *goals, s32 goal, s32 script) {
    u8 *popup;
    u8 *goalFlags;
    if (goals->mission == 4) {
        return;
    }
    if ((*(u8 *) ((u8 *) goals + goal + 1) & 1) == 1) {
        return;
    }
    Sound_Play(0x15A);
    popup                                        = gGame;
    ((CPopupManager *) popup)->unk_18            = (u8) script;
    popup                                        = gGame;
    ((CPopupManager *) popup)->pendingPopupText  = 0x990;
    ((CPopupManager *) popup)->pendingPopupTitle = -1;
    popup[0xE40]                                 = 1;
    goalFlags                                    = goals->goals;
    goalFlags[goal] |= 1;
}
