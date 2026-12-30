/* compiler: 1.2/sp2p3 -pragma "opt_propagation off" */
#include "m2c.h"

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

struct Fx32 {
    s32 v;
    Fx32 &operator=(Fx32 b) {
        v = b.v;
        return *this;
    }
};

typedef struct Pair {
    Fx32 a;
    Fx32 b;
    Pair &operator=(const Pair &o) {
        a = o.a;
        b = o.b;
        return *this;
    }
} Pair;

typedef struct {
    s32 id;
    Pair pos;
    u16 fc;
    u8 fe;
    u8 ff;
    s32 f10;
    s32 f14;
    s32 f18;
    u8 name[0x10];
    u8 f2c;
} Rec;

typedef struct {
    u8 *f0;
    u8 pad[0x98];
    s32 f9c;
    s32 fa0;
    s32 fa4;
} Glob;

extern "C" {
extern Glob gLoadSave;
extern s32 data_0212888c[];
void sprintf(void *, void *);
void Save_WriteBytes(void *, s32);
}

static inline s32 DateToDays(s32 year, s32 month, s32 day) {
    s32 y    = year - 2000;
    s32 days = y * 365 + (y >> 2) + day + data_0212888c[(u32) (month - 1)];
    s32 adj;
    if ((y & 3) != 0 || month > 2) {
        adj = 1;
    } else {
        adj = 0;
    }
    return days + adj;
}

static inline s32 Conv(Date *date, Time *time) {
    s32 days = DateToDays(date->year + 2000, date->month, date->day);
    return (days - 1) * 86400 + 0x80000000 + (time->minute * 60 + time->hour * 3600 + time->second);
}

/* Fills and writes the 0x30-byte header header: volumes, concept art bits +0xC, creation date +0x10, last date
 * +0x14, money +0x18, name +0x1C, room +0x2C. */
extern "C" void State_WriteSaveHeader(u8 *state, Rec *header) {
    Date *createDate;
    Time *createTime;
    Date *lastDate;
    Time *lastTime;

    header->id  = gLoadSave.fa0++;
    header->fe  = gLoadSave.fa4;
    header->pos = *(Pair *) (state + 0x2f70);
    if (gLoadSave.f9c == -1) {
        header->fc = *(s32 *) (state + 0x47a4);
    } else {
        header->fc = *(u16 *) (gLoadSave.f0 + 0xc) | *(s32 *) (state + 0x47a4);
    }
    header->f18 = *(s32 *) (state + 0x2f60);
    createDate  = (Date *) (state + 0x47d4);
    createTime  = (Time *) (state + 0x47e4);
    header->f10 = Conv(createDate, createTime);
    lastDate    = (Date *) (state + 0x47f0);
    lastTime    = (Time *) (state + 0x4800);
    header->f14 = Conv(lastDate, lastTime);
    sprintf(header->name, state + 0x53);
    header->f2c = state[0x50];
    Save_WriteBytes(header, 0x30);
}
