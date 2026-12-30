/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

extern u8 gRoomLightTracks;
extern u8 data_02121c38;
extern u8 data_02121c48;
extern u8 gState;

typedef struct {
    s32 a, b, c;
} T3;
typedef struct {
    s32 v;
} W;

s32 FX_Div(s32, s32);

void RoomLight_Interpolate(void *, s32, void *, W);

/* Picks the lighting tracks of roomId roomId (table gRoomLightTracks, 0x10 bytes per roomId; 0x21 and above are
 * menu settings) and computes them for the current time. */
void RoomLight_Load(RoomLighting *lighting, s32 roomId) {
    s32 w[6];
    T3 clock;
    u8 **tracks;
    u8 *p;
    s32 i;
    s32 ib;
    u8 *pb;
    s32 ic;
    u8 *pc;
    s32 j;
    u8 *setCursor;
    s32 dayTime;
    s32 s;
    s32 q;

    tracks = (u8 **) lighting;
    if (roomId < 0x21) {
        p = &gRoomLightTracks + roomId * 0x10;
        for (i = 0; i < 2; i++) {
            tracks[i] = p;
            p += 8;
        }
    } else if (roomId == 0x21) {
        pb = &data_02121c38;
        for (ib = 0; ib < 2; ib++) {
            tracks[ib] = pb;
            pb += 8;
        }
    } else {
        pc = &data_02121c48;
        for (ic = 0; ic < 2; ic++) {
            tracks[ic] = pc;
            pc += 8;
        }
    }
    clock                   = *(T3 *) (*(u8 **) &gState + 0x4808);
    s                       = clock.b * 0x3C + clock.a * 0xE10;
    dayTime                 = FX_Div((*(volatile s32 *) &w[3] = 0x15180000, clock.c + s) << 12, w[4] = 0x15180000);
    *(volatile s32 *) &w[2] = dayTime;
    *(volatile s32 *) &w[5] = dayTime;
    *(volatile s32 *) &w[0] = dayTime;
    *(volatile s32 *) &w[1] = dayTime;
    lighting->timeOfDay     = dayTime;
    setCursor               = (u8 *) lighting + 8;
    for (j = 0; j < 2; j++) {
        RoomLight_Interpolate(lighting, (s32) tracks[j], setCursor, *(W *) &lighting->timeOfDay);
        setCursor += 0x38;
    }
}
