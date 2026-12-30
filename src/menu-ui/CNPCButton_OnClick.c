/* compiler: 1.2/sp2p3 */
#include "globals.h"
#include "m2c.h"
typedef struct Func020891ACFx {
    s32 v;
} Func020891ACFx;
typedef struct Func020891ACVec2 {
    Func020891ACFx x;
    Func020891ACFx y;
} Func020891ACVec2;
typedef struct Func020891ACSprite {
    u8 unk_00[0x50];
    Func020891ACVec2 unk_50;
} Func020891ACSprite;
typedef struct Func020891ACPanel {
    u8 unk_00[0x24];
    Func020891ACSprite *unk_24[15];
    Func020891ACSprite *unk_60;
    u8 unk_64[8];
    s32 unk_6C;
} Func020891ACPanel;
typedef struct Func020891ACObj {
    u8 unk_00[0xA];
    u16 unk_0A;
    u8 unk_0C[0x84];
    Func020891ACPanel *unk_90;
} Func020891ACObj;
typedef struct Func020891ACEntry {
    u8 unk_00[8];
    u16 unk_08;
} Func020891ACEntry;
void Bg_ClearLayerWithTile(s32, s32);
u8 *ObjectDef_GetNpc(s32);
u8 *Text_GetString(s32);
void Text_DrawLine(s32, s32, s32, u8 *, s32);
static inline s32 Func020891ACGet(Func020891ACFx a) {
    return a.v;
}

/* Press on a portrait: selects this NPC (menu+0x6C), shows its name and places the cursor on it. */
void CNPCButton_OnClick(u8 *self) {
    Func020891ACObj *button = (Func020891ACObj *) self;
    Func020891ACPanel *panel;
    u16 npcIndex;
    Func020891ACVec2 *buttonPos;
    Func020891ACVec2 *cursorPos;
    npcIndex = button->unk_0A;
    panel    = button->unk_90;
    Bg_ClearLayerWithTile(2, 0);
    Text_DrawLine(1, 0x6b, 0x13, Text_GetString(((Func020891ACEntry *) ObjectDef_GetNpc(gSpamNpcs[npcIndex]))->unk_08), 1);
    panel->unk_6C  = npcIndex;
    buttonPos      = &panel->unk_24[npcIndex]->unk_50;
    cursorPos      = &panel->unk_60->unk_50;
    cursorPos->x.v = Func020891ACGet(buttonPos->x);
    cursorPos->y.v = Func020891ACGet(buttonPos->y);
}
