/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

/* Unhooks the node node from the list self and returns it to the free node reserve. */
void CListManager_UnlinkNode(CListManager *self, void *node) {
    void *temp_r2;
    void *temp_r3;
    void *temp_r3_2;

    if (node == NULL) {
        return;
    }
    temp_r3 = M2C_FIELD(node, void **, 8);
    if (temp_r3 != NULL) {
        M2C_FIELD(temp_r3, void **, 4) = (void *) M2C_FIELD(node, void **, 4);
    }
    temp_r3_2 = M2C_FIELD(node, void **, 4);
    if (temp_r3_2 != NULL) {
        M2C_FIELD(temp_r3_2, void **, 8) = (void *) M2C_FIELD(node, void **, 8);
    }
    if (node == (void *) self->head) {
        M2C_FIELD(((void *) self), void **, 4) = (void *) M2C_FIELD(node, void **, 4);
    }
    if (node == (void *) self->tail) {
        M2C_FIELD(((void *) self), void **, 8) = (void *) M2C_FIELD(node, void **, 8);
    }
    temp_r2 = self->unk_24;
    if (temp_r2 != NULL) {
        M2C_FIELD(temp_r2, void **, 4) = node;
        M2C_FIELD(node, void **, 8)    = (void *) self->unk_24;
        self->unk_24                   = node;
    } else {
        self->unk_20 = node;
        self->unk_24 = (void *) self->unk_20;
    }
    M2C_FIELD(node, s32 *, 0)   = 0;
    M2C_FIELD(node, void **, 4) = NULL;
}
