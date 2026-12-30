/* compiler: 1.2/sp2p3 */
#include "m2c.h"

s32 CGoonController_GetGoonType(void *);

/* Returns sound sound (0 to 9) specific to the enemy's gang; 0x47 if the gang or the index is unknown. */
s32 CGoonController_GetSound(void *self, s32 sound) {
    switch (CGoonController_GetGoonType(self)) {
        case 2:
            switch (sound) {
                case 0:
                    return 0x1FD;
                case 1:
                    return 0x1FF;
                case 2:
                    return 0x200;
                case 3:
                    return 0x1F2;
                case 4:
                    return 0x1EE;
                case 5:
                    return 0x107;
                case 6:
                    return 0x255;
                case 7:
                    return 0xC3;
                case 8:
                    return 0x1F3;
            }
            break;
        case 1:
        case 5:
            switch (sound) {
                case 0:
                    return 0x183;
                case 1:
                    return 0x186;
                case 2:
                    return 0x187;
                case 3:
                    return 0x17B;
                case 4:
                    return 0x177;
                case 5:
                    return 0x107;
                case 6:
                    return 0x255;
                case 7:
                    return 0xC3;
                case 8:
                    return 0x17C;
                case 9:
                    return 0x177;
            }
            break;
        case 3:
            switch (sound) {
                case 0:
                    return 0x1BB;
                case 1:
                    return 0x1C3;
                case 2:
                    return 0x1B9;
                case 3:
                    return 0x1B5;
                case 4:
                    return 0x1B2;
                case 5:
                    return 0x107;
                case 6:
                    return 0x255;
                case 7:
                    return 0xC3;
                case 8:
                    return 0x1B7;
            }
            break;
        case 0:
            switch (sound) {
                case 0:
                    return 0x197;
                case 1:
                    return 0x19A;
                case 2:
                    return 0x19C;
                case 3:
                    return 0x18F;
                case 4:
                    return 0x18A;
                case 5:
                    return 0x107;
                case 6:
                    return 0x255;
                case 7:
                    return 0xC3;
                case 8:
                    return 0x191;
                case 9:
                    return 0x190;
            }
        case 4:
            switch (sound) {
                case 0:
                    return 0x24D;
                case 1:
                    return 0x250;
                case 2:
                    return 0x252;
                case 3:
                    return 0x245;
                case 4:
                    return 0x240;
                case 5:
                    return 0x107;
                case 6:
                    return 0x255;
                case 7:
                    return 0xC3;
                case 8:
                    return 0x247;
                case 9:
                    return 0x246;
            }
            break;
    }
    return 0x47;
}
