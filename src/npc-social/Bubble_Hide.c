/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "m2c.h"

/* Deletes the bubble shown above a character and clears its active bit. */
void Bubble_Hide(Bubble *bubble) {
    void **model;

    if (((u32) (bubble->flags << 0x1F) >> 0x1F) != 1) {
        return;
    }
    model = (void **) bubble->model;
    if (model != NULL) {
        if (model != NULL) {
            M2C_FIELD(*model, M2C_UNK(**)(), 4)(model);
        }
        bubble->model = NULL;
    }
    bubble->flags = (u16) (bubble->flags & ~1);
}
