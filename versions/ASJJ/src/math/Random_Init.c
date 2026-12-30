/* compiler: 1.2/sp2p3 */
#include "m2c.h"
typedef struct Date {
    s32 year, month, day, week;
} Date;
typedef struct Time {
    s32 hour, min, sec;
} Time;
extern u32 *gRandomTable;
extern s32 data_0213d288;
extern u32 data_0213d28c;
extern s32 data_0213d274;
extern s32 data_0213d278;
extern u32 *data_0213d27c;
extern u32 *Mem_AllocRaw(s32, s32, s32);
extern void RTC_GetDateTime(Date *, Time *);

static inline void Seed(u32 seed) {
    u32 x = seed | 1, *s = gRandomTable;
    int j;
    data_0213d28c = seed;
    for (data_0213d278 = 0, *s++ = x, j = 0x270; --j; *s++ = (x *= 69069))
        ;
    data_0213d278 = 0x26f;
    data_0213d27c = gRandomTable + 1;
}

/* Creates the random generator and seeds it from the console date and time. */
void Random_Init(void) {
    Date d;
    Time time;
    u32 seed;
    gRandomTable = Mem_AllocRaw(0x9c4, 3, 4);
    RTC_GetDateTime(&d, &time);
    data_0213d274 = -1;
    seed          = (time.sec << 24) + (time.hour << 16) + (time.min << 8) + ((d.day + d.month) << 4) + time.sec;
    data_0213d288++;
    *(s32 *) &data_0213d28c = seed;
    Seed(seed);
}
