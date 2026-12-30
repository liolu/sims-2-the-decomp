/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"
extern void CActorSprite_BaseDtor(void *);
extern u8 IActorStylus_vtable;

/* Base destructor of IActorStylus: frees the shared touch area (+0x74) if it has no user left, then the sprite. */
void *IActorStylus_BaseDtor(IActorStylus *self) {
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
