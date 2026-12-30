/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func02043cc0Node {
    struct Func02043cc0Node *left;
    struct Func02043cc0Node *right;
    u32 parent;
} Func02043cc0Node;

/* Performs a right rotation around a node of the red-black tree of the rom.bin cache. */
void RomBin_TreeRotateRight(void *arg0, void **node) {
    Func02043cc0Node *x = arg0;
    Func02043cc0Node *y;
    Func02043cc0Node *c;
    Func02043cc0Node *p;

    y = x->left;
    if (*node == x) {
        *node = y;
    }
    x->left = y->right;
    c       = y->right;
    if (c != NULL) {
        c->parent = (u32) x | (c->parent & 1);
    }
    y->parent = (x->parent & ~1) | (y->parent & 1);
    p         = (Func02043cc0Node *) (x->parent & ~1);
    if (x == p->left) {
        p->left = y;
    } else {
        p->right = y;
    }
    y->right  = x;
    x->parent = (u32) y | (x->parent & 1);
}
