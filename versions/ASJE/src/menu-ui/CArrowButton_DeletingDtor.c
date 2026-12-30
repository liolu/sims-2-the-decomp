/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK Mem_Delete(M2C_UNK **);
M2C_UNK IActorStylus_BaseDtor();
extern M2C_UNK CArrowButton_vtable;

/* Destructor of a palette change arrow of the painting screen, then frees its memory. */
M2C_UNK **CArrowButton_DeletingDtor(M2C_UNK **button) {
    *button = &CArrowButton_vtable;
    IActorStylus_BaseDtor();
    Mem_Delete(button);
    return button;
}
