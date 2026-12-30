/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Func01FFAB80Obj {
    u8 unk_00[4];
    s32 unk_04;
} Func01FFAB80Obj;

s32 CControllerManager_NextNode(void *, s32, s32, s32);

/* Returns the node after node in the controller tree. If wrap is non-zero, wraps back to the head (+4) at the end. */
s32 CControllerManager_GetNext(void *self, s32 node, s32 wrap) {
    Func01FFAB80Obj *obj = self;
    s32 nextNode;
    nextNode = CControllerManager_NextNode(obj, obj->unk_04, node, 0);
    if (wrap == 0) {
        return nextNode;
    }
    if (nextNode == 0) {
        nextNode = obj->unk_04;
    }
    return nextNode;
}
