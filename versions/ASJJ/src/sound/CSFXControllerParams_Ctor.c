/* compiler: 1.2/sp2p3 */
#include "m2c.h"

void ControllerParams_Ctor(void);
void ControllerParams_SetType(void *, s32);
extern u8 data_02138ee8;

/* Constructor of the CSFXController parameters: music 0x2A and sound 0x2A0 = none (+0x10, +0x12), neutral position
 * (+0x18), no jingle (+0x14). */
void *CSFXControllerParams_Ctor(u8 *paramsPtr) {
    volatile s32 fr[2];
    s32 a;
    s32 b;
    s32 c;

    ControllerParams_Ctor();
    *(s32 *) (paramsPtr + 0x18) = 0;
    *(s32 *) (paramsPtr + 0x1C) = 0;
    *(s32 *) (paramsPtr + 0x20) = 0;
    ControllerParams_SetType(paramsPtr, 0x2D);
    *(s16 *) (paramsPtr + 0x10) = 0x2A;
    *(s16 *) (paramsPtr + 0x12) = 0x2A0;
    a                           = *(s32 *) (&data_02138ee8 + 0);
    *(s32 *) (paramsPtr + 0x18) = a;
    b                           = *(s32 *) (&data_02138ee8 + 4);
    fr[0]                       = b;
    *(s32 *) (paramsPtr + 0x1C) = b;
    c                           = *(s32 *) (&data_02138ee8 + 8);
    fr[1]                       = c;
    *(s32 *) (paramsPtr + 0x20) = c;
    *(s32 *) (paramsPtr + 0x24) = 0;
    *(s8 *) (paramsPtr + 0x14)  = 0;
    return paramsPtr;
}
