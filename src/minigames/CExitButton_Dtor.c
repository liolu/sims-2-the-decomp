/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 CExitButton_vtable;
extern u8 CActorStylusPushbutton_vtable;
void IActorStylus_BaseDtor(void *);

/* Complete destructor of the Moogoo Monkey quit button: calls the IActorStylus base destructor without freeing the
 * memory. */
u8 *CExitButton_Dtor(u8 *self) {
    *(void **) self = (void *) &CExitButton_vtable;
    *(void **) self = (void *) &CActorStylusPushbutton_vtable;
    IActorStylus_BaseDtor(self);
    return self;
}
