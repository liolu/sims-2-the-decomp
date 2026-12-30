/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"
extern void CActorSprite_BaseDtor(void *);
extern u8 IActorStylus_vtable;

/* Complete destructor of IActorStylus: frees the touch area and the sprite, without freeing the memory. */
void *IActorStylus_Dtor(IActorStylus *self) {
    u8 *region;
    self->vtable = &IActorStylus_vtable;
    region       = (u8 *) self->touchRegion;
    if (region != NULL) {
        *(s32 *) (region + 4) = *(s32 *) (region + 4) - 1;
        if (*(s32 *) (region + 4) == 0 && region != NULL) {
            (*(void (**)(void *))(*(u8 **) region + 4))(region);
        }
    }
    CActorSprite_BaseDtor(self);
    return self;
}
