/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* Attaches the model's animated collision table (6 bytes per animation, file at +4, 0xFFFF = none) and records
 * whether any exists. */
void CollisionAnim_SetTable(void *data, void *arg1, u16 animCount) {
    s32 var_lr;
    s8 var_r1;
    u16 temp_r3;
    void *var_ip;

    M2C_FIELD(data, u16 *, 0xC) = animCount;
    if (animCount == 0) {
        return;
    }
    M2C_FIELD(data, void **, 4) = arg1;
    temp_r3                     = M2C_FIELD(data, u16 *, 0xC);
    var_lr                      = 0;
    if ((s32) temp_r3 > 0) {
        var_ip = M2C_FIELD(data, void **, 4);
    loop_4:
        if (M2C_FIELD(var_ip, u16 *, 4) != 0xFFFF) {
            var_r1 = 1;
        } else {
            var_lr += 1;
            var_ip += 6;
            if (var_lr >= (s32) temp_r3) {
                goto block_7;
            }
            goto loop_4;
        }
    } else {
    block_7:
        var_r1 = 0;
    }
    M2C_FIELD(data, s8 *, 8) = var_r1;
}
