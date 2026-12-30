/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct ValueManager {
    void *vtable;
    char **names;
    s32 *values;
} ValueManager;

/* Returns the collision shape number id of the object self (array of pointers at +8). */
s32 CObjBgCollision_GetShape(ValueManager *self, s32 id) {
    return self->values[id];
}
