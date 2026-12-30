/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 CMooGooMonkey_vtable;
extern u8 data_ov010_02152da0;
void CMenu_Ctor(void *, s32, s32, s32, s32);

/* Constructor of the Moogoo Monkey menu: linkMode = 1 enables wireless mode with linkParam; playerCount is the
 * number of linked players (+0x20F). */
void *CMooGooMonkey_Ctor(void *self, s32 linkMode, s32 linkParam, s32 playerCount) {
    CMenu_Ctor(self, 30, linkMode, linkParam, playerCount);
    *(u8 **) self = &CMooGooMonkey_vtable;
    if (linkMode == 1) {
        data_ov010_02152da0    = (u8) linkParam;
        *((u8 *) self + 0x20F) = (u8) playerCount;
    } else {
        data_ov010_02152da0 = 0;
    }
    return self;
}
