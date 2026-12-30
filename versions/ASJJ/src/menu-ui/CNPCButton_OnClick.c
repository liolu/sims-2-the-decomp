/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"
typedef struct V2 {
    s32 x;
    s32 y;
} V2;
void Bg_ClearLayerWithTile(s32, s32);
u8 *ObjectDef_GetNpc(s32);
u8 *Text_GetString(s32);
void Text_DrawLine(s32, s32, s32, u8 *, s32);
extern s32 gSpamNpcs[];

/* Press on a portrait: selects this NPC (menu+0x6C), shows its name and places the cursor on it. */
void CNPCButton_OnClick(CNPCButton *self) {
    volatile V2 t;
    u8 *panel;
    u16 npcIndex;
    V2 *buttonPos;
    V2 *cursorPos;
    s32 v;
    npcIndex = self->id;
    panel    = (u8 *) self->scale.x;
    Bg_ClearLayerWithTile(2, 0);
    Text_DrawLine(1, 0x6b, 0x13, Text_GetString(*(u16 *) (ObjectDef_GetNpc(gSpamNpcs[npcIndex]) + 8)), 1);
    *(s32 *) (panel + 0x6c) = npcIndex;
    buttonPos               = (V2 *) (*(u8 **) (panel + 0x24 + npcIndex * 4) + 0x50);
    cursorPos               = (V2 *) (*(u8 **) (panel + 0x60) + 0x50);
    v                       = buttonPos->x;
    t.x                     = v;
    cursorPos->x            = v;
    v                       = buttonPos->y;
    t.y                     = v;
    cursorPos->y            = v;
}
