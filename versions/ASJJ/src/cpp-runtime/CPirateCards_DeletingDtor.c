/* compiler: 1.2/sp2p3 */
#include "m2c.h"
extern M2C_UNK CPirateCards_vtable;
extern M2C_UNK CMenu_vtable;
extern s32 gPirateCards;
M2C_UNK CListManager_Dtor(void *);
M2C_UNK Mem_Delete(M2C_UNK **);

/* Destroys the pirate card game (three card lists, gPirateCards pointer) and frees its memory. */
M2C_UNK **CPirateCards_DeletingDtor(M2C_UNK **self) {
    *self        = &CPirateCards_vtable;
    gPirateCards = 0;
    CListManager_Dtor((u8 *) self + 0x8C);
    CListManager_Dtor((u8 *) self + 0x58);
    CListManager_Dtor((u8 *) self + 0x24);
    *self = &CMenu_vtable;
    Mem_Delete(self);
    return self;
}
