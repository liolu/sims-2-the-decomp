#include "m2c.h"

/* Returns byte +4 of the video player: 1 when the video has finished. */
u8 Video_IsFinished(void *player) {
    return M2C_FIELD(player, u8 *, 4);
}
