/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Node {
    void *data;
    struct Node *prev;
    struct Node *next;
    struct Node *child;
    struct Node *parent;
} Node;

Node *ListNode_GetPrev(Node *n);
Node *ListNode_GetChild(Node *n);
u16 CControllerManager_CountSubtree(void *t, Node *n);

static inline u16 Count2(void *t, Node *n) {
    u16 count = 0;

    if (n == 0) {
        return 0;
    }
    if (ListNode_GetPrev(n) != 0) {
        count += CControllerManager_CountSubtree(t, ListNode_GetPrev(n));
    }
    if (ListNode_GetChild(n) != 0) {
        count += CControllerManager_CountSubtree(t, ListNode_GetChild(n));
    }
    return count + 1;
}

static inline u16 Count1(void *t, Node *n) {
    u16 count = 0;

    if (n == 0) {
        return 0;
    }
    if (n->prev != 0) {
        count += Count2(t, n->prev);
    }
    if (n->child != 0) {
        count += Count2(t, n->child);
    }
    return count + 1;
}

/* Recursively counts the nodes of a controller tree branch from node n (links at +4 and +0xC) and returns the
 * total on 16 bits. */
u16 CControllerManager_CountSubtree(void *tree, Node *n) {
    u16 count = 0;

    if (n == 0) {
        return 0;
    }
    if (n->prev != 0) {
        count += Count1(tree, n->prev);
    }
    if (n->child != 0) {
        count += Count1(tree, n->child);
    }
    return count + 1;
}
