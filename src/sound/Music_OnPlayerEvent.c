/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK Music_FadeSlotVolume(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern M2C_UNK gSound;

/* Normal player callback: records the end (bit 2) or the loop (bit 0x10) in gSound+0xB, keeps the marker value at
 * +4 and raises the music volume again after a ringtone. */
void Music_OnPlayerEvent(s32 event, s32 value, s32 extra) {
    switch (event) {                                 /* switch 1; irregular */
        case 0:                                         /* switch 1 */
        case 1:                                         /* switch 1 */
            switch (value) {                             /* switch 2; irregular */
                case 0:                                     /* switch 2 */
                    if (event == 0) {
                        M2C_FIELD(&gSound, u8 *, 0xB) = (u8) (M2C_FIELD(&gSound, u8 *, 0xB) | 2);
                    }
                    return;
                case 1:                                     /* switch 2 */
                    M2C_FIELD(&gSound, u8 *, 0xB) = (u8) (M2C_FIELD(&gSound, u8 *, 0xB) | 0x10);
                    Music_FadeSlotVolume(0, 0xFF, 0x80, 4);
                    return;
                case 2:                                     /* switch 2 */
                    Music_FadeSlotVolume(0, 0xFF, 0x80, 4);
                    return;
            }
            break;
        case 4:                                         /* switch 1 */
            if (extra == 1) {
                M2C_FIELD(&gSound, s32 *, 4)  = value;
                M2C_FIELD(&gSound, u8 *, 0xB) = (u8) (M2C_FIELD(&gSound, u8 *, 0xB) | 4);
            }
            return;
    }
}
