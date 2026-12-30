/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

void GroundMover_MoveAirborne(u8 *, u8 *, s32, s32);
void Collision_MoveOnGround(void *o, s32 a, s32 b, s32 c, s32 d, void *e, s32 f, s32 g, s32 h);

/* Moves an actor, on the ground with steps and slopes or in the air; writes the allowed vector to outMove and
 * updates ground flag (+0x14), normal (+0x18) and surface (+0x24). */
void GroundMover_Move(u8 *outMove, u8 *mover, s32 moveDir, s32 mesh) {
    volatile s32 deadStore[6];
    s32 result[10];

    if (((GroundMover *) mover)->onGround == 0) {
        GroundMover_MoveAirborne(outMove, mover, moveDir, mesh);
        return;
    }
    if (((GroundMover *) mover)->box == 0) {
        *(s32 *) outMove       = 0;
        *(s32 *) (outMove + 4) = 0;
        *(s32 *) (outMove + 8) = 0;
        return;
    }
    Collision_MoveOnGround(result, *(s32 *) mover, ((GroundMover *) mover)->box, moveDir, mesh,
                           (u8 *) &((GroundMover *) mover)->normalX, ((GroundMover *) mover)->minNormalY,
                           ((GroundMover *) mover)->snapDistance, ((GroundMover *) mover)->stepHeight);
    ((GroundMover *) mover)->onGround = (result[4] != 0) ? 1 : 0;
    deadStore[0]                      = result[5];
    ((GroundMover *) mover)->normalX  = result[5];
    deadStore[1]                      = result[6];
    ((GroundMover *) mover)->normalY  = result[6];
    deadStore[2]                      = result[7];
    ((GroundMover *) mover)->normalZ  = result[7];
    ((GroundMover *) mover)->surface  = result[3];
    deadStore[3]                      = result[0];
    *(s32 *) outMove                  = result[0];
    deadStore[4]                      = result[1];
    *(s32 *) (outMove + 4)            = result[1];
    deadStore[5]                      = result[2];
    *(s32 *) (outMove + 8)            = result[2];
}
