/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

void CActorSprite_Update(u8 *);

/* Updates a Moogoo Monkey icon: calls the icon's own function if +0x78 is set, then CActorSprite_Update. */
void CMooGooActor_Update(CMooGooActor *self) {
    void (*fn)(u8 *) = *(void (**)(u8 *))((u8 *) &self->pos.x);
    if (fn != 0) {
        fn(((u8 *) self));
    }
    CActorSprite_Update(((u8 *) self));
}
