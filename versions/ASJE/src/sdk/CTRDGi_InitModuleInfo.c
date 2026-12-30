/* compiler: 1.2/sp2p3 -pragma "opt_common_subs off" */
#include "m2c.h"
#include "nds_regs.h"

typedef struct {
    u16 f0;
    u16 f2;
} Lock;

typedef struct {
    u16 f0;
    u8 f2[3];
    u8 pad5;
    u16 f6;
    u32 f8;
} Hdr;

typedef struct {
    u8 pad0[0x80];
    u8 f80[0x2C];
    u32 fac;
    u16 fb0;
    u8 pad_b2[3];
    u8 fb5[3];
    u8 pad_b8[6];
    u16 fbe;
} RomHdr;

extern s32 data_021493e4;
extern Lock data_021493e0;
extern u8 data_02149400[];
extern u8 data_02149404[];

s32 OS_SetIrqMask(s32);
void CTRDGi_LockByProcessor(u16, void *);
void CTRDGi_ChangeLatestAccessCycle(void *);
void DC_InvalidateRange(void *, u32);
void MI_DmaCopy16(u32, const void *, void *, u32);
void CTRDGi_RestoreAccessCycle(void *);
void CTRDGi_UnlockByProcessor(u16, void *);
void MIi_CpuCopy32(u32, void *, u32);
void DC_FlushAll(void);
void CTRDGi_SendtoPxi(u32);
void WaitByLoop(s32);

static inline RomHdr *Rom(void) {
    return (RomHdr *) (u32) data_02149400;
}

static inline Hdr *Hw(void) {
    return (Hdr *) 0x027FFC30;
}

static inline u16 SetIme(u16 v) {
    u16 prev                     = *(volatile u16 *) 0x04000208;
    *(volatile u16 *) 0x04000208 = v;
    return prev;
}

/* Library function: reads the information of the inserted cartridge. */
void CTRDGi_InitModuleInfo(void) {
    s32 mask;
    u16 ime;
    s32 bit;
    s32 i;
    u32 lockInfo[2];
    u8 buf[12];

    if (data_021493e4 != 0) {
        return;
    }
    data_021493e4 = 1;
    if (!(*(volatile u16 *) 0x04000300 & 1)) {
        return;
    }
    mask = OS_SetIrqMask(0x40000);
    ime  = SetIme(1);
    CTRDGi_LockByProcessor(data_021493e0.f2, lockInfo);
    bit = (*(volatile u16 *) REG_EXMEMCNT & 0x8000) >> 15;
    CTRDGi_ChangeLatestAccessCycle(buf);
    *(volatile u16 *) REG_EXMEMCNT &= ~0x8000;
    DC_InvalidateRange(Rom()->f80, 0x40);
    MI_DmaCopy16(1, (void *) 0x08000080, Rom()->f80, 0x40);
    *(volatile u16 *) REG_EXMEMCNT = (*(volatile u16 *) REG_EXMEMCNT & ~0x8000) | (bit << 15);
    CTRDGi_RestoreAccessCycle(buf);
    CTRDGi_UnlockByProcessor(data_021493e0.f2, lockInfo);
    {
        RomHdr *rom = (RomHdr *) data_02149400;
        Hw()->f0    = rom->fbe;
        for (i = 0; i < 3; i++) {
            Hw()->f2[i] = rom->fb5[i];
        }
        Hw()->f6 = rom->fb0;
        Hw()->f8 = rom->fac;
    }
    MIi_CpuCopy32(0xFFFF0020, data_02149404, 0x9C);
    DC_FlushAll();
    CTRDGi_SendtoPxi(((u32) Rom() - 0x02000000) >> 5 << 6 | 1);
    while (data_021493e0.f0 != 1) {
        WaitByLoop(1);
    }
    SetIme(ime);
    OS_SetIrqMask(mask);
}
