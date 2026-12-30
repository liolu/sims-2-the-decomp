/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 CCollisionTranslateGeneric_vtable;
extern u8 CCollisionTranslateCylinder_vtable;

/* Constructor of a cylinder collision shape: vtable, center (+4) and dimensions set to zero. */
void CCollisionTranslateCylinder_Ctor(void *self) {
    volatile s32 sp[6];
    u8 *bytes = (u8 *) self;
    s32 t;

    *(u8 **) bytes        = &CCollisionTranslateGeneric_vtable;
    *(s32 *) (bytes + 4)  = 0;
    *(s32 *) (bytes + 8)  = 0;
    *(s32 *) (bytes + 12) = 0;
    bytes[16]             = 1;
    bytes[17]             = 0;
    bytes[18]             = 0;
    *(s32 *) (bytes + 20) = 0;
    sp[2]                 = 0;
    sp[1]                 = 0;
    sp[0]                 = 0;
    sp[3]                 = 0;
    *(s32 *) (bytes + 4)  = 0;
    t                     = sp[1];
    sp[4]                 = t;
    *(s32 *) (bytes + 8)  = t;
    t                     = sp[2];
    sp[5]                 = t;
    *(s32 *) (bytes + 12) = t;
    *(u8 **) bytes        = &CCollisionTranslateCylinder_vtable;
    *(s32 *) (bytes + 24) = 0;
    *(s32 *) (bytes + 28) = 0;
    *(s32 *) (bytes + 32) = 0;
}
