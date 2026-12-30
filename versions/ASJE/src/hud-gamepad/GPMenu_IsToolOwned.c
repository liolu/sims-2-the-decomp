/* compiler: 1.2/sp2p3 */
#include "m2c.h"
extern u32 *gState;

/* Returns 1 if the tool is owned: tests bit (number at +4) + 1 in the State flags. */
s32 GPMenu_IsToolOwned(u8 *self) {
    s32 toolBit;
    toolBit = *(s32 *) (self + 0x4) + 1;
    return (gState[toolBit >> 5] & (1u << (toolBit & 31))) != 0;
}
