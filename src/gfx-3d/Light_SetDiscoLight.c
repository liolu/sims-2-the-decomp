/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u32 data_0213d728;
extern s32 data_0213d748[3];
extern u8 gMusicPool[];
extern u8 data_0213d70c;
extern u32 data_0213d714;
extern s32 data_0213d730[3];
extern u32 data_0213d710;
extern s32 gAngle5Deg;
extern s32 data_0213d72c;
extern u32 data_0213d724;
extern s32 data_0213d720;
extern u32 data_0213d718;
extern s32 data_0213d71c;
extern void *gRenderer;
s32 FX_Div(s32, s32);
s32 Random_GetRange(s32, s32);
void Vec3_RotateX(s32 *, s32 *);
void Vec3_RotateY(s32 *, s32 *);
void Vec2_Rotate(s32 *, s32 *);
void Vec3_Normalize(s32 *);
void Render3D_SetOption(void *, s32, s32);

/* Gives material light lightIndex a color and direction animated to the tempo of the music. */
void Light_SetDiscoLight(u8 *lights, s32 lightIndex) {
    s32 frame[0x148 / 4];
    u32 g;
    u8 *music;
    s32 t;
    s32 v;
    s32 lim;
    s32 a;
    s32 b;
    s32 c;
    s32 lo;
    s32 hi;
    s32 x;
    s32 m;
    s32 r;
    s32 *p;
    u8 *q;
    u16 rgbColor;

    g = data_0213d728;
    if ((g & 1) == 0) {
        data_0213d748[0] = 0;
        data_0213d748[1] = 0;
        data_0213d748[2] = 0;
        data_0213d728    = g | 1;
    }
    music = *(u8 **) (gMusicPool + 8);
    if (music == 0) {
        t                        = 0x1000;
        frame[0xc / 4]           = t;
        frame[0x68 / 4]          = t;
        *(s32 *) (lights + 0x34) = t;
    } else {
        t                        = ((*(u16 *) (music + 0x22) & 7) + 1) << 12;
        frame[0x8 / 4]           = t;
        frame[0xc0 / 4]          = t;
        t                        = FX_Div(0x1f000, t);
        frame[0x4 / 4]           = t;
        frame[0x64 / 4]          = t;
        *(s32 *) (lights + 0x34) = t;
    }
    switch (data_0213d70c) {
        default:
        case 0:
            t                = *(s32 *) (lights + 0x34);
            frame[0x10 / 4]  = t;
            frame[0x6c / 4]  = t;
            v                = data_0213d748[0] + t;
            data_0213d748[0] = v;
            frame[0x14 / 4]  = 0x1f000;
            lim              = frame[0x14 / 4];
            frame[0x70 / 4]  = lim;
            if (v >= lim) {
                frame[0x18 / 4]  = lim;
                frame[0x74 / 4]  = lim;
                data_0213d748[0] = lim;
                data_0213d70c++;
            }
            break;
        case 1:
            t                = *(s32 *) (lights + 0x34);
            frame[0x1c / 4]  = t;
            frame[0x78 / 4]  = t;
            v                = data_0213d748[0] - t;
            data_0213d748[0] = v;
            frame[0x20 / 4]  = 0;
            lim              = frame[0x20 / 4];
            frame[0x7c / 4]  = lim;
            if (v <= lim) {
                frame[0x24 / 4]  = lim;
                frame[0x80 / 4]  = lim;
                data_0213d748[0] = lim;
                data_0213d70c++;
            }
            break;
        case 2:
            t                = *(s32 *) (lights + 0x34);
            frame[0x28 / 4]  = t;
            frame[0x84 / 4]  = t;
            v                = data_0213d748[1] + t;
            data_0213d748[1] = v;
            frame[0x2c / 4]  = 0x1f000;
            lim              = frame[0x2c / 4];
            frame[0x88 / 4]  = lim;
            if (v >= lim) {
                frame[0x30 / 4]  = lim;
                frame[0x8c / 4]  = lim;
                data_0213d748[1] = lim;
                data_0213d70c++;
            }
            break;
        case 3:
            t                = *(s32 *) (lights + 0x34);
            frame[0x34 / 4]  = t;
            frame[0x90 / 4]  = t;
            v                = data_0213d748[1] - t;
            data_0213d748[1] = v;
            frame[0x38 / 4]  = 0;
            lim              = frame[0x38 / 4];
            frame[0x94 / 4]  = lim;
            if (v <= lim) {
                frame[0x3c / 4]  = lim;
                frame[0x98 / 4]  = lim;
                data_0213d748[1] = lim;
                data_0213d70c++;
            }
            break;
        case 4:
            t                = *(s32 *) (lights + 0x34);
            frame[0x40 / 4]  = t;
            frame[0x9c / 4]  = t;
            v                = data_0213d748[2] + t;
            data_0213d748[2] = v;
            frame[0x44 / 4]  = 0x1f000;
            lim              = frame[0x44 / 4];
            frame[0xa0 / 4]  = lim;
            if (v >= lim) {
                frame[0x48 / 4]  = lim;
                frame[0xa4 / 4]  = lim;
                data_0213d748[2] = lim;
                data_0213d70c++;
            }
            break;
        case 5:
            t                = *(s32 *) (lights + 0x34);
            frame[0x4c / 4]  = t;
            frame[0xa8 / 4]  = t;
            v                = data_0213d748[2] - t;
            data_0213d748[2] = v;
            frame[0x50 / 4]  = 0;
            lim              = frame[0x50 / 4];
            frame[0xac / 4]  = lim;
            if (v <= lim) {
                frame[0x54 / 4]  = lim;
                frame[0xb0 / 4]  = lim;
                data_0213d748[2] = lim;
                data_0213d70c    = 0;
            }
            break;
    }
    if ((data_0213d714 & 1) == 0) {
        a                = Random_GetRange(-100, 100);
        b                = Random_GetRange(-100, 100);
        c                = Random_GetRange(-100, 100);
        data_0213d730[0] = c << 12;
        data_0213d730[1] = b << 12;
        data_0213d730[2] = a << 12;
        data_0213d714 |= 1;
    }
    if ((data_0213d710 & 1) == 0) {
        data_0213d72c = gAngle5Deg;
        data_0213d710 |= 1;
    }
    if ((data_0213d724 & 1) == 0) {
        data_0213d720 = gAngle5Deg;
        data_0213d724 |= 1;
    }
    if ((data_0213d718 & 1) == 0) {
        data_0213d71c = gAngle5Deg;
        data_0213d718 |= 1;
    }
    Vec3_RotateX(data_0213d730, &data_0213d72c);
    Vec3_RotateY(data_0213d730, &data_0213d720);
    Vec2_Rotate(data_0213d730, &data_0213d71c);
    Vec3_Normalize(data_0213d730);

    lo               = -0x1000;
    frame[0xcc / 4]  = lo;
    frame[0xd0 / 4]  = 0xfff;
    x                = data_0213d730[0];
    frame[0xf4 / 4]  = x;
    frame[0xf8 / 4]  = lo;
    frame[0x130 / 4] = lo;
    if (x < lo) {
        frame[0xc8 / 4] = lo;
        p               = &frame[0xc8 / 4];
    } else {
        frame[0xc8 / 4] = x;
        p               = &frame[0xc8 / 4];
    }
    hi               = frame[0xd0 / 4];
    frame[0x100 / 4] = hi;
    m                = *p;
    frame[0xfc / 4]  = m;
    frame[0x134 / 4] = hi;
    if (m < hi) {
        frame[0xc4 / 4] = m;
        p               = &frame[0xc4 / 4];
    } else {
        frame[0xc4 / 4] = hi;
        p               = &frame[0xc4 / 4];
    }
    r                = *p;
    frame[0x58 / 4]  = r;
    frame[0xb4 / 4]  = r;
    data_0213d730[0] = r;

    frame[0xdc / 4]  = -0x1000;
    lo               = frame[0xdc / 4];
    x                = data_0213d730[1];
    frame[0xe0 / 4]  = 0xfff;
    frame[0x108 / 4] = lo;
    frame[0x104 / 4] = x;
    frame[0x138 / 4] = lo;
    if (x < lo) {
        frame[0xd8 / 4] = lo;
        p               = &frame[0xd8 / 4];
    } else {
        frame[0xd8 / 4] = x;
        p               = &frame[0xd8 / 4];
    }
    hi               = frame[0xe0 / 4];
    frame[0x110 / 4] = hi;
    m                = *p;
    frame[0x10c / 4] = m;
    frame[0x13c / 4] = hi;
    if (m < hi) {
        frame[0xd4 / 4] = m;
        p               = &frame[0xd4 / 4];
    } else {
        frame[0xd4 / 4] = hi;
        p               = &frame[0xd4 / 4];
    }
    r                = *p;
    frame[0x5c / 4]  = r;
    frame[0xb8 / 4]  = r;
    data_0213d730[1] = r;

    frame[0xec / 4]  = -0x1000;
    lo               = frame[0xec / 4];
    x                = data_0213d730[2];
    frame[0xf0 / 4]  = 0xfff;
    frame[0x118 / 4] = lo;
    frame[0x114 / 4] = x;
    frame[0x140 / 4] = lo;
    if (x < lo) {
        frame[0xe8 / 4] = lo;
        p               = &frame[0xe8 / 4];
    } else {
        frame[0xe8 / 4] = x;
        p               = &frame[0xe8 / 4];
    }
    hi               = frame[0xf0 / 4];
    frame[0x120 / 4] = hi;
    m                = *p;
    frame[0x11c / 4] = m;
    frame[0x144 / 4] = hi;
    if (m < hi) {
        frame[0xe4 / 4] = m;
        p               = &frame[0xe4 / 4];
    } else {
        frame[0xe4 / 4] = hi;
        p               = &frame[0xe4 / 4];
    }
    r                = *p;
    frame[0x60 / 4]  = r;
    frame[0xbc / 4]  = r;
    data_0213d730[2] = r;

    *(u16 *) frame = (data_0213d748[0] >> 12) | ((data_0213d748[1] >> 12) << 5) | ((data_0213d748[2] >> 12) << 10);
    Render3D_SetOption(gRenderer, lightIndex + 5, 1);
    rgbColor             = *(volatile u16 *) frame;
    q                    = (u8 *) gRenderer + lightIndex * 16;
    *(u16 *) (q + 0x1cc) = rgbColor;
    v                    = data_0213d730[0];
    frame[0x124 / 4]     = v;
    *(s32 *) (q + 0x1c0) = v;
    v                    = data_0213d730[1];
    frame[0x128 / 4]     = v;
    *(s32 *) (q + 0x1c4) = v;
    v                    = data_0213d730[2];
    frame[0x12c / 4]     = v;
    *(s32 *) (q + 0x1c8) = v;
}
