/* compiler: 1.2/sp2p3 */
#include "m2c.h"
typedef struct Func02043a44Node {
    struct Func02043a44Node *left, *right;
    u32 parent;
} Func02043a44Node;

static inline Func02043a44Node *Parent(Func02043a44Node *n) {
    return (Func02043a44Node *) (n->parent & ~1);
}

extern void RomBin_TreeRotateLeft(Func02043a44Node *, void **), RomBin_TreeRotateRight(Func02043a44Node *, void **);

static inline int Red(Func02043a44Node *n) {
    return (n->parent & 1) ? 1 : 0;
}

static inline void Black(Func02043a44Node *n) {
    n->parent &= ~1;
}

static inline void Paint(Func02043a44Node *n) {
    n->parent |= 1;
}

/* Rebalances the red-black tree of the rom.bin cache after a node is inserted. */
void RomBin_TreeInsertRebalance(Func02043a44Node *n, void *root) {
    Paint(n);
    while (n != root && Red(Parent(n)) == 1) {
        Func02043a44Node *p = Parent(n), *g = Parent(p);
        if (p == g->left) {
            Func02043a44Node *u = (Func02043a44Node *) g->right;
            if (u && Red(u) == 1) {
                Black(p);
                Black(u);
                n = Parent(Parent(n));
                Paint(n);
            } else {
                if (n == p->right) {
                    n = p;
                    RomBin_TreeRotateLeft(n, (void **) &root);
                }
                Black(Parent(n));
                Paint(Parent(Parent(n)));
                RomBin_TreeRotateRight(Parent(Parent(n)), (void **) &root);
            }
        } else {
            Func02043a44Node *u = (Func02043a44Node *) g->left;
            if (u && Red(u) == 1) {
                Black(p);
                Black(u);
                n = Parent(Parent(n));
                Paint(n);
            } else {
                if (n == p->left) {
                    n = p;
                    RomBin_TreeRotateRight(n, (void **) &root);
                }
                Black(Parent(n));
                Paint(Parent(Parent(n)));
                RomBin_TreeRotateLeft(Parent(Parent(n)), (void **) &root);
            }
        }
    }
    Black(*(Func02043a44Node **) &root);
}
