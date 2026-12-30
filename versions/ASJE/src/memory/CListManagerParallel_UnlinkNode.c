/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

void *CListManagerParallel_GetEndNode(void *, void *, M2C_UNK);

/* Unhooks the node node from its four links, updates the parallel chain and returns it to the reserve. */
void CListManagerParallel_UnlinkNode(CListManagerParallel *self, ParallelNode *node) {
    ParallelNode *endNode;
    ParallelNode *temp_r0_2;
    ParallelNode *temp_r0_3;
    ParallelNode *temp_r0_4;
    ParallelNode *temp_r0_5;
    ParallelNode *temp_r0_6;
    ParallelNode *temp_r1;
    ParallelNode *temp_r1_2;
    ParallelNode *replacement;

    if (node == NULL) {
        return;
    }
    temp_r1 = node->nextParallel;
    if (temp_r1 != NULL) {
        replacement           = temp_r1;
        temp_r1->prevParallel = (void *) node->prevParallel;
        temp_r1->prev         = (void *) node->prev;
        if (node->next != NULL) {
            endNode          = CListManagerParallel_GetEndNode(self, temp_r1, 1);
            endNode->next    = (void *) node->next;
            node->next->prev = endNode;
            node->next       = NULL;
        }
    } else {
        replacement = node->prevParallel;
        if (replacement != NULL) {
            replacement->nextParallel = temp_r1;
        } else {
            temp_r1_2 = node->next;
            if (temp_r1_2 != NULL) {
                replacement     = temp_r1_2;
                temp_r1_2->prev = (void *) node->prev;
            } else {
                replacement = node->prev;
                if (replacement != NULL) {
                    replacement->next = temp_r1_2;
                } else {
                    replacement = NULL;
                }
            }
        }
    }
    if (replacement == NULL) {
        M2C_FIELD(((void *) self), void **, 8) = NULL;
        M2C_FIELD(((void *) self), void **, 4) = (void *) M2C_FIELD(((void *) self), void **, 8);
    } else {
        temp_r0_2 = node->next;
        if ((temp_r0_2 != NULL) && (temp_r0_2 != replacement)) {
            temp_r0_2->prev = replacement;
        }
        temp_r0_3 = node->prev;
        if ((temp_r0_3 != NULL) && (temp_r0_3 != replacement)) {
            temp_r0_3->next = replacement;
        }
        temp_r0_4 = node->nextParallel;
        if ((temp_r0_4 != NULL) && (temp_r0_4 != replacement)) {
            temp_r0_4->prevParallel = replacement;
        }
        temp_r0_5 = node->prevParallel;
        if ((temp_r0_5 != NULL) && (temp_r0_5 != replacement)) {
            temp_r0_5->nextParallel = replacement;
        }
        if (node == (void *) self->head) {
            M2C_FIELD(((void *) self), void **, 4) = ((void *) replacement);
        }
        if (node == (void *) self->tail) {
            M2C_FIELD(((void *) self), void **, 8) = ((void *) replacement);
        }
    }
    temp_r0_6 = self->freeTail;
    if (temp_r0_6 != NULL) {
        temp_r0_6->next = node;
        node->prev      = (void *) self->freeTail;
        self->freeTail  = node;
    } else {
        self->freeHead = node;
        self->freeTail = (void *) self->freeHead;
    }
    node->value        = 0;
    node->next         = NULL;
    node->nextParallel = NULL;
    node->prevParallel = NULL;
}
