/* compiler: 1.2/sp2p3 */
#include "m2c.h"
#include "nds_regs.h"

s32 TP_WaitCalibratedResult(u16 *);
M2C_UNK TP_RequestSamplingAsync();

/* Reads keys and touch screen directly into input: held, previous, pressed, released keys, position +8/+0xA and
 * stylus bits +0xC (1 held, 2 put down, 4 lifted). */
s32 MusicGame_ReadInput(void *arg0, void *input) {
    u16 touchData[4];
    u8 oldBits;
    s32 error;
    s32 var_r0;

    *(u16 *) ((u8 *) input + 2) = *(u16 *) input;
    *(u16 *) input              = (u16) ((((*(u16 *) REG_KEYINPUT) | (*(u16 *) 0x027fffa8)) ^ 0x2FFF) & 0x2FFF);
    *(s16 *) ((u8 *) input + 4) = (s16) (*(u16 *) input & (*(u16 *) input ^ *(u16 *) ((u8 *) input + 2)));
    *(s16 *) ((u8 *) input + 6) = (s16) (*(u16 *) ((u8 *) input + 2) & (*(u16 *) input ^ *(u16 *) ((u8 *) input + 2)));
    TP_RequestSamplingAsync();
    error = TP_WaitCalibratedResult(touchData);
    if (error != 0) {
        return error;
    }
    oldBits                      = *(u8 *) ((u8 *) input + 0xC);
    *(u8 *) ((u8 *) input + 0xC) = 0;
    if (touchData[2] == 1 && touchData[3] == 0) {
        *(u16 *) ((u8 *) input + 8)   = touchData[0];
        *(u16 *) ((u8 *) input + 0xA) = touchData[1];
    }
    if (touchData[2] == 1 && (touchData[3] == 0 || (oldBits & 1))) {
        u8 *q                        = (u8 *) input + 0xC;
        var_r0                       = *(u8 *) ((u8 *) input + 0xC) | 1;
        *(u8 *) ((u8 *) input + 0xC) = var_r0;
        if (!(oldBits & 1)) {
            var_r0 = *q | 2;
            *q     = var_r0;
        }
        return var_r0;
    }
    var_r0 = oldBits & 1;
    if (var_r0 != 0) {
        var_r0                       = *(u8 *) ((u8 *) input + 0xC) | 4;
        *(u8 *) ((u8 *) input + 0xC) = var_r0;
    }
    return var_r0;
}
