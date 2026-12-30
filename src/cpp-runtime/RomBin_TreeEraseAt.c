/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK RomBin_TreeEraseRebalance(M2C_UNK *, s32);
M2C_UNK Mem_Delete(M2C_UNK *);

/* Removes from the rom.bin cache tree the node designated by an iterator and frees its memory. */
void RomBin_TreeEraseAt(void *arg0, M2C_UNK *volatile arg1, ...) {
    M2C_UNK *n;
    M2C_UNK *p;
    M2C_UNK *c;
    M2C_UNK **hp;
    s32 t;
    s32 q;

    n = arg1;
    if (n == *(M2C_UNK **) ((u8 *) arg0 + 8)) {
        p  = *(M2C_UNK **) ((u8 *) n + 4);
        hp = (M2C_UNK **) ((u8 *) arg0 + 8);
        if (p != NULL) {
            c = *(M2C_UNK **) p;
            if (c != NULL) {
                do {
                    p = c;
                    c = *(M2C_UNK **) c;
                } while (c != NULL);
            }
            arg1 = p;
        } else {
            q = *(s32 *) ((u8 *) n + 8) & ~1;
            if (n != *(M2C_UNK **) q) {
                do {
                    arg1 = (M2C_UNK *) q;
                    t    = q;
                    q    = *(s32 *) ((u8 *) t + 8) & ~1;
                } while (t != *(s32 *) q);
            }
            arg1 = (M2C_UNK *) q;
        }
        *hp = arg1;
    }
    RomBin_TreeEraseRebalance(n, *(s32 *) ((u8 *) arg0 + 4));
    Mem_Delete(n);
    *(s32 *) ((u8 *) arg0 + 0) = *(s32 *) ((u8 *) arg0 + 0) - 1;
}
