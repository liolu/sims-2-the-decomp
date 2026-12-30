/* compiler: 1.2/sp2p3 */
#include "m2c.h"
extern s32 gAspirationSanityMax;

/* Sets up the Sanity of a new game: value and maximum at 100, level 0, no urge, six full activities. */
void Sanity_Init(void *sanity) {
    s32 urgeIndex;
    u8 *urge;
    s32 activity;
    s32 value;
    volatile s32 scratch[8];

    activity                        = 0;
    value                           = gAspirationSanityMax << 0xC;
    scratch[0]                      = value;
    scratch[4]                      = value;
    *(s32 *) ((u8 *) sanity + 4)    = value;
    scratch[1]                      = value;
    scratch[5]                      = value;
    *(s32 *) ((u8 *) sanity + 0)    = value;
    *(s32 *) ((u8 *) sanity + 8)    = 0;
    scratch[2]                      = 0;
    scratch[6]                      = 0;
    *(s32 *) ((u8 *) sanity + 0xC)  = 0;
    *(s32 *) ((u8 *) sanity + 0x50) = -1;
    *(s32 *) ((u8 *) sanity + 0x4C) = 0;
    *(s8 *) ((u8 *) sanity + 0x74)  = 0;
    *(s8 *) ((u8 *) sanity + 0x75)  = 0;
    *(s32 *) ((u8 *) sanity + 0x6C) = -1;
    scratch[3]                      = 0x1E0000;
    do {
        value                           = scratch[3];
        scratch[7]                      = value;
        ((s32 *) sanity)[activity + 21] = value;
        activity += 1;
    } while (activity <= 5);
    urge      = (u8 *) sanity + 0x10;
    urgeIndex = 0;
    do {
        *(s32 *) (urge + 8) = 0;
        *(s32 *) (urge + 0) = 0;
        urgeIndex += 1;
        *(s32 *) (urge + 4) = 0;
        urge += 0xC;
    } while (urgeIndex < 5);
}
