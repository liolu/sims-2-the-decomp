#include "m2c.h"

M2C_UNK ControllerParams_Copy(s32);

/* Copies the common parameters into the scratch ticket controller (+0x18): animation, data, end callback and type. */
void CLotteryTicketController_SetParams(s32 controller) {
    ControllerParams_Copy(controller + 0x18);
}
