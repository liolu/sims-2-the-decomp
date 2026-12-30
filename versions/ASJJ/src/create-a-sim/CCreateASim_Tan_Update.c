/* compiler: 1.2/sp2p3 */
#include "globals.h"
#include "m2c.h"

typedef struct {
    s32 v;
} Fx;
typedef struct {
    u8 x, y;
} P2;
typedef struct {
    P2 p[8];
} P16;
typedef struct Ctl {
    u32 f0;
    u32 flags;
    u8 unk_08[0x48];
    s32 x;
    s32 y;
} Ctl;
typedef struct Arr {
    Ctl *c[12];
} Arr;
typedef struct Info {
    u8 unk_00[0x48];
    void *sim[11];
    u16 f74;
    u16 f76;
} Info;
typedef struct Obj {
    u32 vt;
    Info *info;
    Arr *arr;
    u32 fc;
    u8 f10;
    u8 f11;
    u8 state;
    u8 timer;
    u8 shown;
} Obj;
typedef struct {
    s32 year;
    s32 month;
    s32 day;
    s32 week;
} Date;
typedef struct {
    s32 hour;
    s32 minute;
    s32 second;
} Time;
typedef struct {
    Date d;
    Time t;
} DateTime;
typedef struct {
    u8 unk_00[0x47cc];
    s32 f47c4;
} Game;
typedef struct {
    u8 unk_00[8];
    s32 f8;
} Bg;

void Text_SetFont(s32, s32, s32);
void *Text_GetString(s32);
void Text_DrawWrapped(s32, s32, s32, s32, void *, s32);
s32 CCreateASim_HitTest(void *, s32, P2 *, s32, s32, s32);
void CCreateASim_SetTemporaryTan(void *, u16);
s32 CCreateASim_Tan_CheckButtons(Obj *);
void CActorHero_SetSkinTone(void *, u16, s32);
void Time_DateTimeCtor(DateTime *);
void Time_ReadDateTime(DateTime *);
void Time_DateTimeDtor(DateTime *);
Bg *Game_GetPreviousMenu(void *, s32);
void Game_OpenMenuOnOtherScreen(void *, s32, s32, s32, s32);
void Game_OpenMenuOnCurrentScreen(void *, s32, s32, s32, s32);
extern P16 data_ov003_02150690;
extern Game *gState;
extern void *gGame;

static inline void Init(Fx *p, s32 v) {
    p->v = v;
}

static inline s32 Get(Fx b) {
    return b.v;
}

static inline s32 DateToDays(s32 year, s32 month, s32 day) {
    s32 adj;
    year -= 2000;
    day += year * 365 + (year >> 2);
    day += data_021283b8[(u32) (month - 1)];
    if ((year & 3) != 0 || month > 2) {
        adj = 1;
    } else {
        adj = 0;
    }
    return day + adj;
}

static inline s32 DateToSeconds(DateTime *dt) {
    Time *time = &dt->t;
    s32 days   = DateToDays(dt->d.year + 2000, dt->d.month, dt->d.day);
    return (days - 1) * 86400 + 0x80000000 + (time->minute * 60 + time->hour * 3600 + time->second);
}

/* Tan page (text 0xA48): eight temporary colors 4 to 11. Accept stores the real date at State+0x47CC, cancel
 * restores the original tone. */
void CCreateASim_Tan_Update(Obj *self) {
    Fx posX;
    Fx posY;
    DateTime now;
    P16 zones;
    s32 color;
    s32 button;
    s32 otherSlot;

    if (self->shown == 0) {
        self->shown = 1;
        Text_SetFont(3, 0, -1);
        Text_DrawWrapped(1, 0x93, 0x18, 0x9c, Text_GetString(0xa48), 1);
    }
    if (self->state == 0) {
        zones = data_ov003_02150690;
        color = CCreateASim_HitTest(self->info, 8, zones.p, 0x12, 0x24, 1);
        if (color != -1) {
            CCreateASim_SetTemporaryTan(self->info, color + 4);
            Init(&posX, zones.p[color].x << 12);
            self->arr->c[4]->x = Get(posX);
            Init(&posY, zones.p[color].y << 12);
            self->arr->c[4]->y = Get(posY);
        }
        if (color != -1) {
            return;
        }
        CCreateASim_Tan_CheckButtons(self);
        return;
    }
    self->timer--;
    if (self->timer == 0) {
        if (self->state == 2) {
            CActorHero_SetSkinTone(self->info->sim[self->info->f76], self->f10, 1);
            CCreateASim_SetTemporaryTan(self->info, 0xffff);
        } else {
            Time_DateTimeCtor(&now);
            Time_ReadDateTime(&now);
            gState->f47c4 = DateToSeconds(&now);
            Time_DateTimeDtor(&now);
        }
        Game_OpenMenuOnOtherScreen(gGame, 2, 0x10, Game_GetPreviousMenu(gGame, 0)->f8, 0);
        Game_OpenMenuOnCurrentScreen(gGame, 0xc, 0, 0, 0);
    } else if (self->timer == 0xf) {
        button    = self->state >> 1;
        otherSlot = button + 2;
        self->arr->c[button]->flags |= 1;
        self->arr->c[otherSlot]->flags &= ~1;
    }
}
