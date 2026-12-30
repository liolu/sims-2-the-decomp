#include "m2c.h"
#include "nds_regs.h"

typedef struct Func02107180Obj {
    /* 0x0 */ s32 unk_0;
    /* 0x4 */ s32 unk_4;
} Func02107180Obj;

/* Library function: sets the slowest GBA cartridge access timing. */
void CTRDGi_ChangeLatestAccessCycle(void *arg0) {
    Func02107180Obj *obj = arg0;

    obj->unk_0            = (s32) (*(u16 *) REG_EXMEMCNT & 0xC) >> 2;
    obj->unk_4            = (s32) (*(u16 *) REG_EXMEMCNT & 0x10) >> 4;
    *(u16 *) REG_EXMEMCNT = (*(u16 *) REG_EXMEMCNT & ~0xC) | 0xC;
    *(u16 *) REG_EXMEMCNT &= ~0x10;
}
