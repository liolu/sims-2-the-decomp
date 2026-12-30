#include "game.h"
#include "m2c.h"

/* Returns the number of frames elapsed since start-up (Game+0xE30). */
s32 Game_GetFrameCount(CPopupManager *game) {
    return game->frameCount;
}
