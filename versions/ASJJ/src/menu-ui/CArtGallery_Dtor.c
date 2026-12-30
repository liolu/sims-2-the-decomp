/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK IVBlankProcess_BaseDtor(void *);
extern M2C_UNK CMenu_vtable;
extern M2C_UNK CArtGallery_vtable;
extern M2C_UNK data_0213487c;

/* Destructor of the CArtGallery painting screen: destroys its IVBlankProcess part (+0x24) without freeing the
 * memory. */
void *CArtGallery_Dtor(CArtGallery *gallery) {
    gallery->vtable       = &CArtGallery_vtable;
    gallery->vblankVtable = &data_0213487c;
    IVBlankProcess_BaseDtor((u8 *) &gallery->vblankVtable);
    gallery->vtable = &CMenu_vtable;
    return gallery;
}
