/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern M2C_UNK CTextConversationMenu_vtable;
extern M2C_UNK CMenu_vtable;

/* Complete destructor of the conversation menu: only resets the vtables, without freeing the memory. */
void CTextConversationMenu_Dtor(M2C_UNK **self) {
    *self = &CTextConversationMenu_vtable;
    *self = &CMenu_vtable;
}
