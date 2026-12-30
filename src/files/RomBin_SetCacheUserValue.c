/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func02042C1CInner {
    u8 unk_00[0x4];
    s32 unk_04;
} Func02042C1CInner;

typedef struct Func02042C1CNode {
    u8 unk_00[0x10];
    Func02042C1CInner *unk_10;
} Func02042C1CNode;

M2C_UNK RomBin_TreeFind(Func02042C1CNode **, M2C_UNK, s16 *);

/* Attaches value value to file fileId of rom.bin cache arg0. */
void RomBin_SetCacheUserValue(M2C_UNK arg0, s16 fileId, s32 value) {
    Func02042C1CNode *sp4;
    s16 sp0;

    sp0 = fileId;
    RomBin_TreeFind(&sp4, arg0, &sp0);
    sp4->unk_10->unk_04 = value;
}
