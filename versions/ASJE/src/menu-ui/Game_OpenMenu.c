#include "m2c.h"

/* Requests opening menu menu on screen screen with parameters param1 to param3; taken into account on the next
 * frame. */
void Game_OpenMenu(s32 game, s32 menu, s32 screen, s32 param1, s32 param2, s32 param3) {
    void *temp_r2;

    temp_r2                          = game + (screen << 5);
    M2C_FIELD(temp_r2, s32 *, 0xDF0) = menu;
    M2C_FIELD(temp_r2, s32 *, 0xDF4) = param1;
    M2C_FIELD(temp_r2, s32 *, 0xDF8) = param2;
    M2C_FIELD(temp_r2, s32 *, 0xDFC) = param3;
}
