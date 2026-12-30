/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

typedef struct {
    u16 pri : 2;
    u16 chr : 4;
    u16 mos : 1;
    u16 col : 1;
    u16 scr : 5;
    u16 ext : 1;
    u16 size : 2;
} BgCnt;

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
    s32 y;
    s32 h;
    u8 flag;
} Ent;

typedef struct {
    u8 pad0[4];
    u32 flags;
} Spr;

typedef struct {
    u8 pad[0x24];
    u8 f24;
} Sub;

extern u8 *gState;
extern u8 data_0211f698[];
void Bg_ClearLayerWithTile(s32, s32);
BgCnt Bg_GetControl(s32);
u16 *Bg_GetMapBlockAddress(s32);
s32 ObjectDef_GetEntry(s32);
void CActorSprite_SetResource(Spr *, s32);
void Timestamp_Assign(void *a, void *b);
void PhoneMessage_Assign(void *a, void *b);
s32 ObjectDef_GetNpc(s32);

/* Highlights the selected goal and shows its icon: that of the story goal, or the portrait of the character who
 * gave the request. */
void GPMenu_CTabGoals_DrawSelection(GPMenu_CTabGoals *self) {
    BgCnt bgControl;
    E request;
    Ent *entry;
    u16 *map;
    u16 *row;
    u16 *rowRight;
    s32 line;
    s32 columns;
    QuestRecord *record;

    Bg_ClearLayerWithTile(1, 0);
    ((Spr *) self->iconSprite)->flags &= ~1;
    if (self->selectedIndex < 0) {
        return;
    }
    entry     = (Ent *) ((u8 *) self + 0x18) + self->selectedIndex;
    bgControl = Bg_GetControl(1);
    map       = Bg_GetMapBlockAddress(bgControl.scr);
    for (line = entry->y; line < entry->y + entry->h; line++) {
        row      = map + (line & 0xF) * 64;
        rowRight = row + 32;
        columns  = 20;
        while (columns--) {
            *row++      = 0x3001;
            *rowRight++ = 0x3001;
        }
    }
    if (entry->flag != 0) {
        u8 *g         = gState;
        Sub *goalData = (Sub *) (g + 0x2f80);
        CActorSprite_SetResource((Spr *) self->iconSprite,
                                 ObjectDef_GetEntry(*(s32 *) (data_0211f698 + g[0x2f80] * 0x114 + goalData->f24 * 8)));
    } else {
        ((u8 *) record) = gState + 0x2bf0 + (entry->id & 0xFF) * 0x4C;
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
        CActorSprite_SetResource((Spr *) self->iconSprite, ObjectDef_GetNpc(request.h30));
    }
    ((Spr *) self->iconSprite)->flags |= 1;
}
