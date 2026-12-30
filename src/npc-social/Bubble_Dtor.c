/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "m2c.h"

/* Destructor of a character's bubble (actor+0x214): deletes the image if active. */
void *Bubble_Dtor(Bubble *bubble) {
    void **model;

    if (((u32) (bubble->flags << 0x1F) >> 0x1F) == 1) {
        model = (void **) bubble->model;
        if (model != NULL) {
            if (model != NULL) {
                M2C_FIELD(*model, M2C_UNK(**)(), 4)(model);
            }
            bubble->model = NULL;
        }
        bubble->flags = (u16) (bubble->flags & ~1);
    }
    return bubble;
}
