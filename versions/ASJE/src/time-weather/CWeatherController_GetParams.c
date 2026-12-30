#include "m2c.h"

/* Returns the address of the parameters (+0x18) of the weather controller (type 0x34). */
s32 CWeatherController_GetParams(s32 self) {
    return self + 0x18;
}
