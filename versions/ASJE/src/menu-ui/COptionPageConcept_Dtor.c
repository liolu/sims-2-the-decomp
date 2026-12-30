/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

extern M2C_UNK COptionPageConcept_vtable;
extern M2C_UNK IOptionPage_vtable;

/* Destructor of the options concept art page: destroys the title text actor (+8) without freeing the object. */
void *COptionPageConcept_Dtor(COptionPageConcept *self) {
    void **title;

    self->vtable = &COptionPageConcept_vtable;
    self->vtable = &IOptionPage_vtable;
    title        = (void **) self->titleActor;
    if (title != NULL) {
        M2C_FIELD(*title, M2C_UNK(**)(), 4)(title);
    }
    return self;
}
