/* compiler: 1.2/sp2p3 */
#include "m2c.h"
#include "nds_regs.h"
extern u8 gCardCommon;
extern u8 Mem_UncompressEscapeLz;
extern u8 CARDi_OnReadCard;
s32 OS_GetDTCMAddress(void);
void DC_StoreRange(s32, s32);
void DC_InvalidateRange(s32, s32);
void IC_InvalidateRange(s32, s32);
void OS_SetIrqFunction(s32, void *);
void OS_ResetRequestIrqMask(s32);
void OS_EnableIrqMask(u32);
void DC_WaitWriteBufferEmpty(void);
void OS_RestoreInterrupts(s32);
void CARDi_SetCardDma(void);
s32 OS_DisableInterrupts(void);

/* Library function: tries to read the game card by DMA. */
s32 CARDi_TryReadCardDma(u8 *arg0) {
    u8 *g;
    s32 r8;
    s32 r7;
    s32 r6;
    s32 r5;
    s32 r4;
    s32 r3;
    s32 r2;
    s32 r1;
    s32 r0;
    g  = (u8 *) &gCardCommon;
    r1 = r5 = r6 = r7 = 0;
    r4                = *(s32 *) (g + 0x1c);
    if ((r4 & 3) == 0 && (u32) * (s32 *) (g + 0x24) <= 3) {
        r1 = 1;
    }
    if (r1 != 0) {
        r8 = *(s32 *) (g + 0x20);
        r0 = OS_GetDTCMAddress();
        r2 = r4 + r8;
        r3 = 1;
        r1 = 0;
        if ((u32) r2 > (u32) &Mem_UncompressEscapeLz) {
            if ((u32) r4 < 0x2000000) {
                r1 = r3;
            }
        }
        if (r1 == 0) {
            if ((u32) r0 >= (u32) r2 || (u32) (r0 + 0x4000) <= (u32) r4) {
                r3 = 0;
            }
        }
        if (r3 == 0) {
            r5 = 1;
        }
    }
    if (r5 != 0) {
        r2 = *(s32 *) (g + 0x18) | *(s32 *) (g + 0x20);
        r1 = r2;
        if ((r1 & 0x1ff) == 0) {
            r6 = 1;
        }
    }
    if (r6 != 0) {
        r0 = *(s32 *) (g + 0x20);
        if (r0 != 0) {
            r7 = 1;
        }
    }
    r0                  = *(volatile s32 *) 0x027ffe60;
    r0                  = (r0 & ~HW_OAM) | 0xa1000000;
    *(s32 *) (arg0 + 4) = r0;
    if (r7 != 0) {
        r4 = OS_DisableInterrupts();
        DC_StoreRange(*(s32 *) (g + 0x1c), *(s32 *) (g + 0x20));
        DC_InvalidateRange(*(s32 *) (g + 0x1c), *(s32 *) (g + 0x20));
        IC_InvalidateRange(*(s32 *) (g + 0x1c), *(s32 *) (g + 0x20));
        OS_SetIrqFunction(0x80000, (void *) &CARDi_OnReadCard);
        OS_ResetRequestIrqMask(0x80000);
        OS_EnableIrqMask(0x80000);
        DC_WaitWriteBufferEmpty();
        OS_RestoreInterrupts(r4);
        CARDi_SetCardDma();
    }
    return r7;
}
