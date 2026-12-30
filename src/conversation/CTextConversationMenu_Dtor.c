#include "m2c.h"

extern M2C_UNK CMenu_vtable;
extern M2C_UNK CTextConversationMenu_vtable;

/* Complete destructor of the conversation menu: only resets the vtables, without freeing the memory. */
void CTextConversationMenu_Dtor(M2C_UNK **self) {
    *(M2C_UNK *volatile *) self = &CTextConversationMenu_vtable;
    *(M2C_UNK *volatile *) self = &CMenu_vtable;
}
