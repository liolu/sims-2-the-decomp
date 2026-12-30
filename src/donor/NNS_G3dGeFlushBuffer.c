/* compiler: 1.2/sp2p3 -O4,p -lang c99 -inline on,noauto */
#include "nds_regs.h"
/* func_02077a28 from projets/nintendogs-dachshund/src/donor/func_02077a28.c (same code in another game of this workspace),
 * reused by tools/donor_match.py */
typedef unsigned long u32;
typedef volatile u32 vu32;
typedef vu32 REGType32v;
extern void MIi_CpuSend32(const void *srcp, volatile void *destp, u32 size);
static inline void MI_CpuSend32(const void *src, volatile void *dest, u32 size) {
    ((void) 0);
    ((void) 0);
    ((void) 0);

    MIi_CpuSend32(src, dest, size);
}
typedef struct NNSG3dGeBuffer_ {
    u32 idx;
    u32 data[192];
} NNSG3dGeBuffer;
extern void NNS_G3dGeWaitSendDL(void);
extern void NNS_G3dGeFlushBuffer(void);
extern volatile int data_02145f18;
extern NNSG3dGeBuffer *data_02145f14;
static inline void sendNB(const void *src, void *dst, u32 szByte) {
    MI_CpuSend32(src, dst, szByte);
}

/* Library function: sends the geometry buffer to the 3D engine. */
void NNS_G3dGeFlushBuffer(void) {
    if (data_02145f18) {
        NNS_G3dGeWaitSendDL();
    }

    if (data_02145f14 && data_02145f14->idx > 0) {
        sendNB(&data_02145f14->data[0], (void *) &(*(REGType32v *) (REG_DISPCNT + 0x400)), data_02145f14->idx << 2);
        data_02145f14->idx = 0;
    }
}
extern void NNS_G3dGeWaitSendDL(void);
