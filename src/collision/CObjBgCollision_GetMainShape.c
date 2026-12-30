#include "m2c.h"

typedef struct Func0200B8ACObj {
    u8 unk_00[0xC];
    s32 unk_0C;
} Func0200B8ACObj;

/* Returns the actor's main collision shape, stored at +0xC. */
s32 CObjBgCollision_GetMainShape(void *self) {
    return ((Func0200B8ACObj *) self)->unk_0C;
}
