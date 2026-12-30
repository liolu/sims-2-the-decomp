/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u16 v;
} U16One;
typedef struct {
    u16 a, b;
} U16Pair;
typedef struct {
    u8 a, b, c, d;
} U8Quad;

extern u16 data_ov016_0214ab44;
extern u16 data_ov016_0214ab48;
extern u16 data_ov016_0214ab4c;
extern u16 data_ov016_0214ab54;
extern u16 data_ov016_0214ab58;
extern u16 gTitleImages[6];
extern s32 gRenderer;
extern s32 gScreen;
extern s32 data_027e0004;
extern u8 gActorLists[];

extern void Render3D_SetVramMode(s32, s32, s32);
extern void Bg_ResetAllLayers(void);
extern void ActorList_DestroyAll(u8 *);
extern void Screen_SetVideoModeAndReset(s32);
extern void Bg_SetControl(s32, U16One);
extern s32 Text_GetLanguage(void);
extern void Bg_LoadFile(s32, s32, s32, s32, s32, s32, U16Pair, U8Quad, s32);
extern void Music_Play(s32);
extern void Text_SetFont(s32, s32, s32);
extern void Screen_SetDisplayBits(s32);
extern void Text_SetLayer(U16One);
extern void Bg_ClearLayerWithTile(s32, s32);
extern s32 Text_GetString(s32);
extern void Text_DrawLine(s32, s32, s32, s32, s32);

/* Opens the title screen: language-specific background (gTitleImages), music 0, backgrounds 0x1EBE and 0x1EBF on
 * the other screen and the touch prompt (text 5). */
void CTitleSceenMenu_Start(u8 *self) {
    U16One a14, a16, a18, a1a, a1c;
    U16Pair p1e;
    U8Quad q22;
    U16Pair p26;
    U8Quad q2a;
    U16Pair p2e;
    U8Quad q32;
    U16Pair p36;
    U8Quad q3a;
    u16 titleFiles[6];
    u8 *pp;
    u16 *ph;
    u8 i;

    data_027e0004 |= 0x400000;
    a14.v         = data_ov016_0214ab48;
    a16.v         = data_ov016_0214ab4c;
    a18.v         = data_ov016_0214ab54;
    a1a.v         = data_ov016_0214ab44;
    a1c.v         = data_ov016_0214ab58;
    titleFiles[0] = gTitleImages[0];
    titleFiles[1] = gTitleImages[1];
    titleFiles[2] = gTitleImages[2];
    titleFiles[3] = gTitleImages[3];
    titleFiles[4] = gTitleImages[4];
    titleFiles[5] = gTitleImages[5];
    Render3D_SetVramMode(gRenderer, 4, 0);
    Bg_ResetAllLayers();
    ActorList_DestroyAll(gActorLists + gScreen * 0x34);
    Screen_SetVideoModeAndReset(0);
    Bg_SetControl(0, a16);
    pp    = (u8 *) &q22;
    pp[0] = 0;
    pp[1] = 0;
    pp[2] = 0;
    pp[3] = 0;
    ph    = (u16 *) &p1e;
    ph[0] = 0;
    ph[1] = 0;
    Bg_LoadFile(0, titleFiles[Text_GetLanguage()], 1, 0, 0, 0x100, p1e, q22, 1);
    Bg_SetControl(1, a14);
    pp    = (u8 *) &q2a;
    pp[0] = 0;
    pp[1] = 0;
    pp[2] = 0;
    pp[3] = 0;
    ph    = (u16 *) &p26;
    ph[0] = 0;
    ph[1] = 0;
    Bg_LoadFile(1, 0x1ec7, 0x28, 0, 0, 0x100, p26, q2a, 0);
    Music_Play(0);
    Text_SetFont(3, 0, 0);
    if (gScreen == 0) {
        gScreen = 1;
    } else {
        gScreen = 0;
    }
    Bg_ResetAllLayers();
    ActorList_DestroyAll(gActorLists + gScreen * 0x34);
    Screen_SetDisplayBits(0x1000);
    Screen_SetVideoModeAndReset(0);
    Bg_SetControl(2, a18);
    pp    = (u8 *) &q32;
    pp[0] = 0;
    pp[1] = 0;
    pp[2] = 0;
    pp[3] = 0;
    ph    = (u16 *) &p2e;
    ph[0] = 0;
    ph[1] = 0;
    Bg_LoadFile(2, 0x1ebe, 1, 0, 0, 0x100, p2e, q32, 0);
    Bg_SetControl(1, a1a);
    pp    = (u8 *) &q3a;
    pp[0] = 0;
    pp[1] = 0;
    pp[2] = 0;
    pp[3] = 0;
    ph    = (u16 *) &p36;
    ph[0] = 0;
    ph[1] = 0;
    Bg_LoadFile(1, 0x1ebf, 1, 0, 0, 0x100, p36, q3a, 0);
    Bg_SetControl(0, a1c);
    Text_SetLayer(a1c);
    Bg_ClearLayerWithTile(0, 0);
    i = 0;
    do {
        u8 *t = self + i * 4;
        i++;
        *(s32 *) (t + 0x28) = 0;
        *(s32 *) (t + 0x38) = 0;
    } while (i < 4);
    if (gScreen == 0) {
        gScreen = 1;
    } else {
        gScreen = 0;
    }
    *(s8 *) (self + 0x26) = -1;
    self[0x24]            = 0;
    self[0x25]            = 0;
    if (gScreen == 0) {
        gScreen = 1;
    } else {
        gScreen = 0;
    }
    Text_SetFont(3, 0, 0);
    Text_DrawLine(1, 0x80, 0xaf, Text_GetString(5), 1);
    if (gScreen == 0) {
        gScreen = 1;
    } else {
        gScreen = 0;
    }
}
