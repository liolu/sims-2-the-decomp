/* compiler: 1.2/sp2p3 -pragma "opt_propagation off" */
#include "m2c.h"

typedef struct Node {
    u8 pad0[0xc];
    struct Node *parent;
    u8 pad10[2];
    u8 flags;
} Node;

typedef struct {
    u8 pad0[4];
    Node **head;
} Tree;

Node **CControllerManager_NextNode(Tree *t, Node **b, Node **it, Node *p);
Node *ListNode_GetData(Node **it);
void CController_AddFlags(Node *n, s32 v);
void CControllerManager_KillChildren(Tree *t, Node *parent);

/* Marks for death (+0x12 bit 0) every controller descending from controller parent, without touching that one. */
void CControllerManager_KillChildren(Tree *tree, Node *parent) {
    Node **i1;
    Node *n1;
    Node **b1;
    Node **i2;
    Node *n2;
    Node **b2;
    Node **i3;
    Node *n3;
    Node **b3;
    Node **i4;
    Node *n4;
    Node **x4;
    Node **b4;
    Node **nx;

    b1 = tree->head;
    i1 = b1;
    if (i1 == NULL) {
        return;
    }
    do {
        nx = CControllerManager_NextNode(tree, b1, i1, parent);
        n1 = *i1;
        i1 = nx;
        if (n1->parent == parent) {
            n1->flags |= 1;
            b2 = tree->head;
            i2 = b2;
            if (i2 != NULL) {
                do {
                    nx = CControllerManager_NextNode(tree, b2, i2, n1);
                    n2 = *i2;
                    i2 = nx;
                    if (n2->parent == n1) {
                        n2->flags |= 1;
                        b3 = tree->head;
                        i3 = b3;
                        if (i3 != NULL) {
                            do {
                                nx = CControllerManager_NextNode(tree, b3, i3, n2);
                                n3 = *i3;
                                i3 = nx;
                                if (n3->parent == n2) {
                                    n3->flags |= 1;
                                    b4 = tree->head;
                                    i4 = b4;
                                    if (i4 != NULL) {
                                        do {
                                            x4 = CControllerManager_NextNode(tree, b4, i4, n3);
                                            n4 = ListNode_GetData(i4);
                                            if (n4->parent == n3) {
                                                CController_AddFlags(n4, 1);
                                                CControllerManager_KillChildren(tree, n4);
                                            }
                                            i4 = x4;
                                        } while (x4 != NULL);
                                    }
                                }
                            } while (i3 != NULL);
                        }
                    }
                } while (i2 != NULL);
            }
        }
    } while (i1 != NULL);
}
