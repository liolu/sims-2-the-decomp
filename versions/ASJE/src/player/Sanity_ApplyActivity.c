/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

extern GameState *gState;

typedef enum {
    K1000 = 0x1000
} E1;
typedef enum {
    Z0 = 0
} E0;
typedef enum {
    K16C = 0x16C
} E2;
typedef enum {
    K1E = 0x1E0000
} E3;

/* Restores Sanity for activity +0x6C (0 to 5) according to +0x70, doubled if State+0x68 is 3; each activity wears
 * out then recharges. */
void Sanity_ApplyActivity(s32 *sanity) {
    volatile s32 fr[27];
    s32 activity;
    s32 isBonus;
    s32 shift;
    s32 gain;
    E0 z;
    E0 z2;
    s32 t;
    s32 i;
    s32 *entry;
    E1 a;
    E2 b;
    E3 c;

    activity = sanity[0x6C / 4];
    if (activity != -1) {
        a     = K1000;
        fr[0] = a;
        fr[9] = a;
        if (sanity[0x54 / 4 + activity] > a) {
            t      = sanity[1];
            fr[10] = t;
            if (sanity[0] < t) {
                isBonus = (gState->aspiration == 3);
                fr[1]   = 0x1000;
                fr[11]  = 0x1000;
                sanity[0x54 / 4 + activity] -= 0x1000;
                shift     = sanity[0x70 / 4] << isBonus;
                gain      = 0xCC << shift;
                fr[3]     = gain;
                fr[20]    = gain;
                gain      = sanity[0] + (0xCC << shift);
                fr[2]     = gain;
                fr[12]    = gain;
                sanity[0] = gain;
                z         = Z0;
                fr[13]    = z;
                fr[21]    = z;
                if (sanity[0] < z) {
                    fr[14]    = z;
                    fr[22]    = z;
                    sanity[0] = z;
                }
                t      = sanity[1];
                fr[25] = t;
                fr[23] = t;
                if (sanity[0] > t) {
                    fr[24]    = t;
                    sanity[0] = t;
                }
                z2     = Z0;
                fr[4]  = z2;
                fr[15] = z2;
                entry  = sanity + sanity[0x6C / 4];
                if (entry[0x54 / 4] < z2) {
                    fr[5]           = z2;
                    fr[16]          = z2;
                    entry[0x54 / 4] = z2;
                }
            }
        }
    }
    fr[6] = b = K16C;
    fr[7] = c = K1E;
    for (i = 0; i <= 5; i++) {
        t      = fr[6];
        fr[17] = t;
        sanity[0x54 / 4 + i] += t;
        t      = fr[7];
        fr[18] = t;
        if (sanity[0x54 / 4 + i] >= t) {
            fr[8]                = c;
            fr[19]               = c;
            sanity[0x54 / 4 + i] = c;
        }
    }
    sanity[0x6C / 4] = -1;
    sanity[0x70 / 4] = 1;
}
