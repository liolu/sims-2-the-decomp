/* compiler: 1.2/sp2p3 -inline auto,depth=5 */
#include "m2c.h"

typedef struct N {
    u8 p[0xc];
    struct N *parent;
} N;

/* Follows the parents (+0xC) of controller controller and returns true if controller ancestor is one of its
 * ancestors. */
s32 CControllerManager_IsDescendant(void *self, N *controller, N *ancestor) {
    if (controller == 0 || ancestor == 0 || (controller = controller->parent) == 0) {
        return 0;
    }
    if (controller == ancestor) {
        return 1;
    }
    return CControllerManager_IsDescendant(self, controller, ancestor);
}
