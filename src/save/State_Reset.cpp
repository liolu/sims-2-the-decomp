/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 &operator=(Fx32 b) {
        v = b.v;
        return *this;
    }
    bool operator<(Fx32 b) const {
        return v < b.v;
    }
    bool operator>(Fx32 b) const {
        return v > b.v;
    }
};

extern "C" s32 gAspirationSanityMax[];

struct Gauge {
    Fx32 cur;
    Fx32 max;
    s32 level;
    void SetCur(Fx32 x) {
        cur = x;
        if (cur < Fx32(0)) {
            cur = Fx32(0);
        }
        if (cur > max) {
            cur = max;
        }
    }
    void SetMax(const Fx32 &m) {
        max = m;
    }
    void SetLevel(s32 lv) {
        level = lv;
        SetMax(Fx32(gAspirationSanityMax[level] << 12));
        Fx32 m0 = max;
        SetCur(m0);
    }
};

typedef struct {
    s32 year;
    s32 month;
    s32 day;
    s32 week;
} Date;

typedef struct {
    s32 w[4];
} W4;

typedef struct {
    s32 w[3];
} W3;

typedef struct {
    s32 hour;
    s32 minute;
    s32 second;
} Time;

typedef struct {
    u32 flags;
    s32 a[2];
    u8 pad0c[0xc];
    u8 o18[0x2164 - 0x18];
    Gauge gauge;
    u8 pad2170[0x21d8 - 0x2170];
    u8 f21d8;
    u8 pad21d9[3];
    u8 o21dc[0x2f60 - 0x21dc];
    s32 f2f60;
    u8 pad2f64[0x2f78 - 0x2f64];
    u8 o2f78[0x41dc - 0x2f78];
    s32 f41dc;
    u8 pad41e0[4];
    u8 o41e4[0x41f8 - 0x41e4];
    u8 o41f8[0x4530 - 0x41f8];
    u8 o4530[0x45e4 - 0x4530];
    u8 o45e4[0x4620 - 0x45e4];
    u8 o4620[0x467c - 0x4620];
    s32 f467c[12];
    u8 o46ac[3][0x10];
    u8 o46dc[3][0x40];
    u8 pad479c[4];
    u8 o47a0[4];
    s32 f47a4;
    s32 f47a8;
    u8 pad47ac[0x47d4 - 0x47ac];
    Date d1;
    Time t1;
    Date d2;
    Time t2;
    s32 f480c;
    s32 f4810;
    s32 f4814[3];
    u8 f4820;
} Game;

typedef struct {
    u8 *f0;
    u8 pad[0x98];
    s32 f9c;
    s32 fa0;
    s32 fa4;
} Glob;

typedef struct {
    u8 pad[0x300];
    u8 f300;
    u8 f301;
} Ent;

extern "C" {
extern Glob gLoadSave;
extern Ent gPaintings[];
extern s32 data_0213e6f4;
extern s32 data_0212888c[];

void Player_Reset(void *);
void Hotel_InitNewGame(void *);
void Sanity_Init(void *);
void Hotel_SetRoomBuilt(void *, s32, s32);
void Hotel_SetRoomUnlocked(void *, s32, s32);
void Npc_ResetTable(void *);
void Time_ReadDateTime(void *);
void Goal_Reset(void *);
void Mem_Set(void *, s32, s32);
void Bills_Init(void *);
void Dust_Reset(void *);
void Fire_Reset(void *);
void Ick_Init(void *);

static inline s32 DateToDays(s32 year, s32 month, s32 day) {
    s32 adj;
    year -= 2000;
    day += year * 365 + (year >> 2);
    day += data_0212888c[(u32) (month - 1)];
    if ((year & 3) != 0 || month > 2) {
        adj = 1;
    } else {
        adj = 0;
    }
    return day + adj;
}

static inline s32 Conv(Date *date, Time *time) {
    s32 days = DateToDays(date->year + 2000, date->month, date->day);
    return (days - 1) * 86400 + 0x80000000 + (time->minute * 60 + time->hour * 3600 + time->second);
}

/* Resets State for a new game: 2000 simoleons, 14 rooms built, 15 rooms open to construction, flags cleared, clock
 * read, no ick and no fire. */
void State_Reset(Game *g) {
    s32 i;
    s32 j;
    s32 k;
    s32 m;
    s32 keptFlag;
    Date *datePtr;
    Time *timePtr;

    g->f2f60 = 2000;
    g->f47a8 = 0;
    keptFlag = (g->flags & 1) != 0;
    g->flags = 0;
    g->flags = (g->flags & ~1) | keptFlag;
    for (i = 0; i < 2; i++) {
        g->a[i] = 0;
    }
    Player_Reset(g->o18);
    Hotel_InitNewGame(g->o41f8);
    Sanity_Init(&g->gauge);
    gLoadSave.fa4 = -1;
    g->f47a4      = 0;
    for (j = 0; j < 6; j++) {
        gPaintings[j].f300 = 0;
    }
    g->f41dc = data_0213e6f4;
    Hotel_SetRoomBuilt(g->o41f8, 5, 1);
    Hotel_SetRoomBuilt(g->o41f8, 6, 1);
    Hotel_SetRoomBuilt(g->o41f8, 14, 1);
    Hotel_SetRoomBuilt(g->o41f8, 24, 1);
    Hotel_SetRoomBuilt(g->o41f8, 30, 1);
    Hotel_SetRoomBuilt(g->o41f8, 13, 1);
    Hotel_SetRoomBuilt(g->o41f8, 3, 1);
    Hotel_SetRoomBuilt(g->o41f8, 2, 1);
    Hotel_SetRoomBuilt(g->o41f8, 11, 1);
    Hotel_SetRoomBuilt(g->o41f8, 10, 1);
    Hotel_SetRoomBuilt(g->o41f8, 27, 1);
    Hotel_SetRoomBuilt(g->o41f8, 29, 1);
    Hotel_SetRoomBuilt(g->o41f8, 25, 1);
    Hotel_SetRoomBuilt(g->o41f8, 19, 1);
    Hotel_SetRoomUnlocked(g->o41f8, 0, 1);
    Hotel_SetRoomUnlocked(g->o41f8, 1, 1);
    Hotel_SetRoomUnlocked(g->o41f8, 2, 1);
    Hotel_SetRoomUnlocked(g->o41f8, 3, 1);
    Hotel_SetRoomUnlocked(g->o41f8, 8, 1);
    Hotel_SetRoomUnlocked(g->o41f8, 10, 1);
    Hotel_SetRoomUnlocked(g->o41f8, 12, 1);
    Hotel_SetRoomUnlocked(g->o41f8, 15, 1);
    Hotel_SetRoomUnlocked(g->o41f8, 16, 1);
    Hotel_SetRoomUnlocked(g->o41f8, 18, 1);
    Hotel_SetRoomUnlocked(g->o41f8, 19, 1);
    Hotel_SetRoomUnlocked(g->o41f8, 21, 1);
    Hotel_SetRoomUnlocked(g->o41f8, 26, 1);
    Hotel_SetRoomUnlocked(g->o41f8, 28, 1);
    Hotel_SetRoomUnlocked(g->o41f8, 31, 1);
    g->f4820 = 0x21;
    Npc_ResetTable(g->o21dc);
    Time_ReadDateTime(&g->d1);
    *(W4 *) &g->d2 = *(W4 *) &g->d1;
    *(W3 *) &g->t2 = *(W3 *) &g->t1;
    datePtr        = &g->d2;
    timePtr        = &g->t2;
    g->f480c       = Conv(datePtr, timePtr);
    Goal_Reset(g->o2f78);
    for (i = 0; i < 3; i++) {
        g->f4814[i] = 0;
    }
    Mem_Set(g->o47a0, 0, 4);
    Bills_Init(g->o41e4);
    g->gauge.SetLevel(0);
    g->f21d8 = 1;
    Dust_Reset(g->o4530);
    Fire_Reset(g->o4620);
    Ick_Init(g->o45e4);
    for (i = 0; i < 12; i++) {
        g->f467c[i] = 0;
    }
    for (k = 0; k < 3; k++) {
        Mem_Set(g->o46ac[k], 0, 0x10);
    }
    for (m = 0; m < 3; m++) {
        Mem_Set(g->o46dc[m], 0, 0x40);
    }
}
}
