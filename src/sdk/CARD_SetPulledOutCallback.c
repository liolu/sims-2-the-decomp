#include "m2c.h"

extern s32 gCardPulledOutCallback;

/* Stores in gCardPulledOutCallback the function called when the player pulls the game card out. */
void CARD_SetPulledOutCallback(s32 callback) {
    gCardPulledOutCallback = callback;
}
