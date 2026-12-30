/* compiler: 1.2/sp2p3 */
#include "m2c.h"
typedef struct Node {
    struct Node *left, *right;
    u32 parent;
} Node;

static inline Node *Parent(Node *n) {
    return (Node *) (n->parent & ~1);
}

extern void RomBin_TreeRotateLeft(Node *, void **), RomBin_TreeRotateRight(Node *, void **);

static inline int Red(Node *n) {
    return (n->parent & 1) ? 1 : 0;
}

static inline void Black(Node *n) {
    n->parent &= ~1;
}

static inline void Paint(Node *n) {
    n->parent |= 1;
}

/* Rebalances the red-black tree of the rom.bin cache after a node is inserted. */
void RomBin_TreeInsertRebalance(Node *n, void *volatile root) {
    Paint(n);
    while (n != root && Red(Parent(n)) == 1) {
        Node *p = Parent(n), *g = Parent(p);
        if (p == g->left) {
            Node *u = (Node *) g->right;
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
            Node *u = (Node *) g->left;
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
    Black((Node *) root);
}
