/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

typedef struct {
    u8 pad0[4];
    u32 f4;
} Spr;

typedef struct {
    u8 pad0[0x26];
    u8 f26;
    u8 f27;
    u8 pad28[0x52 - 0x28];
    u16 f52;
    u16 f54;
    u8 pad56[0x78 - 0x56];
    Spr *f78;
    Spr *f7c;
    u8 pad80[0x88 - 0x80];
    u8 state;
    s8 f89;
    s8 f8a;
    u8 f8b;
    u8 pad8c[0x861 - 0x8c];
    u8 redraw;
} Obj;

typedef struct {
    u16 b0 : 1;
    u16 rest : 15;
} Bits;

extern GameWorld *gWorld;
extern u8 *gState;
extern s32 gGame;

void Bg_ClearLayer(s32);
void Screen_SetBlendAlpha(u16, u16);
void CCellphoneMenu_ReadInput(Obj *);
void Actor_PlayAnim(void *, s32, s32, s32, s32);
void Text_SetFont(s32, s32, s32);
void Time_FormatClock(void *, u8 *, s32);
s32 Text_DrawLine(s32, s32, s32, u8 *, s32);
void Text_SetNumberParam(s32, s32);
u8 *Text_GetString(s32);
void CCellphoneMenu_UpdateHome(Obj *, s32 *, u8 *);
void CCellphoneMenu_UpdateIncomingMessage(Obj *, s32 *, u8 *);
void CCellphoneMenu_UpdateMessageList(Obj *, s32 *, u8 *);
void CCellphoneMenu_UpdateMessageView(Obj *, s32 *, u8 *);
void CCellphoneMenu_UpdateRingtones(Obj *, s32 *, u8 *);
void CCellphoneMenu_UpdatePhonebook(Obj *, s32 *, u8 *);
void CCellphoneMenu_UpdateMaidReply(Obj *, s32 *, u8 *);
void CCellphoneMenu_UpdateContacts(Obj *, s32 *, u8 *);
void CCellphoneMenu_UpdateFriendReply(Obj *, s32 *, u8 *);
void CCellphoneMenu_UpdatePrankReply(Obj *, s32 *, u8 *);
void Game_OpenMenu(s32, s32, s32, s32, s32, s32);

static inline void Header(Obj *o, s32 *y, u8 *buf) {
    u8 *d;
    s32 t;

    if (o->redraw != 0) {
        Text_SetFont(5, 0, -1);
        Time_FormatClock(gState + 0x47f0, buf, 0x1e);
        *y = Text_DrawLine(*y, 0xb2, 0x16, buf, 1);
        d  = gState + 0x47f0;
        t  = *(s32 *) (d + 4);
        Text_SetNumberParam(*(s32 *) (d + 8), 0);
        Text_SetNumberParam(t, 1);
        *y = Text_DrawLine(*y, 0x70, 0x16, Text_GetString(0x83c), 1);
    }
    if ((u8) * (s32 *) (gState + 0x4804) != o->f8b) {
        o->f8b    = *(s32 *) (gState + 0x4804);
        o->redraw = 1;
    }
}

static inline void SetFlag(Spr *s, u8 on) {
    if (on != 0) {
        s->f4 |= 1;
    } else {
        s->f4 &= ~1;
    }
}

/* Reads the controls and shows page +0x88: 0 home, 1 call, 2 messages, 3 reading, 4 ringtones, 5 phonebook, 6
 * maid, 7 contacts, 8 prank, 9 friend, 10 closing. */
void CCellphoneMenu_Update(Obj *self) {
    u8 redraw;
    u8 prevPage;
    s32 y;
    u8 buf[512];
    CActor *hero;
    u8 *callData;

    redraw   = self->redraw;
    y        = 1;
    prevPage = self->state;
    if (self->redraw != 0) {
        Bg_ClearLayer(1);
    }
    if (self->f52 <= 6) {
        self->f54++;
        self->f54 = 0;
        self->f52++;
        Screen_SetBlendAlpha(16 - self->f52, self->f52);
    }
    CCellphoneMenu_ReadInput(self);
    hero = gWorld->player;
    if (((Bits *) &hero->unk_1F8)->b0 == 1) {
        Actor_PlayAnim(hero, 0xc6, 1, 1, 0);
    }
    switch (self->state) {
        case 0:
            Header(self, &y, buf);
            CCellphoneMenu_UpdateHome(self, &y, buf);
            break;
        case 1:
            Header(self, &y, buf);
            CCellphoneMenu_UpdateIncomingMessage(self, &y, buf);
            break;
        case 2:
            CCellphoneMenu_UpdateMessageList(self, &y, buf);
            break;
        case 3:
            CCellphoneMenu_UpdateMessageView(self, &y, buf);
            break;
        case 4:
            Header(self, &y, buf);
            CCellphoneMenu_UpdateRingtones(self, &y, buf);
            break;
        case 5:
            Header(self, &y, buf);
            CCellphoneMenu_UpdatePhonebook(self, &y, buf);
            break;
        case 6:
            Header(self, &y, buf);
            CCellphoneMenu_UpdateMaidReply(self, &y, buf);
            break;
        case 7:
            Header(self, &y, buf);
            CCellphoneMenu_UpdateContacts(self, &y, buf);
            break;
        case 9:
            Header(self, &y, buf);
            CCellphoneMenu_UpdateFriendReply(self, &y, buf);
            break;
        case 8:
            Header(self, &y, buf);
            CCellphoneMenu_UpdatePrankReply(self, &y, buf);
            break;
        case 10:
            callData = (u8 *) &((GameState *) gState)->unk_3030;
            if (callData[4] != 0) {
                *(u16 *) (callData + 0x18c) = 0;
                callData[0x18e]             = 0;
            }
            Game_OpenMenu(gGame, 0xc, 1, 0, 0, 0);
            break;
    }
    if (self->state != prevPage) {
        self->redraw = 1;
        self->f89    = 0;
        self->f8a    = 0;
    }
    if (self->redraw != 0 && redraw != 0) {
        self->redraw = 0;
    }
    SetFlag(self->f78, self->f26);
    SetFlag(self->f7c, self->f27);
}
