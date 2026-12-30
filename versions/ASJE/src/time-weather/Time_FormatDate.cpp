/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct Date {
    s32 year;
    s32 month;
    s32 day;
    s32 week;
};

struct Time {
    u32 hour;
    s32 minute;
    s32 second;
};

extern "C" {
extern char data_021385c8[];
extern char data_021385cc[];
extern char data_021385d4[];
extern char data_021385d8[];

Date Time_GetDate(s32 *t);
s32 FX_ModS32(s32, s32);
int sprintf(char *, const char *, ...);
char *Text_GetString(s32);
char *Time_FormatDate(s32 *t, char *out, const char *fmt);
}

static inline Time ToTime(s32 *t) {
    Time r;
    s32 v;
    s32 s;
    s32 m;

    v = *t;
    if (v < 0) {
        s = FX_ModS32(v + 0x80000000, 0x15180);
    } else {
        s = FX_ModS32(v + 0x2D7F, 0x15180);
    }
    m        = FX_ModS32(s, 0xE10);
    r.hour   = s / 0xE10;
    r.minute = m / 0x3C;
    r.second = FX_ModS32(m, 0x3C);
    return r;
}

static inline char *DayShort(s32 week) {
    s32 id = week + 0x8f;
    return Text_GetString(id);
}

static inline char *DayLong(s32 week) {
    s32 id = week + 0x88;
    return Text_GetString(id);
}

static inline char *MonthLong(s32 month) {
    s32 id = month + 0x96;
    return Text_GetString(id);
}

static inline char *MonthShort(s32 month) {
    s32 id = month + 0xa2;
    return Text_GetString(id);
}

static inline char *AmPmLower(u32 hour) {
    s32 id = (hour > 11) + 0xb2;
    return Text_GetString(id);
}

static inline char *AmPmUpper(u32 hour) {
    s32 id = (hour > 11) + 0xb0;
    return Text_GetString(id);
}

static inline s32 Hour12(s32 hour) {
    s32 h = FX_ModS32(hour, 12);
    return (h == 0 ? 1 : 0) * 12 + h;
}

/* Writes a date as text: seconds = seconds, out = output (also returned), fmt = PHP-like format with codes d, D,
 * m, M, Y, h, H, i, s preceded by %. */
char *Time_FormatDate(s32 *seconds, char *out, const char *fmt) {
    Date date = Time_GetDate(seconds);
    Time time = ToTime(seconds);
    char buf[64];
    char *start = out;
    char *src   = buf;

    sprintf(buf, data_021385c8, fmt);
    while (*src != 0) {
        if (*src != '%') {
            *out++ = *src++;
            continue;
        }
        switch (src[1]) {
            case 'd':
                out += sprintf(out, data_021385cc, date.day);
                break;
            case 'D':
                out += sprintf(out, data_021385c8, DayShort(date.week));
                break;
            case 'j':
                out += sprintf(out, data_021385d4, date.day);
                break;
            case 'l':
                out += sprintf(out, data_021385c8, DayLong(date.week));
                break;
            case 'w':
                out += sprintf(out, data_021385d4, date.week);
                break;
            case 'F':
                out += sprintf(out, data_021385c8, MonthLong(date.month));
                break;
            case 'm':
                out += sprintf(out, data_021385cc, date.month);
                break;
            case 'M':
                out += sprintf(out, data_021385c8, MonthShort(date.month));
                break;
            case 'n':
                out += sprintf(out, data_021385d4, date.month);
                break;
            case 'Y':
                out += sprintf(out, data_021385d8, date.year);
                break;
            case 'y':
                out += sprintf(out, data_021385cc, date.year);
                break;
            case 'a':
                out += sprintf(out, data_021385c8, AmPmLower(time.hour));
                break;
            case 'A':
                out += sprintf(out, data_021385c8, AmPmUpper(time.hour));
                break;
            case 'g':
                out += sprintf(out, data_021385d4, Hour12(time.hour));
                break;
            case 'G':
                out += sprintf(out, data_021385d4, time.hour);
                break;
            case 'h':
                out += sprintf(out, data_021385cc, Hour12(time.hour));
                break;
            case 'H':
                out += sprintf(out, data_021385cc, time.hour);
                break;
            case 'i':
                out += sprintf(out, data_021385cc, time.minute);
                break;
            case 's':
                out += sprintf(out, data_021385cc, time.second);
                break;
            case '%':
                *out++ = '%';
                break;
            case 0:
                return start;
            default:
                return start;
        }
        src += 2;
    }
    *out = 0;
    return start;
}
