/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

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
    S16 h14, h16, h18;
    volatile s32 z1c;
    s32 A[26];
    volatile s32 z88;
    s32 B[26];
    A16 af4;
    B8 bf8;
    A16 afc;
    B8 b100;
    A16 a104;
    B8 b108;
} Fr;

void Screen_SetVideoModeAndReset(s32);
void Bg_ResetAllLayers(void);
void Screen_SetDisplayBits(s32);
void Bg_SetControl(s32, S16);
void Bg_LoadFile(s32, s32, s32, s32, s32, s32, A16, B8, s32);
void CControllerManager_SendMessage(u8 *, s32, u8 *, s32);
u8 *Mem_New(s32, s32, s32);
u8 *CActorSprite_CtorAlloc(u8 *, s32);
void CActorSprite_SetResource(u8 *, u8 *);
void CActorSprite_SetPriority(u8 *, s32);
void CActorSprite_SetPaletteSlot(u8 *, s32);
void Screen_SetBlendPlanes(s32, s32);
void Screen_SetBlendAlpha(s32, s32);
extern S16 data_ov018_0214b840;
extern S16 data_ov018_0214b844;
extern S16 data_ov018_0214b848;
extern s32 gScreen;
extern GameWorld *gWorld;
extern u8 data_ov018_0214b874;
extern u8 data_ov018_0214b88c;
extern u8 data_ov018_0214b87c;
extern u8 data_ov018_0214b884;
extern u8 data_ov018_0214b86c;
extern u8 data_ov018_0214b84c;
extern u8 data_ov018_0214b854;
extern u8 data_ov018_0214b85c;
extern u8 data_ov018_0214b864;

/* Opens the water gun menu: backgrounds 0xAC5 to 0xAC7, water and pressure gauges, 5 buttons with two icons each,
 * and message 0x1C to the player to share +0x24. */
void CWatergunMGMenu_Start(CWatergunMGMenu *self) {
    Fr frame;
    u8 *bytePtr;
    u16 *halfPtr;
    u8 *sprite;
    u8 *ptr;
    s32 i;
    s32 k;
    s32 l;

    frame.h14 = data_ov018_0214b844;
    frame.h16 = data_ov018_0214b840;
    frame.h18 = data_ov018_0214b848;
    Screen_SetVideoModeAndReset(0);
    Bg_ResetAllLayers();
    Screen_SetDisplayBits(0x1000);
    Bg_SetControl(1, frame.h14);
    bytePtr    = (u8 *) &frame.bf8;
    bytePtr[0] = 0;
    bytePtr[1] = 0;
    bytePtr[2] = 0;
    bytePtr[3] = 0;
    halfPtr    = (u16 *) &frame.af4;
    halfPtr[0] = 0;
    halfPtr[1] = 0;
    Bg_LoadFile(1, 0xac5, 1, 0, 0, 0x100, frame.af4, frame.bf8, 0);
    Bg_SetControl(2, frame.h16);
    bytePtr    = (u8 *) &frame.b100;
    bytePtr[0] = 0;
    bytePtr[1] = 0;
    bytePtr[2] = 0;
    bytePtr[3] = 0;
    halfPtr    = (u16 *) &frame.afc;
    halfPtr[0] = 0;
    halfPtr[1] = 0;
    Bg_LoadFile(2, 0xac6, 1, 0, 0, 0x100, frame.afc, frame.b100, 0);
    Bg_SetControl(3, frame.h18);
    bytePtr    = (u8 *) &frame.b108;
    bytePtr[0] = 0;
    bytePtr[1] = 0;
    bytePtr[2] = 0;
    bytePtr[3] = 0;
    halfPtr    = (u16 *) &frame.a104;
    halfPtr[0] = 0;
    halfPtr[1] = 0;
    Bg_LoadFile(3, 0xac7, 1, 0, 0, 0x100, frame.a104, frame.b108, 0);
    frame.z1c         = 0;
    frame.z88         = 0;
    self->pumpPos     = 0;
    self->isShooting  = 0;
    self->isPumping   = 0;
    self->unk_36      = 0;
    self->targetId    = -1;
    self->targetType  = 0;
    self->targetActor = 0;
    if (gScreen == 0) {
        gScreen = 1;
    } else {
        gScreen = 0;
    }
    ptr = *(u8 **) (((u8 *) gWorld) + 0xf8);
    if (ptr != 0) {
        CControllerManager_SendMessage(ptr + 0x128, 0x1c, (u8 *) &self->pumpPos, 2);
    }
    if (gScreen == 0) {
        gScreen = 1;
    } else {
        gScreen = 0;
    }
    sprite = Mem_New(0x74, 0, 4);
    if (sprite != 0) {
        sprite = CActorSprite_CtorAlloc(sprite, 0);
    }
    self->pressureGauge = sprite;
    CActorSprite_SetResource(self->pressureGauge, (u8 *) &data_ov018_0214b874);
    k                                     = 0x5e000;
    frame.A[0]                            = k;
    frame.B[0]                            = k;
    l                                     = 0x6000;
    *(s32 *) (self->pressureGauge + 0x50) = k;
    frame.A[1]                            = l;
    frame.B[1]                            = l;
    *(s32 *) (self->pressureGauge + 0x54) = l;
    CActorSprite_SetPriority(self->pressureGauge, 3);
    ptr                = self->pressureGauge;
    *(u32 *) (ptr + 4) = *(u32 *) (ptr + 4) | 0x10;
    sprite             = Mem_New(0x74, 0, 4);
    if (sprite != 0) {
        sprite = CActorSprite_CtorAlloc(sprite, 0);
    }
    self->waterGauge = sprite;
    CActorSprite_SetResource(self->waterGauge, (u8 *) &data_ov018_0214b88c);
    k                                  = 0x21000;
    frame.A[2]                         = k;
    frame.B[2]                         = k;
    l                                  = 0x6000;
    *(s32 *) (self->waterGauge + 0x50) = k;
    frame.A[3]                         = l;
    frame.B[3]                         = l;
    *(s32 *) (self->waterGauge + 0x54) = l;
    CActorSprite_SetPriority(self->waterGauge, 3);
    ptr                = self->waterGauge;
    *(u32 *) (ptr + 4) = *(u32 *) (ptr + 4) | 0x10;
    l                  = 0x42000;
    k                  = 0xc3000;
    frame.A[5]         = l;
    frame.B[5]         = l;
    frame.A[4]         = k;
    frame.B[4]         = k;
    sprite             = Mem_New(0x74, 0, 4);
    if (sprite != 0) {
        sprite = CActorSprite_CtorAlloc(sprite, 0);
    }
    self->lockIcon = sprite;
    CActorSprite_SetPaletteSlot(self->lockIcon, 4);
    CActorSprite_SetResource(self->lockIcon, (u8 *) &data_ov018_0214b87c);
    k                                = frame.B[4];
    *(s32 *) (self->lockIcon + 0x50) = k;
    k                                = frame.B[5];
    *(s32 *) (self->lockIcon + 0x54) = k;
    CActorSprite_SetPriority(self->lockIcon, 2);
    ptr                = self->lockIcon;
    *(u32 *) (ptr + 4) = *(u32 *) (ptr + 4) & ~1;
    l                  = 0xa000;
    k                  = 0xda000;
    frame.A[7]         = l;
    frame.B[7]         = l;
    frame.A[6]         = k;
    frame.B[6]         = k;
    sprite             = Mem_New(0x74, 0, 4);
    if (sprite != 0) {
        sprite = CActorSprite_CtorAlloc(sprite, 0);
    }
    self->exitButton = sprite;
    CActorSprite_SetPaletteSlot(self->exitButton, 1);
    CActorSprite_SetResource(self->exitButton, (u8 *) &data_ov018_0214b884);
    k                                  = frame.B[6];
    *(s32 *) (self->exitButton + 0x50) = k;
    k                                  = frame.B[7];
    *(s32 *) (self->exitButton + 0x54) = k;
    CActorSprite_SetPriority(self->exitButton, 1);
    l          = 0xa000;
    k          = 0xda000;
    frame.A[9] = l;
    frame.B[9] = l;
    frame.A[8] = k;
    frame.B[8] = k;
    sprite     = Mem_New(0x74, 0, 4);
    if (sprite != 0) {
        sprite = CActorSprite_CtorAlloc(sprite, 0);
    }
    self->exitPressed = sprite;
    CActorSprite_SetPaletteSlot(self->exitPressed, 3);
    CActorSprite_SetResource(self->exitPressed, (u8 *) &data_ov018_0214b86c);
    k                                   = frame.B[8];
    *(s32 *) (self->exitPressed + 0x50) = k;
    k                                   = frame.B[9];
    *(s32 *) (self->exitPressed + 0x54) = k;
    CActorSprite_SetPriority(self->exitPressed, 1);
    l           = 0x9e000;
    k           = 0xda000;
    frame.A[11] = l;
    frame.B[11] = l;
    frame.A[10] = k;
    frame.B[10] = k;
    sprite      = Mem_New(0x74, 0, 4);
    if (sprite != 0) {
        sprite = CActorSprite_CtorAlloc(sprite, 0);
    }
    self->shootButton = sprite;
    CActorSprite_SetPaletteSlot(self->shootButton, 1);
    CActorSprite_SetResource(self->shootButton, (u8 *) &data_ov018_0214b84c);
    k                                   = frame.B[10];
    *(s32 *) (self->shootButton + 0x50) = k;
    k                                   = frame.B[11];
    *(s32 *) (self->shootButton + 0x54) = k;
    CActorSprite_SetPriority(self->shootButton, 1);
    l           = 0x9e000;
    k           = 0xda000;
    frame.A[13] = l;
    frame.B[13] = l;
    frame.A[12] = k;
    frame.B[12] = k;
    sprite      = Mem_New(0x74, 0, 4);
    if (sprite != 0) {
        sprite = CActorSprite_CtorAlloc(sprite, 0);
    }
    self->shootPressed = sprite;
    CActorSprite_SetPaletteSlot(self->shootPressed, 3);
    CActorSprite_SetResource(self->shootPressed, (u8 *) &data_ov018_0214b86c);
    k                                    = frame.B[12];
    *(s32 *) (self->shootPressed + 0x50) = k;
    k                                    = frame.B[13];
    *(s32 *) (self->shootPressed + 0x54) = k;
    CActorSprite_SetPriority(self->shootPressed, 1);
    l           = 0x9e000;
    k           = 0xc000;
    frame.A[15] = l;
    frame.B[15] = l;
    frame.A[14] = k;
    frame.B[14] = k;
    sprite      = Mem_New(0x74, 0, 4);
    if (sprite != 0) {
        sprite = CActorSprite_CtorAlloc(sprite, 0);
    }
    self->refillButton = sprite;
    CActorSprite_SetPaletteSlot(self->refillButton, 1);
    CActorSprite_SetResource(self->refillButton, (u8 *) &data_ov018_0214b854);
    k                                    = frame.B[14];
    *(s32 *) (self->refillButton + 0x50) = k;
    k                                    = frame.B[15];
    *(s32 *) (self->refillButton + 0x54) = k;
    CActorSprite_SetPriority(self->refillButton, 1);
    l           = 0x9e000;
    k           = 0xc000;
    frame.A[17] = l;
    frame.B[17] = l;
    frame.A[16] = k;
    frame.B[16] = k;
    sprite      = Mem_New(0x74, 0, 4);
    if (sprite != 0) {
        sprite = CActorSprite_CtorAlloc(sprite, 0);
    }
    self->refillPressed = sprite;
    CActorSprite_SetPaletteSlot(self->refillPressed, 3);
    CActorSprite_SetResource(self->refillPressed, (u8 *) &data_ov018_0214b86c);
    k                                     = frame.B[16];
    *(s32 *) (self->refillPressed + 0x50) = k;
    k                                     = frame.B[17];
    *(s32 *) (self->refillPressed + 0x54) = k;
    CActorSprite_SetPriority(self->refillPressed, 1);
    l           = 0x2d000;
    k           = 0x88000;
    frame.A[19] = l;
    frame.B[19] = l;
    frame.A[18] = k;
    frame.B[18] = k;
    sprite      = Mem_New(0x74, 0, 4);
    if (sprite != 0) {
        sprite = CActorSprite_CtorAlloc(sprite, 0);
    }
    self->targetButton = sprite;
    CActorSprite_SetPaletteSlot(self->targetButton, 1);
    CActorSprite_SetResource(self->targetButton, (u8 *) &data_ov018_0214b85c);
    k                                    = frame.B[18];
    *(s32 *) (self->targetButton + 0x50) = k;
    k                                    = frame.B[19];
    *(s32 *) (self->targetButton + 0x54) = k;
    CActorSprite_SetPriority(self->targetButton, 1);
    l           = 0x2d000;
    k           = 0x88000;
    frame.A[21] = l;
    frame.B[21] = l;
    frame.A[20] = k;
    frame.B[20] = k;
    sprite      = Mem_New(0x74, 0, 4);
    if (sprite != 0) {
        sprite = CActorSprite_CtorAlloc(sprite, 0);
    }
    self->targetPressed = sprite;
    CActorSprite_SetPaletteSlot(self->targetPressed, 3);
    CActorSprite_SetResource(self->targetPressed, (u8 *) &data_ov018_0214b86c);
    k                                     = frame.B[20];
    *(s32 *) (self->targetPressed + 0x50) = k;
    k                                     = frame.B[21];
    *(s32 *) (self->targetPressed + 0x54) = k;
    CActorSprite_SetPriority(self->targetPressed, 1);
    l           = 0x9e000;
    k           = 0x46000;
    frame.A[23] = l;
    frame.B[23] = l;
    frame.A[22] = k;
    frame.B[22] = k;
    sprite      = Mem_New(0x74, 0, 4);
    if (sprite != 0) {
        sprite = CActorSprite_CtorAlloc(sprite, 0);
    }
    self->helpButton = sprite;
    CActorSprite_SetPaletteSlot(self->helpButton, 1);
    CActorSprite_SetResource(self->helpButton, (u8 *) &data_ov018_0214b864);
    k                                  = frame.B[22];
    *(s32 *) (self->helpButton + 0x50) = k;
    k                                  = frame.B[23];
    *(s32 *) (self->helpButton + 0x54) = k;
    CActorSprite_SetPriority(self->helpButton, 1);
    l           = 0x9e000;
    k           = 0x46000;
    frame.A[25] = l;
    frame.B[25] = l;
    frame.A[24] = k;
    frame.B[24] = k;
    sprite      = Mem_New(0x74, 0, 4);
    if (sprite != 0) {
        sprite = CActorSprite_CtorAlloc(sprite, 0);
    }
    self->helpPressed = sprite;
    CActorSprite_SetPaletteSlot(self->helpPressed, 3);
    CActorSprite_SetResource(self->helpPressed, (u8 *) &data_ov018_0214b86c);
    k                                   = frame.B[24];
    *(s32 *) (self->helpPressed + 0x50) = k;
    k                                   = frame.B[25];
    *(s32 *) (self->helpPressed + 0x54) = k;
    CActorSprite_SetPriority(self->helpPressed, 1);
    self->targetIcon = 0;
    i                = 0;
    do {
        *(s8 *) ((u8 *) self + i + 0x89) = -1;
        i                                = (u8) (i + 1);
    } while ((u32) i < 5);
    Screen_SetBlendPlanes(4, 0x10);
    Screen_SetBlendAlpha(8, 8);
    self->isLockedOn      = 0;
    self->helpMode        = 0;
    self->bubbleOpen      = 0;
    self->openedThisFrame = 0;
    self->unk_7A          = 0;
    self->shootSoundId    = 0;
    self->shootSource     = 0;
    self->pumpDirection   = 0;
    self->pumpSoundId     = 0;
    self->emptySoundId    = 0;
}
