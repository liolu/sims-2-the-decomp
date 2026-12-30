/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

/* Chains the 0x14 byte nodes of the new block blockIndex and adds them to the free reserve. */
s32 CListManagerParallel_InitNodeBlock(CListManagerParallel *self, s32 blockIndex) {
    u8 *temp_ip;
    s32 *temp_r6;
    s32 *var_r5;
    s32 temp_r3;
    u16 var_r2;
    void *temp_r4;
    temp_r4                                  = (u8 *) self + (blockIndex * 4);
    var_r5                                   = M2C_FIELD(temp_r4, s32 **, 0x34);
    M2C_FIELD(((void *) self), s32 **, 0x20) = var_r5;
    *var_r5                                  = 0;
    var_r2                                   = 1;
    if ((s32) (u8) self->blockSize > 1) {
        do {
            temp_r3                       = var_r2 * 0x14;
            temp_ip                       = (u8 *) M2C_FIELD(temp_r4, s32 **, 0x34);
            temp_r6                       = var_r5;
            *(s32 *) (temp_ip + temp_r3)  = 0;
            var_r5                        = (s32 *) (temp_ip + temp_r3);
            M2C_FIELD(temp_r6, s32 **, 4) = var_r5;
            var_r2 += 1;
        } while ((s32) var_r2 < (s32) (u8) self->blockSize);
    }
    M2C_FIELD(((void *) self), s32 **, 0x24) = var_r5;
    self->capacity                           = (u16) (self->capacity + (u8) self->blockSize);
    return 1;
}
