/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK strlen();
void Keyboard_Dtor(void *a);
void SpriteGroup_Dtor(void *a, void *b);
void Mem_Delete(void *a);
extern u8 CCreateASim_Name_vtable;
extern u8 CCreateASimMenu_vtable;
extern u8 gState;

/* Deleting destructor of the name page: copies the typed name to State+0x53 if it is not empty, then frees
 * keyboard, sprites and memory. */
void *CCreateASim_Name_DeletingDtor(u8 *self) {
    u8 *temp_r5;
    u8 *typedName;
    s32 i;

    temp_r5            = self;
    typedName          = self + 0x70;
    *(void **) temp_r5 = (void *) &CCreateASim_Name_vtable;
    if (strlen(typedName) != 0) {
        for (i = 0; i < 0x10; i++) {
            *(s8 *) (*(u8 **) &gState + i + 0x53) = *(s8 *) (typedName + i);
        }
    }
    Keyboard_Dtor(temp_r5 + 0x14);
    *(void **) temp_r5 = (void *) &CCreateASimMenu_vtable;
    SpriteGroup_Dtor(temp_r5 + 8, (void *) &CCreateASimMenu_vtable);
    Mem_Delete(temp_r5);
    return temp_r5;
}
