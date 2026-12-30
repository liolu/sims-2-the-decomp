/* compiler: 1.2/sp2p3 */
#include "m2c.h"
M2C_UNK CListManager_Dtor(void *);
extern M2C_UNK CPirateCards_vtable;
extern M2C_UNK CMenu_vtable;
extern s32 gPirateCards;

/* Destroys the pirate card game without freeing the object: lists at +0x24, +0x58, +0x8C and the global pointer
 * gPirateCards. */
M2C_UNK **CPirateCards_Dtor(M2C_UNK **self) {
    *self        = &CPirateCards_vtable;
    gPirateCards = 0;
    CListManager_Dtor((u8 *) self + 0x8C);
    CListManager_Dtor((u8 *) self + 0x58);
    CListManager_Dtor((u8 *) self + 0x24);
    *self = &CMenu_vtable;
    return self;
}
