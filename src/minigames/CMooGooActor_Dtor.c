/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK CActorSprite_BaseDtor();
extern M2C_UNK CMooGooActor_vtable;

/* Complete destructor of a Moogoo Monkey icon (card, monkey or fruit): calls the CActorSprite base destructor. */
M2C_UNK **CMooGooActor_Dtor(M2C_UNK **self) {
    *self = &CMooGooActor_vtable;
    CActorSprite_BaseDtor();
    return self;
}
