/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"
#include "nds_regs.h"

typedef struct {
    u16 v;
} U16One;
typedef struct {
    u16 a, b;
} U16Pair;
typedef struct {
    u8 a, b, c, d;
} U8Quad;
typedef struct {
    u16 a, b, c;
    U16Pair p0;
    U8Quad q0;
    U16Pair p1;
    U8Quad q1;
    U16Pair p2;
    U8Quad q2;
} Fr;

typedef struct {
    u8 pad[0xc];
    s32 fc;
    s32 f10;
    u8 pad2[0x28 - 0x14];
    u8 mode;
} Obj;

extern u16 data_02131a40;
extern u16 data_02131a3c;
extern u16 data_02131a44;
extern s32 gScreen;
extern u8 *gGame;

extern void Bg_ClearLayerWithTile(s32, s32);
extern void Bg_ClearLayer(s32);
extern void Screen_SetDisplayBits(s32);
extern void Screen_SetVideoModeAndReset(s32);
extern void Bg_HideLayer(s32);
extern void Bg_SetControl(s32, U16One);
extern void Bg_LoadFile(s32, s32, s32, s32, s32, s32, U16Pair, U8Quad, s32);
extern void Text_LoadInkPalettes(s32, s32, s32, s32, s32);
extern s32 Text_DrawWrapped(s32, s32, s32, s32, s32, s32);
extern void Text_DrawLine(s32, s32, s32, s32, s32);
extern void Text_SetFont(s32, s32, s32);
extern void Text_SetLayer(U16One);
extern s32 Text_GetString(s32);
extern void CPopupManager_LoadGraphics(u8 *);
extern void Game_ShowPopup(u8 *, s32, s32, s32, s32, s32);
extern void CBGDisplayMenu_ShowPainting(Obj *);

/* Shows a still screen according to mode +0x28: 0 touch to continue, 1 and 2 licence images, 3 legal texts, 4
 * error or info message, 5 painting, 6 black screen. */
void CBGDisplayMenu_Start(Obj *self) {
    Fr frame;
    u8 *pb;
    u16 *ph;
    s32 textCursor;
    s32 buttons;
    CPopupManager *popup;

    frame.a = data_02131a40;
    frame.b = data_02131a3c;
    frame.c = data_02131a44;
    Screen_SetVideoModeAndReset(0);
    Screen_SetDisplayBits(0x1000);
    Bg_SetControl(0, *(U16One *) &frame.c);
    Text_SetLayer(*(U16One *) &frame.c);
    Bg_ClearLayerWithTile(0, 0);
    Text_LoadInkPalettes(0x20, 0x2e, 0x2e, 0x2e, 0);
    Text_SetFont(3, 0, 0);
    switch (self->mode) {
        case 0:
            Bg_SetControl(1, *(U16One *) &frame.b);
            pb    = (u8 *) &frame.q0;
            pb[0] = 0;
            pb[1] = 0;
            pb[2] = 0;
            pb[3] = 0;
            ph    = (u16 *) &frame.p0;
            ph[0] = 0;
            ph[1] = 0;
            Bg_LoadFile(1, 0x1044, 0, 0, 0, 0x100, frame.p0, frame.q0, 0);
            *(u16 *) (HW_BG_PLTT + (gScreen << 10)) = 0;
            Text_DrawWrapped(1, 0x80, 0xac, 0xe0, Text_GetString(0xa1c), 1);
            return;
        case 6:
            *(u16 *) (HW_BG_PLTT + (gScreen << 10)) = 0;
            Bg_ClearLayer(1);
            return;
        case 3:
            *(u16 *) (HW_BG_PLTT + (gScreen << 10)) = 0;
            textCursor                              = Text_DrawWrapped(1, 0x80, 0x38, 0xe0, Text_GetString(0), 1);
            Text_DrawWrapped(textCursor, 0x80, 0x88, 0xf0, Text_GetString(2), 1);
            return;
        case 1:
            Bg_SetControl(1, *(U16One *) &frame.b);
            pb    = (u8 *) &frame.q1;
            pb[0] = 0;
            pb[1] = 0;
            pb[2] = 0;
            pb[3] = 0;
            ph    = (u16 *) &frame.p1;
            ph[0] = 0;
            ph[1] = 0;
            Bg_LoadFile(1, 0x1390, 0, 0, 0, 0x100, frame.p1, frame.q1, 0);
            Text_DrawLine(1, 0x80, 0xa0, Text_GetString(4), 1);
            return;
        case 2:
            Bg_SetControl(1, *(U16One *) &frame.a);
            pb    = (u8 *) &frame.q2;
            pb[0] = 0;
            pb[1] = 0;
            pb[2] = 0;
            pb[3] = 0;
            ph    = (u16 *) &frame.p2;
            ph[0] = 0;
            ph[1] = 0;
            Bg_LoadFile(1, 0x1a86, 0, 0, 0, 0x100, frame.p2, frame.q2, 0);
            Text_DrawLine(1, 0x80, 0xa0, Text_GetString(3), 1);
            return;
        case 4:
            if (self->f10 != 0) {
                buttons = 0;
            } else {
                buttons = 3;
            }
            Bg_HideLayer(0);
            ((u8 *) popup)    = gGame;
            popup->unk_D90    = 0;
            popup->unk_D94    = 0;
            popup->unk_D98    = 0x1f;
            popup->unk_DA0    = 0xf;
            popup->unk_D9C    = 0;
            popup->unk_DA4    = 1;
            popup->unk_DA5    = 0;
            popup->popupState = 0;
            CPopupManager_LoadGraphics(((u8 *) popup));
            Game_ShowPopup(gGame, self->fc, -1, buttons, 0, 1);
            return;
        case 5:
            CBGDisplayMenu_ShowPainting(self);
            break;
    }
}
