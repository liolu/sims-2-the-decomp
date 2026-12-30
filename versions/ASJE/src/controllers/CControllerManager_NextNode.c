/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Node {
    struct Node *a;
    struct Node *b;
    struct Node *c8;
    struct Node *c;
} Node;

Node *CControllerManager_ClimbToNext(void *t, Node *root, Node *n);

/* Returns the next node of the controller tree during a full walk: child, sibling, then climbing back up the
 * parents. Returns 0 at the end. */
Node *CControllerManager_NextNode(void *t, Node *root, Node *node, s32 parentFilter) {
    s32 climbed = 0;
    Node *nextNode;

    if (node == 0) {
        return node;
    }
    if (node->c == 0 && node->b == 0) {
        node    = CControllerManager_ClimbToNext(t, root, node);
        climbed = 1;
        if (node == 0) {
            return node;
        }
    }
    if (climbed) {
        nextNode = node->c;
    } else {
        nextNode = node->b;
        if (nextNode == 0) {
            nextNode = node->c;
        }
    }
    if (parentFilter != 0 && (s32) nextNode->a->c != parentFilter) {
        return CControllerManager_NextNode(t, root, nextNode, parentFilter);
    }
    return nextNode;
}
