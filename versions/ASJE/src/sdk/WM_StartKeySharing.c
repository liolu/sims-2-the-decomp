/* compiler: 1.2/sp2p3 */
#include "m2c.h"
extern void *WMi_GetSystemWork(void);
extern s32 WMi_CheckStateEx(s32, s32, s32);
extern void DC_InvalidateRange(void *, s32);
extern s16 WM_StartDataSharing(void *, s32, s32, s32, s32);

/* Starts key sharing between consoles on port 8 (2 bytes per player), then calls arg0 with a message of type 0x15. */
s32 WM_StartKeySharing(void (*arg0)(s16 *)) {
    s16 sp4;
    volatile s16 sp6;
    s32 temp_r0;
    u8 *systemWork;

    systemWork = (u8 *) WMi_GetSystemWork();
    temp_r0    = WMi_CheckStateEx(2, 9, 0xA);
    if (temp_r0 != 0) {
        return temp_r0;
    }
    DC_InvalidateRange(*(void **) (systemWork + 4) + 0xC, 4);
    if (*(s32 *) (*(u8 **) (systemWork + 4) + 0xC) == 0) {
        return 3;
    }
    *(s32 *) (systemWork + 0x15C) = 1;
    sp6                           = WM_StartDataSharing(systemWork + 0x160, 8, 0xFFFF, 2, 1);
    sp4                           = 0x15;
    arg0(&sp4);
    return 2;
}
