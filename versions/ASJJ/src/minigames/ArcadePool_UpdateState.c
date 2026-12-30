/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

extern PoolState *gArcadePool;

/* Deluxe Pool: derives the character state from its velocity (0 still, 1 left, 2 right or vertical) and awards 1
 * point every 32 frames of movement. */
void ArcadePool_UpdateState(void) {
    volatile s32 scratch[6];
    s32 oldState;
    s32 newScore;
    PoolState *pool;
    enum {
        ZERO = 0
    } z;

    z             = 0;
    ((u8 *) pool) = (u8 *) ((void *) gArcadePool);
    oldState      = pool->state;
    scratch[0]    = z;
    scratch[3]    = z;
    if (pool->velX < z) {
        pool->state = 1;
    } else {
        scratch[1] = 0;
        scratch[4] = 0;
        if (pool->velX > z || (scratch[2] = 0, scratch[5] = 0, pool->velY != z)) {
            pool->state = 2;
        } else {
            pool->state = 0;
        }
    }
    gArcadePool->timer = gArcadePool->timer + 1;
    gArcadePool->frame = gArcadePool->frame + 1;
    if (gArcadePool->state != oldState) {
        gArcadePool->frame = 0;
    }
    if ((gArcadePool->state != 0) && !(gArcadePool->timer & 0x1F)) {
        gArcadePool->score = gArcadePool->score + 1;
    }
    newScore = gArcadePool->score;
    if (newScore > gArcadePool->best) {
        gArcadePool->best = newScore;
    }
}
