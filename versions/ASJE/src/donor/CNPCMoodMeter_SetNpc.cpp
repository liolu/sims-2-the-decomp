/* compiler: 1.2/sp2p3  */
#include "classes.h"
/* func_02071a90 from sims-2-the/src/auto/func_02071a90.cpp (same code in another game of this workspace), reused by
 * tools/donor_match.py */
extern u8 data_0211f88c[];
extern u8 gState[];
typedef struct {
    u16 v;
} S16;
typedef struct {
    u16 a, b;
} A16;
typedef struct {
    u8 a, b, c, d;
} B8;
typedef struct {
    S16 s;
    u16 pad;
    s32 w1c, w20, w24, w28, w2c, w30;
    B8 b34;
    s32 w38, w3c, w40, w44, w48, w4c, w50, w54, w58, w5c;
    A16 a60;
    s32 w64, w68, w6c, w70;
    A16 a74;
    B8 b78;
    s32 w7c, w80, w84, w88;
} FR;
typedef enum {
    Z0 = 0
} ZE;
struct VA {
    virtual void f0();
    virtual void f1();
};
extern "C" {
extern void Bg_LoadFileWithControl(S16, u16, u16, s32, s32, s32, s32, A16, B8, s32);
extern void Bg_LoadFile(s32, u16, u16, s32, s32, s32, A16, B8, s32);
extern void Text_SetLayer(S16);
extern void Text_SetFont(s32, s32, s32);
extern void Text_DrawLine(s32, s32, s32, s32, s32);
extern s32 Npc_GetName(s32);

/* Prepares the gauge for NPC character: length 6 (+0x18), initial value, loads the image and writes the name at
 * the top of the screen. */
void CNPCMoodMeter_SetNpc(u8 *self, s32 character) {
    FR frame;
    ZE zz;
    u8 *hb;
    u16 *ha;
    u8 *p;
    s32 scratch;
    s32 value;
    s32 limit;
    s32 factor;

    p                            = self;
    ((CNPCMoodMeter *) p)->npcId = character;
    scratch                      = *(volatile u8 *) ((u8 *) &((CNPCMoodMeter *) p)->segmentCount);
    *(volatile u8 *) ((u8 *) &((CNPCMoodMeter *) p)->segmentCount) = scratch;
    scratch   = (((s32) (*(volatile u8 *) ((u8 *) &((CNPCMoodMeter *) p)->segmentCount)) * 2 + 2) * 8 - 8) << 12;
    frame.w38 = scratch;
    frame.w64 = scratch;
    ((CNPCMoodMeter *) p)->maxValue = scratch;
    limit                           = ((CNPCMoodMeter *) p)->maxValue;
    frame.w7c                       = limit;
    frame.w68                       = limit;
    if (((CNPCMoodMeter *) p)->targetValue > limit) {
        frame.w6c                          = limit;
        ((CNPCMoodMeter *) p)->targetValue = limit;
    }
    ((CNPCMoodMeter *) p)->dirtyFlags |= 1;
    *(volatile u8 *) ((u8 *) &((CNPCMoodMeter *) p)->segmentCount) = 6;
    scratch   = (((s32) (*(volatile u8 *) ((u8 *) &((CNPCMoodMeter *) p)->segmentCount)) * 2 + 2) * 8 - 8) << 12;
    frame.w20 = scratch;
    frame.w3c = scratch;
    ((CNPCMoodMeter *) p)->maxValue = scratch;
    limit                           = ((CNPCMoodMeter *) p)->maxValue;
    frame.w80                       = limit;
    frame.w40                       = limit;
    if (((CNPCMoodMeter *) p)->targetValue > limit) {
        frame.w44                          = limit;
        ((CNPCMoodMeter *) p)->targetValue = limit;
    }
    ((CNPCMoodMeter *) p)->dirtyFlags |= 1;
    limit                              = *(volatile s32 *) ((u8 *) &((CNPCMoodMeter *) p)->maxValue);
    frame.w1c                          = limit;
    frame.w24                          = limit;
    factor                             = *(volatile s32 *) ((u8 *) &((CNPCMoodMeter *) p)->maxValue);
    value                              = (s32) ((((long long) limit * factor) + 0x800) >> 12);
    frame.w70                          = factor;
    frame.w28                          = value;
    frame.w48                          = value;
    ((CNPCMoodMeter *) p)->targetValue = value;
    zz                                 = Z0;
    frame.w2c                          = zz;
    frame.w4c                          = zz;
    value                              = ((CNPCMoodMeter *) p)->targetValue;
    if (value < zz) {
        frame.w30                          = zz;
        frame.w50                          = zz;
        ((CNPCMoodMeter *) p)->targetValue = zz;
    } else {
        limit     = ((CNPCMoodMeter *) p)->maxValue;
        frame.w84 = limit;
        frame.w54 = limit;
        if (value > limit) {
            frame.w58                          = limit;
            ((CNPCMoodMeter *) p)->targetValue = limit;
        }
    }
    value                             = ((CNPCMoodMeter *) p)->targetValue;
    frame.w5c                         = value;
    ((CNPCMoodMeter *) p)->shownValue = value;
    ((CNPCMoodMeter *) p)->dirtyFlags |= 1;
    hb        = &frame.b78.a;
    ha        = &frame.a74.a;
    hb[0]     = 0;
    hb[1]     = 0;
    hb[2]     = 0;
    hb[3]     = 0;
    ha[0]     = 0;
    ha[1]     = 0;
    frame.s.v = *(u16 *) data_0211f88c;
    Bg_LoadFileWithControl(frame.s, (u16) ((CNPCMoodMeter *) p)->imageId, (u16) ((CNPCMoodMeter *) p)->tilePos, 0, 0, 0, 0,
                           frame.a74, frame.b78, 3);
    ((CNPCMoodMeter *) p)->paletteSlot = 0;
    frame.b34.a                        = 0;
    frame.b34.b                        = 0x16;
    frame.b34.c                        = 0x12;
    frame.b34.d                        = 2;
    frame.a60.a                        = 0;
    frame.a60.b                        = (u8) ((CNPCMoodMeter *) p)->tileRow;
    Bg_LoadFile(2, (u16) ((CNPCMoodMeter *) p)->imageId, (u16) ((CNPCMoodMeter *) p)->tilePos,
                (s32) * (s8 *) &((CNPCMoodMeter *) p)->paletteSlot << 4, 0, 0, frame.a60, frame.b34, 0x105);
    Text_SetLayer(frame.s);
    Text_SetFont(0, 4, -1);
    value = *(s32 *) gState + 0x21dc;
    value = Npc_GetName(((CNPCMoodMeter *) p)->npcId * 0x2c + value);
    Text_DrawLine(0xd3, 8, 4, value, 0);
    ((CNPCMoodMeter *) p)->dirtyFlags |= 1;
    ((VA *) p)->f0();
}
}
