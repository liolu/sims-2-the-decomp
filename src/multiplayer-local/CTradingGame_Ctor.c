/* compiler: 1.2/sp2p3 */
#include "m2c.h"

void CMenu_Ctor(void *, s32, s32, s32, s32);
extern u8 data_02131998[];
extern u8 CTradingGame_vtable[];
extern u8 data_02136b9c[];

/* Builds the painting and music trading screen (menu 0x30). step is the step (+0x28), slot the chosen slot
 * (+0xC0), receivedData the received receivedData (+0xC4). */
void *CTradingGame_Ctor(void *self, s32 step, s32 slot, s32 receivedData) {
    u8 *bytes = (u8 *) self;
    u8 *rowPtr;
    s32 zero;
    s32 j;

    CMenu_Ctor(self, 0x30, step, slot, receivedData);
    *(u8 **) (bytes + 0x24) = data_02131998;
    *(u8 **) bytes          = CTradingGame_vtable;
    *(u8 **) (bytes + 0x24) = data_02136b9c;
    zero                    = 0;
    *(s32 *) (bytes + 0x2c) = zero;
    rowPtr                  = bytes + 0x40;
    do {
        j               = zero;
        *(s32 *) rowPtr = zero;
        do {
            ((s32 *) rowPtr)[j + 1] = zero;
            j++;
        } while (j < 2);
        rowPtr += 0xc;
    } while (rowPtr != bytes + 0xa0);
    *(s32 *) (bytes + 0xa4) = zero;
    *(s32 *) (bytes + 0xa8) = zero;
    *(s32 *) (bytes + 0xac) = 2;
    *(s32 *) (bytes + 0xb0) = zero;
    *(s32 *) (bytes + 0xb4) = zero;
    *(s32 *) (bytes + 0xb8) = zero;
    *(s32 *) (bytes + 0xc0) = -1;
    *(s32 *) (bytes + 0xc4) = zero;
    *(s32 *) (bytes + 0x28) = step;
    *(s32 *) (bytes + 0xc0) = slot;
    *(s32 *) (bytes + 0xc4) = receivedData;
    *(s32 *) (bytes + 0x30) = zero;
    *(s32 *) (bytes + 0x34) = zero;
    return self;
}
