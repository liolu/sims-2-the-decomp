/* compiler: 1.2/sp2p3 -O4,s */
#include "classes.h"
#include "m2c.h"

M2C_UNK Palette_StopAnimation(s32);
M2C_UNK RomBin_Unload(s32);
M2C_UNK Mem_Delete(s32);

/* Closes the Relations tab: destroys portraits, arrows, frame and secret button, stops the palette animation and
 * frees file 0x1C1B. */
void GPMenu_CTabRelations_Close(GPMenu_CTabRelations *self) {
    s32 anim;
    s32 index;
    void **portrait;
    void **child1;
    void **child2;
    void **child3;
    void **child4;

    index = 0;
    do {
        portrait = M2C_FIELD(((u8 *) self + (index * 4)), void ***, 0x8C);
        if (portrait != NULL) {
            M2C_FIELD(*portrait, M2C_UNK(**)(), 4)(portrait);
        }
        index += 1;
    } while (index < 4);
    child1 = (void **) self->leftArrow;
    if (child1 != NULL) {
        M2C_FIELD(*child1, M2C_UNK(**)(), 4)(child1);
    }
    child2 = (void **) self->rightArrow;
    if (child2 != NULL) {
        M2C_FIELD(*child2, M2C_UNK(**)(), 4)(child2);
    }
    child3 = (void **) self->selectionFrame;
    if (child3 != NULL) {
        M2C_FIELD(*child3, M2C_UNK(**)(), 4)(child3);
    }
    child4 = (void **) self->secretButton;
    if (child4 != NULL) {
        M2C_FIELD(*child4, M2C_UNK(**)(), 4)(child4);
    }
    anim = self->paletteAnim;
    if (anim != 0) {
        Palette_StopAnimation(anim);
        Mem_Delete(anim);
    }
    RomBin_Unload(0x1C1B);
}
