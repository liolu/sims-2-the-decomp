/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u16 x, y;
    u16 touch;
    u16 validity;
} TPData;

typedef struct {
    u8 flags;
    u8 pad1;
    TPData hist[5];
    TPData cur[4];
    u8 pts[5][2];
    u8 pressed;
    u8 idx;
} TP;

static inline void CP_SetDiv32_32(u32 numer, u32 denom) {
    *(volatile u16 *) 0x04000280 = 0;
    *(volatile u32 *) 0x04000290 = numer;
    *(volatile u64 *) 0x04000298 = denom;
}

static inline void CP_WaitDiv(void) {
    while (*(volatile u16 *) 0x04000280 & 0x8000) {
    }
}

static inline s32 CP_GetDivRemainder32(void) {
    return *(volatile s32 *) 0x040002A8;
}

/* Writes the current and previous stylus positions into curPos and prevPos, and returns 1 if it moved. */
s32 Stylus_GetMovement(TP *tp, u8 *curPos, u8 *prevPos) {
    s32 moved;
    u8 x;
    u8 y;
    u8 *sample;
    s32 index;
    s32 oldIndex;

    sample     = tp->pts[tp->idx];
    x          = sample[0];
    y          = sample[1];
    curPos[0]  = x;
    curPos[1]  = y;
    prevPos[0] = x;
    prevPos[1] = y;
    moved      = 0;
    index      = tp->idx;
    CP_SetDiv32_32(index + 4, 5);
    CP_WaitDiv();
    oldIndex = CP_GetDivRemainder32();
    if (tp->pts[oldIndex][0] != 0xFF) {
        curPos[0] = tp->pts[oldIndex][0];
        curPos[1] = tp->pts[oldIndex][1];
        if (curPos[0] != prevPos[0] || curPos[1] != prevPos[1]) {
            moved = 1;
        }
    }
    return moved;
}
