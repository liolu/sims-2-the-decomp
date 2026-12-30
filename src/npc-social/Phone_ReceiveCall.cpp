/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct Args {
    s32 a, b, c, d;
};

struct Kinds {
    u8 a, b, c, d;
};

struct Date {
    s32 year;
    s32 month;
    s32 day;
    s32 week;
};

struct Time {
    s32 hour;
    s32 minute;
    s32 second;
};

struct Scr {
    s32 f0;
    s32 id;
};

struct Mgr {
    u8 pad[0xdac];
    Scr *scr;
};

struct Game {
    s32 flags;
    u8 pad4[0x46dc - 4];
    u8 rings[3][0x40];
    u8 pad479c[0x47f0 - 0x479c];
    s32 clock[7];
};

extern "C" {
extern Mgr *gGame;
extern Game *gState;
extern s32 data_0212888c[];

void Music_PlayRingtone(s32 a);
void MusicSong_PlayRingtone(s32 a);
}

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

struct Stamp {
    s32 v;
    void Set(const Date *date, const Time *time) {
        s32 days = DateToDays(date->year + 2000, date->month, date->day);
        v        = (days - 1) * 86400 + 0x80000000 + (time->minute * 60 + time->hour * 3600 + time->second);
    }
};

struct Msg {
    Stamp time;
    Args args;
    Kinds kinds;
    s32 text;
    u16 sim;
    u8 used;
    u8 seen;
    s32 icon;
};

struct Phone {
    u8 active;
    u8 f1;
    s16 timer;
    u8 busy;
    u8 f5;
    u8 pad6[2];
    Msg msgs[10];
    Msg cur;
    u8 count;
    u8 ring;
};

static inline void Push(Phone *o, Msg *m) {
    u8 i = 0;
    do {
        if (o->msgs[i].used == 0) {
            o->msgs[i]      = *m;
            o->msgs[i].seen = 0;
            o->active       = 1;
            o->count        = 0;
            break;
        }
        i++;
    } while (i < 10);
}

static inline void Init(Msg *m) {
    m->time.v  = 0x80000000;
    m->text    = 0;
    m->sim     = 0;
    m->used    = 1;
    m->seen    = 0;
    m->icon    = 0x47;
    m->args.a  = 0;
    m->args.b  = 0;
    m->args.c  = 0;
    m->args.d  = 0;
    m->kinds.b = 0;
    m->kinds.a = 0;
    m->kinds.c = 0;
    m->kinds.d = 0;
}

static inline s32 ScrId(Mgr *m) {
    return m->scr != 0 ? m->scr->id : 0x32;
}

/* Makes an NPC call: phone = phone (State+0x3030), sim = NPC, text = text id, icon = voice sound, args = 4
 * parameters, kinds = their kinds (1 number). Outside normal play, leaves a message. */
extern "C" void Phone_ReceiveCall(Phone *phone, u16 sim, s32 text, s32 icon, Args *args, Kinds *kinds) {
    Msg newMessage;

    if (phone->cur.used != 0) {
        Push(phone, &phone->cur);
    }
    phone->active = 0;
    if (phone->busy == 0 && ScrId(gGame) == 12) {
        phone->timer = 100;
        if (phone->ring < 4 && (gState->flags & 0x20) == 0) {
            Music_PlayRingtone(phone->ring + 0x19);
        } else if ((gState->flags & 0x20) == 0) {
            s32 t = phone->ring - 4;
            if (gState->rings[t][0xf] != 0) {
                MusicSong_PlayRingtone(t);
                phone->timer = 200;
            } else {
                phone->ring = 0;
                Music_PlayRingtone(phone->ring + 0x19);
            }
        }
        phone->cur.sim  = sim;
        phone->cur.used = 1;
        phone->cur.text = text;
        {
            s32 now  = (s32) gState->clock;
            s32 time = now + 0x10;
            phone->cur.time.Set((Date *) now, (Time *) time);
        }
        phone->cur.icon = icon;
        if (args != 0) {
            phone->cur.args.a = args->a;
            phone->cur.args.b = args->b;
            phone->cur.args.c = args->c;
            phone->cur.args.d = args->d;
        }
        if (kinds != 0) {
            phone->cur.kinds.a = kinds->a;
            phone->cur.kinds.b = kinds->b;
            phone->cur.kinds.c = kinds->c;
            phone->cur.kinds.d = kinds->d;
        }
        phone->count = 0;
    } else {
        Init(&newMessage);
        newMessage.sim  = sim;
        newMessage.used = 1;
        newMessage.text = text;
        {
            s32 now  = (s32) gState->clock;
            s32 time = now + 0x10;
            newMessage.time.Set((Date *) now, (Time *) time);
        }
        newMessage.icon = icon;
        if (args != 0) {
            newMessage.args.a = args->a;
            newMessage.args.b = args->b;
            newMessage.args.c = args->c;
            newMessage.args.d = args->d;
        }
        if (kinds != 0) {
            newMessage.kinds.a = kinds->a;
            newMessage.kinds.b = kinds->b;
            newMessage.kinds.c = kinds->c;
            newMessage.kinds.d = kinds->d;
        }
        Push(phone, &newMessage);
    }
}
