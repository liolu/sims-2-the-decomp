/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

void CControllerManager_PurgeFrom(u8 *, s32, s32);

/* Removes and destroys every controller marked for death in the whole tree, starting at the head (+4). */
void CControllerManager_PurgeKilled(CControllerManager *self) {
    s32 head = (s32) self->headNode;
    if (head != 0) {
        CControllerManager_PurgeFrom(((u8 *) self), head, head);
    }
}
