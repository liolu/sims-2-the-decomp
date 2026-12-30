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
    s32 y;
    s32 h;
    u8 flag;
} Ent;

struct Spr {
    u8 pad0[4];
    u32 flags;
    inline void SetVisible(bool on) {
        if (on) {
            flags |= 1;
        } else {
            flags &= ~1;
        }
    }
};

typedef struct {
    u8 pad0[0x18];
    Ent ents[44];
    s32 lines[136];
    Spr *up;
    Spr *down;
    u8 pad500[0xc];
    s32 count;
    s32 total;
    s32 sel;
    s32 top;
    u8 pad51c[0x10];
    s32 pos;
    s32 target;
    u8 buf[0x100];
} Obj;

extern "C" {
extern u8 *gState;
extern Ent data_021322fc;
s32 Goal_IsUnlocked(u8 *, s32);
s32 Goal_IsCompleted(u8 *, s32);
s32 Goal_GetTextId(u8 *, s32);
u8 *Text_GetString(s32);
s32 Text_CountLines(u8 *, s32);
void Timestamp_Assign(void *a, void *b);
void PhoneMessage_Assign(void *a, void *b);
void Text_SetStringParam(u8 *, s32);
u8 *Time_FormatDate(E *, u8 *, u8 *);
u16 *ObjectDef_GetObject(s32);
void Text_ExpandParams(u8 *, u8 *);
void Bg_SetScrollY(s32, s32);
void GPMenu_CTabGoals_DrawEntry(Obj *, s32);
void GPMenu_CTabGoals_DrawSelection(Obj *);
void GPMenu_CTabGoals_RebuildList(Obj *o);
}

static inline void AddA(Obj *o, s32 id, s32 n) {
    Ent e = data_021322fc;
    Ent *d;
    s32 j;
    e.id    = id;
    e.y     = o->total;
    e.h     = n;
    d       = &o->ents[o->count];
    d->id   = e.id;
    d->y    = e.y;
    d->h    = e.h;
    d->flag = e.flag;
    for (j = o->total; j < o->total + n; j++) {
        o->lines[j] = o->count;
    }
    o->count++;
    o->total += n;
}

static inline void AddB(Obj *o, s32 id, s32 n) {
    Ent e = {0};
    Ent *d;
    s32 j;
    e.id    = id;
    e.y     = o->total;
    e.h     = n;
    d       = &o->ents[o->count];
    d->id   = e.id;
    d->y    = e.y;
    d->h    = e.h;
    d->flag = e.flag;
    for (j = o->total; j < o->total + n; j++) {
        o->lines[j] = o->count;
    }
    o->count++;
    o->total += n;
}

static inline s32 Format(Obj *o, E *loc) {
    u8 buf[0x40];
    Text_SetStringParam(Text_GetString(loc->h30 + 0x143), 0);
    Text_SetStringParam(Text_GetString(loc->h32 + 0x43), 1);
    Text_SetStringParam(Time_FormatDate(loc, buf, Text_GetString(0xB4)), 2);
    if (loc->h3c < 0x14B) {
        Text_SetStringParam(Text_GetString(ObjectDef_GetObject(loc->h3c)[4]), 3);
    }
    Text_ExpandParams(Text_GetString(loc->x48), o->buf);
    return Text_CountLines(o->buf, 0x98);
}

/* Rebuilds the list: open story goals (34 at most) then 10 requests from State+0x2BE8 (0x4C bytes), computes the
 * lines and redraws. */
void GPMenu_CTabGoals_RebuildList(Obj *self) {
    volatile s32 scratch[13];
    E request;
    s32 k;
    u8 *record;
    u8 *state;
    u8 *goalData;
    s32 i;
    s32 scrollGoal;
    s32 lastEntry;
    s32 entryIndex;

    state       = gState;
    goalData    = (u8 *) &((GameState *) state)->mission;
    self->count = 0;
    self->total = 0;
    for (i = 0; i < 0x22; i++) {
        if (Goal_IsUnlocked(goalData, i) != 0 && Goal_IsCompleted(goalData, i) == 0) {
            AddA(self, i, Text_CountLines(Text_GetString(Goal_GetTextId(goalData, i)), 0x98));
        }
    }
    for (k = 0; k < 10; k++) {
        record = state + 0x2BE8 + (k & 0xFF) * 0x4C;
        Timestamp_Assign(&request.a, record);
        Timestamp_Assign(&request.b, record + 4);
        PhoneMessage_Assign(&request.c, record + 8);
        request.x2c = ((QuestRecord *) record)->unk_2C;
        request.h30 = ((QuestRecord *) record)->npcId;
        request.h32 = ((QuestRecord *) record)->roomId;
        request.b34 = ((QuestRecord *) record)->unk_34;
        request.b35 = ((QuestRecord *) record)->unk_35;
        request.b36 = ((QuestRecord *) record)->unk_36;
        request.x38 = ((QuestRecord *) record)->unk_38;
        request.h3c = ((QuestRecord *) record)->objectId;
        request.x40 = ((QuestRecord *) record)->unk_40;
        request.b44 = ((QuestRecord *) record)->unk_44;
        request.x48 = ((QuestRecord *) record)->textId;
        if (request.b35 != 0 && request.b44 != 0 && request.x48 >= 0) {
            AddB(self, k, Format(self, &request));
        }
    }
    if (self->sel >= self->count) {
        self->sel = self->count - 1;
    }
    if (self->sel >= 0) {
        Ent *e = &self->ents[self->sel];
        if (self->top + 7 < e->y + e->h) {
            self->top = e->y + e->h - 6;
        }
        if (e->y < self->top) {
            self->top = e->y;
        }
    }
    lastEntry = -1;
    if (self->top < 0) {
        self->top = 0;
    }
    scrollGoal  = self->target;
    scratch[11] = scrollGoal;
    scratch[2]  = scrollGoal;
    if (self->pos < scrollGoal) {
        scratch[0]  = 0x4000;
        scratch[3]  = 0x4000;
        self->pos   = self->pos + 0x4000;
        scrollGoal  = self->target;
        scratch[10] = scrollGoal;
        scratch[4]  = scrollGoal;
        if (self->pos > scrollGoal) {
            scratch[5] = scrollGoal;
            self->pos  = scrollGoal;
        }
    } else {
        scratch[6] = scrollGoal;
        if (self->pos > scrollGoal) {
            scratch[1]  = 0x4000;
            scratch[7]  = 0x4000;
            self->pos   = self->pos - 0x4000;
            scrollGoal  = self->target;
            scratch[12] = scrollGoal;
            scratch[8]  = scrollGoal;
            if (self->pos < scrollGoal) {
                scratch[9] = scrollGoal;
                self->pos  = scrollGoal;
            }
        }
    }
    Bg_SetScrollY(3, (0 - ((self->pos >> 0xC) + 0x35)) << 0x10);
    Bg_SetScrollY(1, (0 - ((self->pos >> 0xC) + 0x32)) << 0x10);
    for (i = self->top; i < self->top + 7; i++) {
        if (i < 0 || i >= self->total) {
            break;
        }
        entryIndex = self->lines[i];
        if (lastEntry != entryIndex) {
            lastEntry = entryIndex;
            GPMenu_CTabGoals_DrawEntry(self, entryIndex);
        }
    }
    GPMenu_CTabGoals_DrawSelection(self);
    if (self->sel < 0) {
        self->up->flags &= ~1;
        self->down->flags &= ~1;
        return;
    }
    self->up->SetVisible(self->sel > 0);
    self->down->SetVisible(self->sel < self->count - 1);
}
