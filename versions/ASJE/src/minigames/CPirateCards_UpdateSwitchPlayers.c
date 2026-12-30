/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

extern u8 *gStylus;

/* Changes the active player (+0x2F1) and restarts at state 0; in local play, hides the hands and waits for a touch
 * before showing the right one. */
void CPirateCards_UpdateSwitchPlayers(void *self) {
    u8 var_lr;
    s32 temp_ip;
    s32 temp_lr;
    u8 temp_r3_3;
    u8 var_r1;
    void *temp_ip_2;
    void *temp_ip_3;
    void *temp_ip_4;
    void *temp_ip_5;
    void *temp_r3;
    void *temp_r3_2;

    if (((CPirateCards *) self)->netRole == 0) {
        var_lr = 0;
        do {
            temp_ip = (var_lr * 0x14) + (s32) self;
            temp_r3 = M2C_FIELD(temp_ip, void **, 0xC4);
            if (temp_r3 != NULL) {
                M2C_FIELD(temp_r3, s32 *, 4) = (s32) (M2C_FIELD(temp_r3, s32 *, 4) & ~1);
            }
            temp_r3_2 = M2C_FIELD(temp_ip, void **, 0x18C);
            if ((temp_r3_2 != NULL) && (((CPirateCards *) self)->opponentMode == 1)) {
                M2C_FIELD(temp_r3_2, s32 *, 4) = (s32) (M2C_FIELD(temp_r3_2, s32 *, 4) & ~1);
            }
            var_lr += 1;
        } while ((u32) var_lr < 0xAU);
        if (((u32) (*gStylus << 0x1B) >> 0x1F) == 0) {
            return;
        }
        ((CPirateCards *) self)->phase = 0;
        if (((CPirateCards *) self)->curPlayer == 0) {
            ((CPirateCards *) self)->curPlayer = 1U;
        } else {
            ((CPirateCards *) self)->curPlayer = 0U;
        }
        var_r1 = 0;
        do {
            if (((CPirateCards *) self)->curPlayer == 0) {
                temp_lr   = (var_r1 * 0x14) + (s32) self;
                temp_ip_2 = M2C_FIELD(temp_lr, void **, 0xC4);
                if (temp_ip_2 != NULL) {
                    M2C_FIELD(temp_ip_2, s32 *, 4) = (s32) (M2C_FIELD(temp_ip_2, s32 *, 4) | 1);
                }
                temp_ip_3 = M2C_FIELD(temp_lr, void **, 0x18C);
                if (temp_ip_3 != NULL) {
                    M2C_FIELD(temp_ip_3, s32 *, 4) = (s32) (M2C_FIELD(temp_ip_3, s32 *, 4) & ~1);
                }
            } else {
                temp_r3_3 = ((CPirateCards *) self)->opponentMode;
                if (temp_r3_3 == 1) {
                    temp_ip_4 = M2C_FIELD(((var_r1 * 0x14) + (s32) self), void **, 0x18C);
                    if (temp_ip_4 != NULL) {
                        M2C_FIELD(temp_ip_4, s32 *, 4) = (s32) (M2C_FIELD(temp_ip_4, s32 *, 4) | 1);
                    }
                } else if (temp_r3_3 == 0) {
                    temp_ip_5 = M2C_FIELD(((var_r1 * 0x14) + (s32) self), void **, 0x18C);
                    if (temp_ip_5 != NULL) {
                        M2C_FIELD(temp_ip_5, s32 *, 4) = (s32) (M2C_FIELD(temp_ip_5, s32 *, 4) | 1);
                    }
                }
            }
            var_r1 += 1;
        } while ((u32) var_r1 < 0xAU);
        return;
    }
    ((CPirateCards *) self)->phase = 0;
    if (((CPirateCards *) self)->curPlayer == 0) {
        ((CPirateCards *) self)->curPlayer = 1U;
        return;
    }
    ((CPirateCards *) self)->curPlayer = 0U;
}
