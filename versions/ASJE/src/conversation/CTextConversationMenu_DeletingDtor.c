/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK Mem_Delete();
extern M2C_UNK CTextConversationMenu_vtable;
extern M2C_UNK CMenu_vtable;

/* Deleting destructor of the conversation menu: resets the base vtable then frees the memory. */
M2C_UNK **CTextConversationMenu_DeletingDtor(M2C_UNK **self) {
    *self = &CTextConversationMenu_vtable;
    *self = &CMenu_vtable;
    Mem_Delete(self);
    return self;
}
