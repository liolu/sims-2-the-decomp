/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"
typedef struct {
    u16 v;
} S16;
typedef struct {
    u16 x, y;
} HH;
typedef struct {
    u8 a, b, c, d;
} B4;
typedef struct {
    volatile s32 p18;
    volatile s32 p1c;
    volatile s32 v[0x18];
    HH h80;
    B4 b84;
    HH h88;
    B4 b8c;
    u8 buf90[0x34];
    volatile s32 c4;
    volatile s32 c8;
    s32 cc;
    s32 d0;
    u8 d4;
    u8 padd5[3];
    s32 d8;
    s32 dc;
} Fr;
extern "C" {
extern S16 data_ov017_0214c4c4;
extern S16 data_ov017_0214c370;
extern GameWorld *gWorld;
extern u8 data_ov017_0214c4d0[];
extern u8 data_ov017_0214c4d4[];
extern S16 data_ov017_0214c360;
extern u8 data_ov017_0214c4c0[];
extern u8 data_ov017_0214c4ec[];
extern u8 data_ov017_0214c4cc[];
extern u8 data_ov017_0214c4dc[];
extern u8 data_ov017_0214c4c8[];
extern u8 data_ov017_0214c4e4[];

void Screen_SetVideoModeAndReset(...);
void Screen_SetDisplayBits(...);
void Bg_SetControl(s32, S16);
void Bg_LoadFile(s32, s32, s32, s32, s32, s32, HH, B4, s32);
void Oam_ResetPaletteSlots(...);
void Text_LoadInkPalettes(...);
void Text_SetFont(...);
void CControllerManager_SendMessage(...);
u8 *Sound_Play(...);
void Screen_SetBlendPlanes(...);
void Screen_SetBlendAlpha(...);
u8 *Mem_NewArray(...);
void MIC_StartAutoSampling(...);
void PM_SetAmp(...);
void PM_SetAmpGain(...);
u8 *Mem_New(...);
u8 *CActorSprite_CtorAlloc(...);
void CActorSprite_AssignPalette(...);
void CActorSprite_SetResource(...);
void CActorSprite_SetPriority(...);
void CActorSprite_PlayAnimScript(...);
void Text_FormatNumber(...);
void Text_SetFirstString(...);
u8 *Text_GetString(...);
u8 *CActorSprite_CreateText(...);

/* Opens the vacuum minigame: backgrounds 0x2106 and 0x211D, sound 0x114, continuous mic recording, icons and
 * earnings texts, 10 empty object slots. */
void CVacuumMGMenu_Start(u8 *self) {
    u16 s14;
    Fr frame;
    u8 *bytePtr;
    u8 *sprite;
    u8 *heroPtr;
    u8 *micPtr;
    u32 i;
    s32 zero;
    s32 alignTmp;

    s14 = data_ov017_0214c4c4.v;
    Screen_SetVideoModeAndReset(0);
    Screen_SetDisplayBits(0x1000);
    Bg_SetControl(2, data_ov017_0214c370);
    bytePtr              = (u8 *) &frame.b84;
    zero                 = 0;
    bytePtr[0]           = zero;
    bytePtr[1]           = zero;
    bytePtr[2]           = zero;
    bytePtr[3]           = zero;
    bytePtr              = (u8 *) &frame.h80;
    ((u16 *) bytePtr)[0] = zero;
    ((u16 *) bytePtr)[1] = zero;
    Bg_LoadFile(2, 0x2106, 1, 0x20, 0x20, 0, frame.h80, frame.b84, 1);
    Bg_SetControl(3, *(S16 *) &s14);
    bytePtr              = (u8 *) &frame.b8c;
    zero                 = 0;
    bytePtr[0]           = zero;
    bytePtr[1]           = zero;
    bytePtr[2]           = zero;
    bytePtr[3]           = zero;
    bytePtr              = (u8 *) &frame.h88;
    ((u16 *) bytePtr)[0] = zero;
    ((u16 *) bytePtr)[1] = zero;
    Bg_LoadFile(3, 0x211d, 1, 0x10, 0x10, 0xf0, frame.h88, frame.b8c, zero);
    Oam_ResetPaletteSlots();
    Text_LoadInkPalettes(0x20, 0x21, 6, 0x2e, 0);
    Text_SetFont(3, 0, 0);
    ((CVacuumMGMenu *) self)->isDragging = 0;
    heroPtr                              = (u8 *) gWorld->player;
    if (heroPtr != 0) {
        CControllerManager_SendMessage(heroPtr + 0x128, 0x1d, (u8 *) &((CVacuumMGMenu *) self)->isDragging, 2);
    }
    *(u8 **) (self + 0x18c) = Sound_Play(0x114);
    i                       = 0;
    zero                    = 0;
    do {
        (self + i * 0x1c)[0x40] = zero;
        i                       = (u8) (i + 1);
    } while (i < 10);
    ((CVacuumMGMenu *) self)->heldIndex = 10;
    ((CVacuumMGMenu *) self)->veilAlpha = 4;
    Screen_SetBlendPlanes(1, 0x1e);
    Screen_SetBlendAlpha(((CVacuumMGMenu *) self)->veilAlpha, (u16) (0x10 - ((CVacuumMGMenu *) self)->veilAlpha));
    ((CVacuumMGMenu *) self)->hasDustVeil   = 0;
    ((CVacuumMGMenu *) self)->blowDetected  = 0;
    ((CVacuumMGMenu *) self)->blowAnimFrame = 0;
    ((CVacuumMGMenu *) self)->blowBgBuffer  = 1;
    frame.c4                                = 2;
    micPtr                                  = Mem_NewArray(0x1f5f, 3, 4);
    frame.c8                                = (s32) micPtr;
    ((CVacuumMGMenu *) self)->micBuffer     = micPtr;
    zero                                    = 0;
    alignTmp                                = frame.c8 + 0x1f;
    frame.d0                                = 0x105d;
    frame.c8                                = alignTmp & ~0x1f;
    frame.cc                                = 0x1f40;
    frame.d4                                = 1;
    frame.d8                                = zero;
    frame.dc                                = zero;
    MIC_StartAutoSampling(&frame.c4);
    PM_SetAmp(1);
    PM_SetAmpGain(1);
    zero                                       = 0;
    ((CVacuumMGMenu *) self)->isCollecting     = zero;
    ((CVacuumMGMenu *) self)->bgBufferIndex    = 1;
    ((CVacuumMGMenu *) self)->dropAnimFrame    = zero;
    ((CVacuumMGMenu *) self)->itemPrice        = zero;
    ((CVacuumMGMenu *) self)->rewardType       = zero;
    ((CVacuumMGMenu *) self)->earnings         = zero;
    ((CVacuumMGMenu *) self)->previousEarnings = 1;
    ((CVacuumMGMenu *) self)->resetTimer       = zero;
    *(s32 *) (self + 0x16c)                    = zero;
    sprite                                     = Mem_New(0x74, zero, 4);
    if (sprite != 0) {
        sprite = CActorSprite_CtorAlloc(sprite, 0);
    }
    ((CVacuumMGMenu *) self)->chuteSprite = sprite;
    CActorSprite_AssignPalette(((CVacuumMGMenu *) self)->chuteSprite, data_ov017_0214c4d0);
    CActorSprite_SetResource(((CVacuumMGMenu *) self)->chuteSprite, data_ov017_0214c4d4);
    frame.v[0]                                              = 0x7f000;
    frame.v[12]                                             = 0x7f000;
    *(s32 *) (((CVacuumMGMenu *) self)->chuteSprite + 0x50) = 0x7f000;
    frame.v[1]                                              = 0xa3000;
    frame.v[13]                                             = 0xa3000;
    *(s32 *) (((CVacuumMGMenu *) self)->chuteSprite + 0x54) = 0xa3000;
    CActorSprite_SetPriority(((CVacuumMGMenu *) self)->chuteSprite, 2);
    sprite                = ((CVacuumMGMenu *) self)->chuteSprite;
    *(u32 *) (sprite + 4) = *(u32 *) (sprite + 4) | 0x10;
    CActorSprite_PlayAnimScript(((CVacuumMGMenu *) self)->chuteSprite, data_ov017_0214c360.v, 0);
    sprite = Mem_New(0x74, 0, 4);
    if (sprite != 0) {
        sprite = CActorSprite_CtorAlloc(sprite, 0);
    }
    ((CVacuumMGMenu *) self)->dustIconSprite = sprite;
    CActorSprite_AssignPalette(((CVacuumMGMenu *) self)->dustIconSprite, data_ov017_0214c4c0);
    CActorSprite_SetResource(((CVacuumMGMenu *) self)->dustIconSprite, data_ov017_0214c4ec);
    frame.v[2]                                                 = 0xf000;
    frame.v[14]                                                = 0xf000;
    *(s32 *) (((CVacuumMGMenu *) self)->dustIconSprite + 0x50) = 0xf000;
    frame.v[3]                                                 = 0xaf000;
    frame.v[15]                                                = 0xaf000;
    *(s32 *) (((CVacuumMGMenu *) self)->dustIconSprite + 0x54) = 0xaf000;
    CActorSprite_SetPriority(((CVacuumMGMenu *) self)->dustIconSprite, 0);
    sprite                = ((CVacuumMGMenu *) self)->dustIconSprite;
    *(u32 *) (sprite + 4) = *(u32 *) (sprite + 4) & ~1;
    sprite                = ((CVacuumMGMenu *) self)->dustIconSprite;
    *(u32 *) (sprite + 4) = *(u32 *) (sprite + 4) | 0x10;
    sprite                = Mem_New(0x74, 0, 4);
    if (sprite != 0) {
        sprite = CActorSprite_CtorAlloc(sprite, 0);
    }
    ((CVacuumMGMenu *) self)->unk_174 = sprite;
    CActorSprite_AssignPalette(((CVacuumMGMenu *) self)->unk_174, data_ov017_0214c4cc);
    CActorSprite_SetResource(((CVacuumMGMenu *) self)->unk_174, data_ov017_0214c4dc);
    frame.v[4]                                          = 0xe0000;
    frame.v[16]                                         = 0xe0000;
    *(s32 *) (((CVacuumMGMenu *) self)->unk_174 + 0x50) = 0xe0000;
    frame.v[5]                                          = 0x4000;
    frame.v[17]                                         = 0x4000;
    *(s32 *) (((CVacuumMGMenu *) self)->unk_174 + 0x54) = 0x4000;
    CActorSprite_SetPriority(((CVacuumMGMenu *) self)->unk_174, 2);
    sprite = Mem_New(0x74, 0, 4);
    if (sprite != 0) {
        sprite = CActorSprite_CtorAlloc(sprite, 0);
    }
    ((CVacuumMGMenu *) self)->unk_178 = sprite;
    CActorSprite_AssignPalette(((CVacuumMGMenu *) self)->unk_178, data_ov017_0214c4c8);
    CActorSprite_SetResource(((CVacuumMGMenu *) self)->unk_178, data_ov017_0214c4e4);
    frame.v[6]                                          = 0xe0000;
    frame.v[18]                                         = 0xe0000;
    *(s32 *) (((CVacuumMGMenu *) self)->unk_178 + 0x50) = 0xe0000;
    frame.v[7]                                          = 0x4000;
    frame.v[19]                                         = 0x4000;
    *(s32 *) (((CVacuumMGMenu *) self)->unk_178 + 0x54) = 0x4000;
    CActorSprite_SetPriority(((CVacuumMGMenu *) self)->unk_178, 3);
    Text_FormatNumber(0, frame.buf90);
    Text_SetFirstString(frame.buf90);
    frame.p18                                = (s32) Text_GetString(0x1c);
    ((CVacuumMGMenu *) self)->earningsSprite = CActorSprite_CreateText(&frame.p18);
    CActorSprite_SetPriority(((CVacuumMGMenu *) self)->earningsSprite, 1);
    frame.v[8]                                                 = 0x8000;
    frame.v[20]                                                = 0x8000;
    *(s32 *) (((CVacuumMGMenu *) self)->earningsSprite + 0x50) = 0x8000;
    frame.v[9]                                                 = 0x4000;
    frame.v[21]                                                = 0x4000;
    *(s32 *) (((CVacuumMGMenu *) self)->earningsSprite + 0x54) = 0x4000;
    Text_FormatNumber(0, frame.buf90);
    frame.p1c                            = (s32) frame.buf90;
    ((CVacuumMGMenu *) self)->nameSprite = CActorSprite_CreateText(&frame.p1c);
    CActorSprite_SetPriority(((CVacuumMGMenu *) self)->nameSprite, 0);
    frame.v[10]                                            = 0x68000;
    frame.v[22]                                            = 0x68000;
    *(s32 *) (((CVacuumMGMenu *) self)->nameSprite + 0x50) = 0x68000;
    frame.v[11]                                            = 0xb0000;
    frame.v[23]                                            = 0xb0000;
    *(s32 *) (((CVacuumMGMenu *) self)->nameSprite + 0x54) = 0xb0000;
    sprite                                                 = ((CVacuumMGMenu *) self)->nameSprite;
    *(u32 *) (sprite + 4)                                  = *(u32 *) (sprite + 4) & ~1;
    ((CVacuumMGMenu *) self)->loopPending                  = 1;
    ((CVacuumMGMenu *) self)->nameTimer                    = 0;
}
}
