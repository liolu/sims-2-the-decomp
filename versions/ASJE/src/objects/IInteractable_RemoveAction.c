/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u8 pad[8];
    s32 cnt;
    s32 cnt2;
    u8 buf[1];
} S;

/* Removes every occurrence of action action from the list (+0x10) and recomputes the action count (+8) and insert
 * position (+0xC). */
void IInteractable_RemoveAction(S *self, s32 action) {
    volatile s32 scratch;
    s32 i;
    s32 oldCount;
    oldCount  = self->cnt;
    i         = 0;
    self->cnt = 0;
    if (oldCount > 0) {
        do {
            if (action != self->buf[i]) {
                self->buf[self->cnt++] = self->buf[i];
            }
            i += 1;
        } while (i < oldCount);
    }
    self->cnt2 = self->cnt;
}
