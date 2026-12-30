/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func02042be4Value {
    u8 unk_00[4];
    s32 unk_04;
} Func02042be4Value;

typedef struct Func02042be4Node {
    u8 unk_00[0x10];
    Func02042be4Value *unk_10;
} Func02042be4Node;

M2C_UNK RomBin_TreeFind(void **, M2C_UNK, s16 *);

/* Returns the free value (+4) attached to file fileId of rom.bin cache arg0. */
s32 RomBin_GetCacheUserValue(M2C_UNK arg0, s16 fileId) {
    void *sp4;
    s16 sp0;

    sp0 = fileId;
    RomBin_TreeFind(&sp4, arg0, &sp0);
    return ((Func02042be4Node *) sp4)->unk_10->unk_04;
}
