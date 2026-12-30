/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 CLegalMenu_vtable;
extern u8 CMenu_vtable;
void Mem_Delete(void *);

/* CLegalMenu legal notice screen destructor with deletion: restores the CMenu virtual table then frees the memory. */
u8 *CLegalMenu_DeletingDtor(u8 *menu) {
    *(void **) menu = (void *) &CLegalMenu_vtable;
    *(void **) menu = (void *) &CMenu_vtable;
    Mem_Delete(menu);
    return menu;
}
