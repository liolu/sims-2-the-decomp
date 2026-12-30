/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 *gState;

/* Converts logical animation logicalAnim (0 to 5) into the real animation number for this character; for an NPC,
 * takes its mood in State (+0x21DC) into account. */
u32 CActor_GetBasicAnim(u8 *self, s32 logicalAnim) {
    u16 actorId;
    u16 t;
    u8 *npcRecord;
    u32 mood;
    u32 animNumber;

    actorId = *(u16 *) (self + 0xa);
    if (actorId <= 0x38) {
        npcRecord = (u8 *) ((s32) gState + 0x21dc) + actorId * 0x2c;
        mood      = npcRecord[0x1a];
        if (mood != 0) {
            return (u16) (logicalAnim + 0xdd + (mood << 2));
        }
    }
    t = (u16) (actorId + 0xffc5);
    if (t <= 1) {
        switch (logicalAnim) {
            case 0:
                return 0x96;
            case 1:
            case 2:
            case 3:
                return 0x95;
            case 5:
                return 0x97;
            case 4:
            default:
                return 0x95;
        }
    }
    switch (logicalAnim) {
        case 0:
            return 3;
        case 1:
            return 0;
        case 2:
        case 3:
            return 1;
        case 5:
            animNumber = 0x3f;
            if (actorId != 0x39) {
                return animNumber;
            }
            if (gState[0x4000 + 0x7ca] == 0xd) {
                animNumber = 0xae;
            }
            return animNumber;
        case 4:
        default:
            return 0;
    }
}
