/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Node {
    void *data;
    struct Node *prev;
    struct Node *next;
    struct Node *child;
    struct Node *parent;
} Node;

Node *ListNode_GetNext(Node *n);
Node *ListNode_GetParent(Node *n);
Node *ListNode_GetChild(Node *n);
Node *CControllerManager_ClimbToNext(void *t, Node *root, Node *n);

static inline Node *Next2(void *t, Node *root, Node *n) {
    Node *r;

    if (n == root || n == 0) {
        return 0;
    }
    r = ListNode_GetNext(n);
    if (r == 0) {
        r = CControllerManager_ClimbToNext(t, root, ListNode_GetParent(n));
    } else if (ListNode_GetChild(r) == 0) {
        r = CControllerManager_ClimbToNext(t, root, r);
    }
    return r;
}

static inline Node *Next1(void *t, Node *root, Node *n) {
    Node *r;

    if (n == root || n == 0) {
        return 0;
    }
    r = n->next;
    if (r == 0) {
        r = Next2(t, root, n->parent);
    } else if (r->child == 0) {
        r = Next2(t, root, r);
    }
    return r;
}

/* Climbs a node's parents recursively to the next node not yet visited; returns 0 once the root is reached. */
Node *CControllerManager_ClimbToNext(void *tree, Node *root, Node *n) {
    Node *r;

    if (n == root || n == 0) {
        return 0;
    }
    r = n->next;
    if (r == 0) {
        return Next1(tree, root, n->parent);
    }
    if (r->child == 0) {
        return Next1(tree, root, r);
    }
    return r;
}
