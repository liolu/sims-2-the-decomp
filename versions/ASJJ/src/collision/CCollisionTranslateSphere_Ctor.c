/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 CCollisionTranslateGeneric_vtable;
extern u8 CCollisionTranslateSphere_vtable;

/* Constructor of a sphere collision shape: vtable, center (+4) and radius (+0x18) set to zero. */
void CCollisionTranslateSphere_Ctor(void *self) {
    volatile s32 sp[6];
    u8 *p = (u8 *) self;
    s32 t;

    *(u8 **) p        = &CCollisionTranslateGeneric_vtable;
    *(s32 *) (p + 4)  = 0;
    *(s32 *) (p + 8)  = 0;
    *(s32 *) (p + 12) = 0;
    p[16]             = 1;
    p[17]             = 0;
    p[18]             = 0;
    *(s32 *) (p + 20) = 0;
    sp[2]             = 0;
    sp[1]             = 0;
    sp[0]             = 0;
    sp[3]             = 0;
    *(s32 *) (p + 4)  = 0;
    t                 = sp[1];
    sp[4]             = t;
    *(s32 *) (p + 8)  = t;
    t                 = sp[2];
    sp[5]             = t;
    *(s32 *) (p + 12) = t;
    *(u8 **) p        = &CCollisionTranslateSphere_vtable;
    *(s32 *) (p + 24) = 0;
    *(s32 *) (p + 28) = 0;
    *(s32 *) (p + 32) = 0;
}
