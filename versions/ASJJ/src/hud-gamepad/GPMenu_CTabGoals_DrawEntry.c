/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

typedef struct {
    s32 w[9];
} B36;
typedef struct {
    s32 a;
    s32 b;
    B36 c;
    s32 x2c;
    u16 h30;
    u16 h32;
    u8 b34;
    u8 b35;
    u8 b36;
    s32 x38;
    u16 h3c;
    s32 x40;
    u8 b44;
    s32 x48;
} E;

typedef struct {
    s32 id;
    u32 y;
    s32 h;
    u8 flag;
} Ent;

typedef struct {
    u16 pri : 2;
    u16 chr : 4;
    u16 mos : 1;
    u16 col : 1;
    u16 scr : 5;
    u16 ext : 1;
    u16 size : 2;
} BgCnt;

extern GameState *gState;
void Bg_ClearMapRect(s32, s32, s32, s32, s32);
u16 *Bg_GetMapBlockAddress(s32);
s32 Goal_GetTextId(u8 *, s32);
u8 *Text_GetString(s32);
void Timestamp_Assign(void *a, void *b);
void PhoneMessage_Assign(void *a, void *b);
void Text_SetStringParam(u8 *, s32);
u8 *Time_FormatDate(E *, u8 *, u8 *);
u16 *ObjectDef_GetObject(s32);
void Text_ExpandParams(u8 *, u8 *);
s32 Text_DrawNextLine(s32, s32, s32, s32, u8 **, s32, s32 *);

/* Writes entry entryIndex of the list with its bullet: story goal text (0x65B + number) or request with character,
 * place, date and object. */
void GPMenu_CTabGoals_DrawEntry(GPMenu_CTabGoals *self, s32 entryIndex) {
    u8 buf[0x40];
    E request;
    Ent *entry;
    QuestRecord *record;
    u8 *textPtr;
    s32 maxChars;
    u32 line;
    u32 row;
    u32 lineY;

    entry    = (Ent *) ((u8 *) self + 0x18) + entryIndex;
    line     = entry->y;
    row      = line & 0xF;
    maxChars = 0x7FFFFFFF;
    Bg_ClearMapRect(3, 0, row * 2, 0x14, 2);
    Bg_GetMapBlockAddress(((BgCnt *) ((u8 *) self + 0x504))->scr)[row * 64] = *(u16 *) self->bulletMapData + self->bulletTile;
    if (entry->flag != 0) {
        textPtr = Text_GetString(Goal_GetTextId((u8 *) &gState->mission, entry->id));
    } else {
        ((u8 *) record) = (u8 *) ((GameState *) gState) + 0x2bf0 + (entry->id & 0xFF) * 0x4C;
        Timestamp_Assign(&request.a, record);
        Timestamp_Assign(&request.b, (u8 *) record + 4);
        PhoneMessage_Assign(&request.c, (u8 *) record + 8);
        request.x2c = record->unk_2C;
        request.h30 = record->npcId;
        request.h32 = record->roomId;
        request.b34 = record->unk_34;
        request.b35 = record->unk_35;
        request.b36 = record->unk_36;
        request.x38 = record->unk_38;
        request.h3c = record->objectId;
        request.x40 = record->unk_40;
        request.b44 = record->unk_44;
        request.x48 = record->textId;
        Text_SetStringParam(Text_GetString(request.h30 + 0x143), 0);
        Text_SetStringParam(Text_GetString(request.h32 + 0x43), 1);
        Text_SetStringParam(Time_FormatDate(&request, buf, Text_GetString(0xB4)), 2);
        if (request.h3c < 0x14B) {
            Text_SetStringParam(Text_GetString(ObjectDef_GetObject(request.h3c)[4]), 3);
        }
        Text_ExpandParams(Text_GetString(request.x48), (u8 *) self + 0x534);
        textPtr = (u8 *) self + 0x534;
    }
    lineY = line << 4;
    Text_DrawNextLine(self->textTileBase + row * 0x28 + 2, 8, lineY & 0xFF, 0x98, &textPtr, 0, &maxChars);
    while (*textPtr != 0) {
        line++;
        row = line & 0xF;
        lineY += 0x10;
        Bg_ClearMapRect(3, 0, row * 2, 0x14, 2);
        Text_DrawNextLine(self->textTileBase + row * 0x28 + 2, 8, lineY & 0xFF, 0x98, &textPtr, 0, &maxChars);
    }
}
