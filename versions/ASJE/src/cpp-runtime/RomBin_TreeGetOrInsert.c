/* compiler: 1.2/sp2p3 */
#include "m2c.h"
typedef struct Node {
    u8 pad[0xc];
    u16 key;
} Node;
typedef struct KV {
    u16 key;
    s32 val;
} KV;
s32 RomBin_TreeFindInsertPosition(void *, u16 *, Node **, u8 *, u8 *);
u8 *RomBin_TreeInsertNode(void *, s32, u8, u8, KV *);
extern s32 data_02131624;

/* Operator [] of the std::map of the rom.bin cache: returns the entry of the requested id, created empty if
 * missing. */
u8 *RomBin_TreeGetOrInsert(void *m, u16 *key) {
    u8 b4;
    u8 b5;
    Node *node;
    KV kv;
    s32 r = RomBin_TreeFindInsertPosition(m, key, &node, &b4, &b5);
    if (node == NULL || node->key < *key) {
        kv.key = *key;
        kv.val = data_02131624;
        return RomBin_TreeInsertNode(m, r, b4, b5, &kv) + 0xc;
    }
    return (u8 *) node + 0xc;
}
