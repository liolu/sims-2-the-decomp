/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    s32 w[4];
} Q;
typedef struct {
    s32 o[3];
    s32 a;
    s32 n;
    Q e[3];
} B;

void Collision_SlideMove(void *, s32, s32, s32, s32);

/* Movement when not on the ground: slides on obstacles, writes the vector to outMove and returns to the ground
 * state if a flat enough plane is hit. */
void GroundMover_MoveAirborne(s32 *outMove, s32 *mover, s32 moveDir, s32 mesh) {
    volatile s32 d[8];
    B slide;
    s32 best;
    s32 idx;
    s32 heightA;
    s32 heightB;
    s32 w;

    if (mover[1] == 0) {
        outMove[0] = 0;
        outMove[1] = 0;
        outMove[2] = 0;
        return;
    }
    Collision_SlideMove(&slide, mover[0], mover[1], moveDir, mesh);
    mover[9] = slide.a;
    if (slide.n > 0) {
        best = 0;
        for (idx = 1; idx < slide.n; idx++) {
            heightA = slide.e[best].w[1];
            heightB = slide.e[idx].w[1];
            d[0]    = heightA;
            if (heightB > heightA) {
                best = idx;
            }
        }
        heightA = mover[3];
        d[1]    = heightA;
        if (slide.e[best].w[1] < heightA) {
            ((u8 *) mover)[0x14] = 0;
        } else {
            w                    = slide.e[best].w[0];
            d[2]                 = w;
            mover[6]             = w;
            w                    = slide.e[best].w[1];
            d[3]                 = w;
            mover[7]             = w;
            w                    = slide.e[best].w[2];
            d[4]                 = w;
            mover[8]             = w;
            ((u8 *) mover)[0x14] = 1;
        }
    } else {
        ((u8 *) mover)[0x14] = 0;
    }
    w          = slide.o[0];
    d[5]       = w;
    outMove[0] = w;
    w          = slide.o[1];
    d[6]       = w;
    outMove[1] = w;
    w          = slide.o[2];
    d[7]       = w;
    outMove[2] = w;
}
