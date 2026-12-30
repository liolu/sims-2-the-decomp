#include "m2c.h"

M2C_UNK Bg_ResetAllLayers();

/* Closes menu 15: resets all the background layers of the screen. */
void CInteractObjectMenu_Stop(void) {
    Bg_ResetAllLayers();
}
