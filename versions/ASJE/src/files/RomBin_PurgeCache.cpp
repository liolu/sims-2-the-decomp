/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Ent {
    s32 a;
    s32 b;
    s32 w;
} Ent;
typedef struct Nd {
    s32 p[4];
    Ent *e;
} Nd;

struct VO {
    virtual void f0();
    virtual void f1();
    virtual void f2(void *p);
    virtual void f3();
    virtual void f4(void *p);
};

extern "C" void RomBin_TreeNext(Nd **p);
extern "C" s32 CListManager_GetCount(void *p);
extern "C" s32 **CListManager_GetHead(void *p);
extern "C" void RomBin_TreeErase(void *a, void *b);
extern "C" void Mem_Free(s32 k);
extern "C" void Mem_Delete(void *p);

/* Frees the expired temporary files of cache arg0 (10-frame countdown); a non-zero purgeAll frees them all. */
extern "C" void RomBin_PurgeCache(u8 *arg0, s32 purgeAll) {
    Nd *node;
    Ent *entry;
    s32 temp_r2;
    s32 countdown;
    s32 **r4;
    s32 *r7;

    node = *(Nd **) (arg0 + 8);
    if ((u8 *) node == arg0 + 4) {
        goto end1;
    }
    do {
        entry   = node->e;
        temp_r2 = entry->w;
        if ((((u32) (temp_r2 << 8)) >> 31) == 0) {
            if (purgeAll == 0) {
                countdown = (s32) (((u32) (temp_r2 << 9)) >> 25);
                if (countdown != 0) {
                    countdown = countdown - 1;
                    entry->w  = (temp_r2 & ~0x7F0000) | ((countdown & 0x7F) << 16);
                    goto skip;
                }
            }
            ((VO *) (arg0 + 12))->f2(entry);
        }
    skip:
        RomBin_TreeNext(&node);
    } while ((u8 *) node != arg0 + 4);

end1:
    if (CListManager_GetCount(arg0 + 12) == 0) {
        return;
    }
    do {
        r4 = CListManager_GetHead(arg0 + 12);
        r7 = *r4;
        RomBin_TreeErase(arg0, (u8 *) r7 + 8);
        Mem_Free(*r7);
        Mem_Delete(r7);
        ((VO *) (arg0 + 12))->f4(r4);
    } while (CListManager_GetCount(arg0 + 12) != 0);
}
