/* compiler: 1.2/sp2p3  */
#include "m2c.h"

s32 PM_SendUtilityCommandAsync();

/* Library function: sets the state of the power LED. */
s32 PMi_SetLEDAsync(s32 status) {
    s32 var_r0;

    switch (status) {                                 /* irregular */
        case 1:
            var_r0 = 1;
            break;
        case 3:
            var_r0 = 2;
            break;
        case 2:
            var_r0 = 3;
            break;
        default:
            var_r0 = 0;
            break;
    }
    if (var_r0 == 0) {
        return 0xFFFF;
    }
    return PM_SendUtilityCommandAsync();
}
