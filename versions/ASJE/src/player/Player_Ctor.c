/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

M2C_UNK Player_Reset(void *);
M2C_UNK sprintf(void *, M2C_UNK *);
extern M2C_UNK data_02132c38;

/* Constructor of the player data (State+0x18): empties the ground objects of the 33 rooms, sets the name "Sim" and
 * zeroes everything else. */
void *Player_Ctor(void *player) {
    void *var_lr;
    void *var_r2;

    ((PlayerData *) player)->unk_8  = 0;
    ((PlayerData *) player)->unk_24 = 0x80000000;
    ((PlayerData *) player)->unk_28 = 0x80000000;
    ((PlayerData *) player)->unk_2C = 0;
    ((PlayerData *) player)->unk_30 = 0;
    ((PlayerData *) player)->unk_34 = 0;
    var_lr                          = player + 0x70;
    do {
        var_r2 = var_lr;
    loop_2:
        M2C_FIELD(var_r2, s32 *, 0) = 0;
        M2C_FIELD(var_r2, s32 *, 4) = 0;
        M2C_FIELD(var_r2, s32 *, 8) = 0;
        var_r2 += 0x10;
        if (var_r2 != (var_lr + 0xF0)) {
            goto loop_2;
        }
        M2C_FIELD(var_lr, s32 *, 0xF4) = 0x80000000;
        M2C_FIELD(var_lr, s8 *, 0xF8)  = 0;
        var_lr += 0xFC;
    } while (var_lr != (player + 0x20EC));
    M2C_FIELD(player, s32 *, 0x2130)          = 0;
    M2C_FIELD(player, s32 *, 0x2134)          = 0;
    M2C_FIELD(player, s32 *, 0x2138)          = 0;
    ((PlayerData *) player)->plateCooldownEnd = 0x80000000;
    sprintf(((PlayerData *) player)->name, &data_02132c38);
    Player_Reset(player);
    ((PlayerData *) player)->aspiration = 0;
    return player;
}
