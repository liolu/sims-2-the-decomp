/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK CARD_UnlockRom(u16);
M2C_UNK CARD_LockRom(u16);
extern s32 data_02147f5c;

/* Library function (cartridge files): ROM archive procedure: locks and unlocks the cartridge. */
s32 FSi_RomArchiveProc(s32 file, s32 command) {
    switch (command) {                                 /* irregular */
        case 9:
            CARD_LockRom((u16) data_02147f5c);
            return 0;
        case 10:
            CARD_UnlockRom((u16) data_02147f5c);
            return 0;
        case 1:
            return 4;
        default:
            return 8;
    }
}
