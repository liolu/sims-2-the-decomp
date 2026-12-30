/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

struct Fx32 {
    s32 v;
};

struct W3 {
    s32 w[3];
};

struct Obj {
    u8 pad0[0x44];
    s32 f44;
    s32 f48;
    u8 f4c;
    u8 f4d;
    u16 f4e;
    u16 f50;
};

struct Q {
    u8 pad[0x78];
    s32 x;
    s32 y;
    s32 z;
};

struct G1 {
    u8 pad[0xf4];
    s32 ff4;
    Q *q;
};

struct Cam {
    u8 pad[8];
    s32 f8;
};

extern "C" {
extern u8 *gState;
extern G1 *gWorld;
extern Cam gCamera;
extern Fx32 data_0213e0ac;
extern s32 data_0213e090;

s32 Random_GetUpTo(s32);
s32 Sound_PlayAt(s32, void *);
s32 Random_GetRange(s32, s32);
s32 State_IsRaining(void *);
s32 Sound_Play(s32);
u8 Fire_GetCount(void *, s32);
void Weather_Set(void *, u8, Fx32);
void Sound_Stop(s32);
void Sound_SetVolume(s32, s32);
void Weather_Update(void *);

/* Picks from the room, time and night the two ambient sounds (+0x44, +0x48) and the sky or weather effect; in the
 * desert, handles the dangerous edges. */
void CMap_UpdateAmbience(Obj *self, s32 resetStrength) {
    Fx32 strength;
    u8 frame[0x114];
    s32 weatherType;
    s32 loopSound;
    s32 pointSound;
    s32 volume;
    s32 roomId;
    s32 t;
    s32 x;
    s32 z;
    u8 *state;
    u8 weatherCode;
    u32 hour;

    if (self->f4d != 0) {
        roomId                  = gWorld->ff4;
        *(s32 *) (frame + 0xa4) = 0;
        *(s32 *) (frame + 0xa8) = 0;
        *(s32 *) (frame + 0xac) = 0;
        strength.v              = 0xcc;
        *(W3 *) (frame + 0xb0)  = *(W3 *) ((GameState *) gState)->time;
        loopSound               = 0x2a0;
        pointSound              = loopSound;
        weatherType             = 1;
        volume                  = 0x40;
        switch (roomId) {
            case 7:
                loopSound = 0x12;
                break;
            case 9:
                if (*(u32 *) (frame + 0xb0) > 7 && *(u32 *) (frame + 0xb0) < 20) {
                    weatherType = 6;
                }
                break;
            case 11:
                loopSound = 0xef;
                volume    = 0x1c;
                break;
            case 21:
                *(s32 *) (frame + 0xec) = 0;
                *(s32 *) (frame + 0xf0) = 0x6000;
                *(s32 *) (frame + 0xf4) = -0x23000;
                *(s32 *) (frame + 0xa4) = 0;
                *(s32 *) (frame + 0x80) = 0x6000;
                *(s32 *) (frame + 0xa8) = 0x6000;
                *(s32 *) (frame + 0x84) = -0x23000;
                *(s32 *) (frame + 0xac) = -0x23000;
                loopSound               = 0xbe;
                volume                  = 0xc;
                pointSound              = 0x1d;
                break;
            case 10:
                loopSound   = 0x16;
                weatherType = 0xb;
                break;
            case 19:
                *(s32 *) (frame + 0xf8)  = -0x46000;
                *(s32 *) (frame + 0xfc)  = 0;
                *(s32 *) (frame + 0x100) = -0x5f000;
                *(s32 *) (frame + 0xa4)  = -0x46000;
                *(s32 *) (frame + 0x88)  = 0;
                *(s32 *) (frame + 0xa8)  = 0;
                *(s32 *) (frame + 0x8c)  = -0x5f000;
                *(s32 *) (frame + 0xac)  = -0x5f000;
                pointSound               = 0xbe;
                break;
            case 15:
                loopSound = 0x17;
                break;
            case 2:
                *(s32 *) (frame + 0x104) = 0;
                *(s32 *) (frame + 0x108) = 0;
                *(s32 *) (frame + 0x10c) = -0x91000;
                *(s32 *) (frame + 0xa4)  = 0;
                *(s32 *) (frame + 0x90)  = 0;
                *(s32 *) (frame + 0xa8)  = 0;
                *(s32 *) (frame + 0x94)  = -0x91000;
                *(s32 *) (frame + 0xac)  = -0x91000;
                pointSound               = 0xd6;
                break;
            case 24:
                if (Random_GetUpTo(0xd2) == 0) {
                    s32 *p;
                    *(s32 *) (frame + 0xbc) = 0xa000;
                    *(s32 *) (frame + 0xc0) = 0;
                    *(s32 *) (frame + 0xc4) = -0xe000;
                    p                       = (s32 *) (frame + 0xc8);
                    p[0]                    = -0xc000;
                    p[1]                    = 0;
                    p[2]                    = -0xa000;
                    Sound_PlayAt(0xd, frame + 0xbc + Random_GetUpTo(weatherType) * 12);
                }
                break;
            case 4:
                if (Random_GetUpTo(0xd2) == 0) {
                    *(s32 *) (frame + 0xd4) = 0;
                    *(s32 *) (frame + 0xd8) = 0;
                    *(s32 *) (frame + 0xdc) = 0;
                    t                       = Random_GetRange(-15, 30) << 12;
                    *(s32 *) (frame + 0x0)  = t;
                    *(s32 *) (frame + 0x40) = t;
                    *(s32 *) (frame + 0xd4) = t;
                    t                       = Random_GetRange(-30, 15) << 12;
                    *(s32 *) (frame + 0x4)  = t;
                    *(s32 *) (frame + 0x44) = t;
                    *(s32 *) (frame + 0xdc) = t;
                    Sound_PlayAt(0xe, frame + 0xd4);
                }
                break;
            case 0:
                if (Random_GetUpTo(0xd2) == 0) {
                    *(s32 *) (frame + 0xe0) = 0;
                    *(s32 *) (frame + 0xe4) = 0;
                    *(s32 *) (frame + 0xe8) = 0;
                    t                       = Random_GetRange(-30, 30) << 12;
                    *(s32 *) (frame + 0x8)  = t;
                    *(s32 *) (frame + 0x48) = t;
                    *(s32 *) (frame + 0xe0) = t;
                    t                       = Random_GetRange(-5, 5) << 12;
                    *(s32 *) (frame + 0xc)  = t;
                    *(s32 *) (frame + 0x4c) = t;
                    *(s32 *) (frame + 0xe4) = t;
                    t                       = Random_GetRange(-30, 30) << 12;
                    *(s32 *) (frame + 0x10) = t;
                    *(s32 *) (frame + 0x50) = t;
                    *(s32 *) (frame + 0xe8) = t;
                    Sound_PlayAt(0xb, frame + 0xe0);
                }
                break;
        }
        if (roomId == 5 || roomId == 9 || roomId == 19) {
            hour = *(u32 *) (frame + 0xb0);
            if (hour < 6 || hour >= 21) {
                loopSound = 0x1a;
            } else {
                loopSound = 8;
            }
            hour = *(volatile u32 *) (frame + 0xb0);
            if (hour >= 5 && hour < 7) {
                weatherType = 5;
            }
        }
        if (State_IsRaining(gState) != 0 && roomId != 0 && roomId != 21 && roomId != 11 && roomId != 10 && roomId != 7 &&
            roomId != 3 && roomId != 26 && roomId != 16 && roomId != 32) {
            if (roomId == 20) {
                *(s32 *) (frame + 0x14) = -0x18000;
                *(s32 *) (frame + 0x54) = -0x18000;
                if (gCamera.f8 < -0x18000) {
                    loopSound   = 0xec;
                    weatherType = 2;
                } else {
                    loopSound = 0xed;
                }
                strength = data_0213e0ac;
            } else if (roomId == 9 || roomId == 5 || roomId == 19) {
                weatherType = 2;
                loopSound   = 0xec;
            } else {
                loopSound = 0xed;
            }
            if (Random_GetUpTo(0x708) == 0) {
                Sound_Play(0x10a);
            }
        }
        state = gState;
        if (((GameState *) state)->unk_44C8 <= 0 && roomId != 2 && roomId != 5 && roomId != 6 && roomId != 9 && roomId != 14 &&
            roomId != 19 && roomId != 20 && roomId != 24 && roomId != 25 && roomId != 28 && roomId != 30) {
            weatherType = 10;
            if (loopSound == 0xef) {
                loopSound = 0x2a0;
            }
        }
        if (Fire_GetCount(state + 0x4628, roomId) != 0) {
            weatherType = 8;
            loopSound   = 0x15;
        }
        state       = gState;
        weatherCode = ((GameState *) state)->weatherOverride;
        if (weatherCode != 0) {
            if (weatherCode != 2) {
                weatherType             = weatherCode;
                t                       = ((GameState *) state)->unk_465C;
                *(s32 *) (frame + 0x58) = t;
                strength.v              = t;
            }
        } else {
            weatherCode = ((GameState *) state)->weather;
            if (weatherCode != 0 && weatherCode != 2) {
                weatherType = weatherCode;
            }
        }
        if (roomId == 9) {
            s32 *pos                = &gWorld->q->x;
            x                       = pos[0];
            *(s32 *) (frame + 0x9c) = x;
            z                       = pos[2];
            *(s32 *) (frame + 0xa0) = z;
            if ((*(s32 *) (frame + 0x18) = 0x104000, *(s32 *) (frame + 0x5c) = 0x104000, x > *(s32 *) (frame + 0x5c)) ||
                (*(s32 *) (frame + 0x1c) = (s32) 0xffe7a000, *(s32 *) (frame + 0x60) = (s32) 0xffe7a000,
                 x < (s32) 0xffe7a000) ||
                (*(s32 *) (frame + 0x20) = 0x23a000, *(s32 *) (frame + 0x64) = 0x23a000, z > 0x23a000) ||
                (*(s32 *) (frame + 0x24) = (s32) 0xfd8f1000, *(s32 *) (frame + 0x68) = (s32) 0xfd8f1000,
                 z < (s32) 0xfd8f1000)) {
                if (weatherType != 2) {
                    *(s32 *) (frame + 0x2c)         = 0x4000;
                    *(s32 *) (frame + 0x98)         = 0x4000;
                    t                               = (s32) (((s64) data_0213e090 * *(s32 *) (frame + 0x98) + 0x800) >> 12);
                    *(s32 *) (frame + 0x28)         = t;
                    *(s32 *) (frame + 0x6c)         = t;
                    ((GameState *) state)->unk_2178 = t;
                    loopSound                       = 0x25a;
                    weatherType                     = 4;
                    goto done;
                }
            }
            x = *(s32 *) (frame + 0x9c);
            if ((*(s32 *) (frame + 0x30) = 0xe1000, *(s32 *) (frame + 0x70) = 0xe1000, x > *(s32 *) (frame + 0x70)) ||
                (*(s32 *) (frame + 0x34) = -0xff000, *(s32 *) (frame + 0x74) = -0xff000, x < -0xff000) ||
                (z = *(s32 *) (frame + 0xa0), *(s32 *) (frame + 0x38) = 0x1f9000, *(s32 *) (frame + 0x78) = 0x1f9000,
                 z > 0x1f9000) ||
                (*(s32 *) (frame + 0x3c) = (s32) 0xfd8f1000, *(s32 *) (frame + 0x7c) = (s32) 0xfd8f1000,
                 z < (s32) 0xfd8f1000)) {
                loopSound   = 0x25a;
                weatherType = 3;
            }
        }
    done:
        if (resetStrength != 0) {
            strength = data_0213e0ac;
        }
        Weather_Set(gState + 0x4650, weatherType, strength);
        if (loopSound != self->f4e) {
            Sound_Stop(self->f44);
            self->f44 = -1;
            self->f4e = 0x2a0;
            if (loopSound != 0x2a0) {
                self->f4e = loopSound;
                self->f44 = Sound_Play(self->f4e);
                Sound_SetVolume(self->f44, volume);
            }
        }
        if (pointSound != self->f50) {
            Sound_Stop(self->f48);
            self->f48 = -1;
            self->f50 = 0x2a0;
            if (pointSound != 0x2a0) {
                self->f50 = pointSound;
                self->f48 = Sound_PlayAt(self->f50, frame + 0xa4);
            }
        }
    }
    Weather_Update(gState + 0x4650);
}
}
