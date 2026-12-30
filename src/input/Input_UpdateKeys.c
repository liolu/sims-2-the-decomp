/* compiler: 1.2/sp2p3 */
#include "m2c.h"
#include "nds_regs.h"

typedef struct Func020451e4Pad {
    u8 disabled;
    u8 unk_01;
    u16 cont;
    u16 old;
    u16 trg;
    u16 rel;
} Func020451e4Pad;

void Mem_Set(void *p, s32 v, s32 n);

/* Reads the buttons: held +2, previous +4, pressed +6, released +8; a non-zero byte +0 means disabled. */
void Input_UpdateKeys(Func020451e4Pad *pad) {
    u32 keys;
    if (pad->disabled) {
        Mem_Set(&pad->cont, 0, 8);
        return;
    }
    keys      = (*(volatile u16 *) REG_KEYINPUT | *(volatile u16 *) 0x027FFFA8) ^ 0x2FFF;
    pad->old  = pad->cont;
    pad->cont = keys & 0x2FFF;
    if ((pad->cont & 0x30) == 0x30) {
        pad->cont &= ~0x10;
    }
    if ((pad->cont & 0xC0) == 0xC0) {
        pad->cont &= ~0x80;
    }
    pad->trg = pad->cont & (pad->cont ^ pad->old);
    pad->rel = pad->old & (pad->cont ^ pad->old);
}
