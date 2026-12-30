/* compiler: 1.2/sp3 */
#include "m2c.h"

s32 mult64anddiv(s32 a, s32 b, s32 c);
u32 RADTimerRead(void);

/* Waits the needed time after a read of byteCount bytes to imitate a slower medium, according to the rate at
 * +0xBC. */
void BinkFile_SimulateSpeed(u8 *io, s32 byteCount, u32 startTime) {
    s32 targetTime;
    u32 now;
    u8 *s;
    s32 *debt;
    s32 d;
    u32 t;

    targetTime = mult64anddiv(byteCount, 0x3E8, *(s32 *) (io + 0xBC));
    now        = RADTimerRead();
    s          = io + 0x54;
    debt       = (s32 *) (s + 0x6C);
    *debt      = *(s32 *) (s + 0x6C) + (targetTime - (s32) (now - startTime));
    if (*(s32 *) (io + 0xC0) > 0) {
        do {
            do {
                t = RADTimerRead();
                d = t - now;
            } while (d < *(s32 *) (io + 0xC0));
            now   = t;
            *debt = *debt - d;
        } while (*(s32 *) (io + 0xC0) > 0);
    }
}
