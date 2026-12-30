/* compiler: 1.2/sp2p3  */
#include "m2c.h"

/* Writes a compressed pattern cell and advances the pointer cursor: channel, note, instrument, volume, effect and
 * parameter; 0xFF means a missing field. */
void MusicPattern_WriteCell(void **cursor, u8 channel, u8 arg2, u8 arg3, s32 arg4, u8 effect, u8 param) {
    void *temp_lr;
    void *temp_lr_2;
    void *temp_r2;
    void *temp_r2_2;
    void *temp_r2_3;
    void *temp_r2_4;
    void *temp_r2_5;
    void *temp_r2_6;
    void *temp_r2_7;
    void *temp_r2_8;
    void *temp_r4;

    M2C_FIELD(*cursor, u8 *, 0) = channel;
    if (effect != 0xFF) {
        temp_r4                     = *cursor;
        M2C_FIELD(temp_r4, u8 *, 0) = (u8) (M2C_FIELD(temp_r4, u8 *, 0) | 0xC0);
        M2C_FIELD(*cursor, u8 *, 1) = effect;
        M2C_FIELD(*cursor, u8 *, 2) = param;
        if (arg2 != 0xFF) {
            temp_lr                     = *cursor;
            M2C_FIELD(temp_lr, u8 *, 1) = (u8) (M2C_FIELD(temp_lr, u8 *, 1) | 0x20);
            M2C_FIELD(*cursor, u8 *, 3) = arg2;
            if (arg3 != 0xFF) {
                temp_r2                     = *cursor;
                M2C_FIELD(temp_r2, u8 *, 1) = (u8) (M2C_FIELD(temp_r2, u8 *, 1) | 0x40);
                M2C_FIELD(*cursor, u8 *, 4) = arg3;
                if (arg4 == 0xFF) {
                    *cursor += 5;
                    return;
                }
                temp_r2_2                     = *cursor;
                M2C_FIELD(temp_r2_2, u8 *, 1) = (u8) (M2C_FIELD(temp_r2_2, u8 *, 1) | 0x80);
                M2C_FIELD(*cursor, s8 *, 5)   = (s8) arg4;
                *cursor += 6;
                return;
            }
            if (arg4 == 0xFF) {
                *cursor += 4;
                return;
            }
            temp_r2_3                     = *cursor;
            M2C_FIELD(temp_r2_3, u8 *, 1) = (u8) (M2C_FIELD(temp_r2_3, u8 *, 1) | 0x80);
            M2C_FIELD(*cursor, u8 *, 4)   = (u8) arg4;
            *cursor += 5;
            return;
        }
        if (arg3 != 0xFF) {
            temp_r2_4                     = *cursor;
            M2C_FIELD(temp_r2_4, u8 *, 1) = (u8) (M2C_FIELD(temp_r2_4, u8 *, 1) | 0x40);
            M2C_FIELD(*cursor, u8 *, 3)   = arg3;
            if (arg4 == 0xFF) {
                *cursor += 4;
                return;
            }
            temp_r2_5                     = *cursor;
            M2C_FIELD(temp_r2_5, u8 *, 1) = (u8) (M2C_FIELD(temp_r2_5, u8 *, 1) | 0x80);
            M2C_FIELD(*cursor, u8 *, 4)   = (u8) arg4;
            *cursor += 5;
            return;
        }
        if (arg4 == 0xFF) {
            *cursor += 3;
            return;
        }
        temp_r2_6                     = *cursor;
        M2C_FIELD(temp_r2_6, u8 *, 1) = (u8) (M2C_FIELD(temp_r2_6, u8 *, 1) | 0x80);
        M2C_FIELD(*cursor, u8 *, 3)   = (u8) arg4;
        *cursor += 4;
        return;
    }
    if ((arg2 != 0xFF) || (arg3 != 0xFF)) {
        temp_lr_2                     = *cursor;
        M2C_FIELD(temp_lr_2, u8 *, 0) = (u8) (M2C_FIELD(temp_lr_2, u8 *, 0) | 0x80);
        M2C_FIELD(*cursor, u8 *, 1)   = arg2;
        M2C_FIELD(*cursor, u8 *, 2)   = arg3;
        if (arg4 == 0xFF) {
            *cursor += 3;
            return;
        }
        temp_r2_7                     = *cursor;
        M2C_FIELD(temp_r2_7, u8 *, 1) = (u8) (M2C_FIELD(temp_r2_7, u8 *, 1) | 0x80);
        M2C_FIELD(*cursor, u8 *, 3)   = (u8) arg4;
        *cursor += 4;
        return;
    }
    if (arg4 == 0xFF) {
        return;
    }
    temp_r2_8                     = *cursor;
    M2C_FIELD(temp_r2_8, u8 *, 0) = (u8) (M2C_FIELD(temp_r2_8, u8 *, 0) | 0x40);
    M2C_FIELD(*cursor, u8 *, 1)   = (u8) arg4;
    *cursor += 2;
}
