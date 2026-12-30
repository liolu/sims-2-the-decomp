/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "m2c.h"

s32 Random_GetUpTo(M2C_UNK);
M2C_UNK SocialGame_SetMode(void *, M2C_UNK);

/* Compares the chosen action choice (0 to 2) to the expected one (+0xC4): right and in time wins the round (mode
 * 5), else the round is lost (mode 6). */
void SocialGame_ResolveChoice(SocialGameState *game, s32 choice) {
    s32 expected;

    if ((game->mode == 1) && (choice == game->expectedAction)) {
        SocialGame_SetMode(game, 5);
        return;
    }
    if (game->expectedAction == 3) {
        game->expectedAction = (s32) (Random_GetUpTo(0xFF) & 1);
        expected             = game->expectedAction;
        if (expected == choice) {
            game->expectedAction = (s32) (expected + 1);
        }
    }
    SocialGame_SetMode(game, 6);
}
