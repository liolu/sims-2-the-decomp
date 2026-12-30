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
};

struct Date {
    s32 year;
    s32 month;
    s32 day;
    s32 week;
    Date &operator=(const Date &o) {
        year  = o.year;
        month = o.month;
        day   = o.day;
        week  = o.week;
        return *this;
    }
};

struct Time {
    s32 hour;
    s32 minute;
    s32 second;
    Time &operator=(const Time &o) {
        hour   = o.hour;
        minute = o.minute;
        second = o.second;
        return *this;
    }
};

extern "C" s32 data_02128750[];

static inline s32 DateToDays(s32 year, s32 month, s32 day) {
    s32 adj;
    year -= 2000;
    day += year * 365 + (year >> 2);
    day += data_02128750[(u32) (month - 1)];
    if ((year & 3) != 0 || month > 2) {
        adj = 1;
    } else {
        adj = 0;
    }
    return day + adj;
}

struct Stamp {
    s32 t;
    Stamp() :
        t(0x80000000) {}
    void Set(const Date *date, const Time *time) {
        t = (DateToDays(date->year + 2000, date->month, date->day) - 1) * 86400 + 0x80000000;
        t += time->minute * 60 + time->hour * 3600 + time->second;
    }
};

struct Volume {
    Fx32 a;
    Fx32 b;
};

struct Rec {
    s32 id;
    Volume pos;
    u16 fc;
    u8 fe;
    u8 ff;
    Stamp f10;
    Stamp f14;
    s32 f18;
    u8 name[0x10];
    u8 f2c;
    u8 pad2d[3];
};

struct Game {
    u8 o0[3];
    u8 pad3;
    u8 o4[7];
    u8 padb;
    u8 oc[0xc];
    u8 o18[0x50 - 0x18];
    u8 f50;
    u8 pad51[2];
    u8 name[0x11];
    u8 pad64[0x2164 - 0x64];
    u8 o2164[0x21dc - 0x2164];
    u8 o21dc[0x2f60 - 0x21dc];
    s32 f2f60;
    u8 pad2f64[0x2f70 - 0x2f64];
    Volume vol;
    u8 o2f78[0x2fa4 - 0x2f78];
    u8 o2fa4[0x3030 - 0x2fa4];
    u8 o3030[0x31c8 - 0x3030];
    u8 o31c8[0x41e4 - 0x31c8];
    u8 o41e4[0x41f8 - 0x41e4];
    u8 o41f8[0x4530 - 0x41f8];
    u8 o4530[0x45e4 - 0x4530];
    u8 o45e4[0x4620 - 0x45e4];
    u8 o4620[0x4648 - 0x4620];
    u8 o4648[0x467c - 0x4648];
    s32 f467c[12];
    u8 o46ac[3][0x10];
    u8 o46dc[3][0x40];
    u8 pad479c[4];
    u8 o47a0[4];
    u8 pad47a4[8];
    u8 o47ac[0x28];
    Date d1;
    Time t1;
    Date d2;
    Time t2;
    s32 f480c;
    s32 f4810;
    u8 f4814[0xb];
};

struct Glob {
    Rec *cur;
    s32 f4;
    u8 pad[0x94];
    s32 f9c;
    s32 fa0;
    s32 fa4;
};

extern "C" {
extern Glob gLoadSave;
extern Rec gSaveSlots[];
extern u8 *gCardPages;
extern void *gGame;
extern Game *gState;

void Save_ReadBytes(void *, s32);
Date Time_GetDate(Stamp *);
Time Time_GetClock(Stamp *);
void sprintf(void *, void *);
void Clothing_LoadFromSave(void *);
void Player_ReadSave(void *);
void Goal_ReadSave(void *);
void Hotel_ReadSave(void *);
void Npc_ReadConversationSave(void *);
void Npc_ReadSave(void *);
void Sanity_ReadSave(void *);
void Money_ReadSave(void *);
void Phone_LoadFromSave(void *);
void Treasure_ReadCharge(void *);
void Bills_ReadSave(void *);
void Dust_LoadFromSave(void *);
void Fire_LoadFromSave(void *);
void Ick_ReadSave(void *);
void Weather_ReadSave(void *);
void State_SetSfxVolume(Volume *, Fx32, s32);
void State_SetMusicVolume(Volume *, Fx32);
s32 Card_HasPage(void *, s32, s32, s32);
void Card_ReadPagePart(void *, s32, s32, s32, void *, s32, s32, s32);
void Mem_Set(void *, s32, s32);
void Game_OpenMenu(void *, s32, s32, s32, s32, s32);
void Npc_SimulateAbsence(void *, Stamp *, Stamp *);
void Hotel_CatchUpTimers(void *, Stamp, Stamp);

/* Reads the whole game back from the save buffer, applies the volumes, reopens room State+0x50 and catches up on
 * the time elapsed since the last save. */
void State_Load(Game *g) {
    Rec header;
    s32 endMarker;
    s32 i;
    s32 j;

    Save_ReadBytes(&header, 0x30);
    g->d1    = Time_GetDate(&header.f10);
    g->t1    = Time_GetClock(&header.f10);
    g->f2f60 = header.f18;
    sprintf(g->name, header.name);
    g->f50 = header.f2c;
    Save_ReadBytes(g->o0, 3);
    Save_ReadBytes(g->o4, 7);
    Save_ReadBytes(g->f4814, 0xb);
    Save_ReadBytes(g->o47a0, 4);
    Save_ReadBytes(g->f467c, 0x30);
    Save_ReadBytes(g->o47ac, 0x28);
    Clothing_LoadFromSave(g->oc);
    Player_ReadSave(g->o18);
    Goal_ReadSave(g->o2f78);
    Hotel_ReadSave(g->o41f8);
    Npc_ReadConversationSave(g->o2fa4);
    Npc_ReadSave(g->o21dc);
    Sanity_ReadSave(g->o2164);
    Money_ReadSave(&g->f2f60);
    Phone_LoadFromSave(g->o3030);
    Treasure_ReadCharge(g->o31c8);
    Bills_ReadSave(g->o41e4);
    Dust_LoadFromSave(g->o4530);
    Fire_LoadFromSave(g->o4620);
    Ick_ReadSave(g->o45e4);
    Weather_ReadSave(g->o4648);
    for (i = 0; i < 3; i++) {
        Save_ReadBytes(g->o46dc[i], 0x40);
    }
    Save_ReadBytes(&endMarker, 4);
    gLoadSave.f9c = gLoadSave.fa4;
    gLoadSave.cur = &gSaveSlots[gLoadSave.f9c];
    State_SetSfxVolume(&g->vol, g->vol.b, 0);
    State_SetMusicVolume(&g->vol, g->vol.a);
    for (j = 0; j < 3; j++) {
        if (Card_HasPage(gCardPages, 2, gLoadSave.fa4, j) != 0) {
            Card_ReadPagePart(gCardPages, 2, gLoadSave.fa4, j, g->o46ac[j], 0x10, 0, 0);
        } else {
            Mem_Set(g->o46ac[j], 0, 0x10);
        }
    }
    Game_OpenMenu(gGame, 2, 0, 6, g->f50, 0);
    Game_OpenMenu(gGame, 0xc, 1, 0, 0, 0);
    {
        Stamp now;
        const Date *pd = &g->d2;
        const Time *pt = &g->t2;
        now.Set(pd, pt);
        Npc_SimulateAbsence(gState->o21dc, &header.f14, &now);
        Hotel_CatchUpTimers(gState->o41f8, header.f14, now);
    }
}
}
