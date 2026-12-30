/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u8 found;
    u8 val;
    u16 pad;
} S;
typedef struct {
    u8 pad[0x15];
    u8 val;
} N;

N *CControllerManager_FindByType(void *a, u32 b, void *c);

/* Returns two bytes for controller type b: present in the tree, then active (+0x15). */
S CControllerManager_GetControllerStatus(void *self, u32 b, void *parent) {
    S status;
    N *controller;
    status.found = 0;
    status.val   = 0;
    controller   = CControllerManager_FindByType(self, b, parent);
    if (controller != 0) {
        status.val   = controller->val;
        status.found = 1;
    }
    return status;
}
