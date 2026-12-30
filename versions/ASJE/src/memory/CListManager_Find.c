/* Reconstructed from USA ARM9 at 0x0205d6a0 (48 bytes).
 * Names and types are inferred from the binary.
 */
#include "classes.h"
#include "m2c.h"

/* Returns the node holding the value value in the list self, or zero. */
void *CListManager_Find(CListManager *self, s32 value) {
    void *p     = (void *) self->head;
    void *found = NULL;

    if (p == NULL) {
        return found;
    }
    do {
        if (M2C_FIELD(p, s32 *, 0) == value) {
            found = p;
            break;
        }
        p = M2C_FIELD(p, void **, 4);
    } while (p != NULL);
    return found;
}
