#include "m2c.h"

M2C_UNK Bg_ResetAllLayers();

/* Closes the "under construction" screen by resetting every background layer. */
void CUnderConstructionMenu_Stop(void) {
    Bg_ResetAllLayers();
}
