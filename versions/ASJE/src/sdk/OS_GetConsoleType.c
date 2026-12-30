/* compiler: 1.2/sp2p3 */
#include "m2c.h"

s32 OSi_IsRunOnDebugger();
s32 OSi_GetDeviceType();
s32 OS_IsRunOnEmulator();
extern s32 gOsConsoleType;

/* Determines the console type (real DS, emulator or debugger), keeps the result in gOsConsoleType and returns it. */
s32 OS_GetConsoleType(void) {
    s32 deviceType;
    s32 var_r2;

    if (gOsConsoleType == -1) {
        deviceType = OSi_GetDeviceType();
        if (OS_IsRunOnEmulator() != 0) {
            var_r2 = deviceType | 0x10000000;
        } else if (OSi_IsRunOnDebugger() != 0) {
            var_r2 = deviceType | 0x40000000;
        } else if (deviceType & 0x01000000) {
            var_r2 = deviceType | 0x20000000;
        } else {
            var_r2 = deviceType | 0x80000000;
        }
        gOsConsoleType = var_r2 | *(u16 *) 0x027FFFFA;
    }
    return gOsConsoleType;
}
