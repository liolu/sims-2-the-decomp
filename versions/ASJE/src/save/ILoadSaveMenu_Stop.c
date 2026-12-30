#include "m2c.h"

M2C_UNK Bg_ResetAllLayers();

/* Closes the load or save menu by resetting all background layers of the current screen. */
void ILoadSaveMenu_Stop(void) {
    Bg_ResetAllLayers();
}
