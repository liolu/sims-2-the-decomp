/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "m2c.h"

/* Closes the Options tab: destroys the two volume sliders and the three buttons. */
void GPMenu_CTabOptions_Close(GPMenu_CTabOptions *self) {
    void **slider1;
    void **slider2;
    void **button1;
    void **button2;
    void **button3;

    slider1 = (void **) self->musicSlider;
    if (slider1 != NULL) {
        M2C_FIELD(*slider1, M2C_UNK(**)(), 4)(slider1);
    }
    slider2 = (void **) self->sfxSlider;
    if (slider2 != NULL) {
        M2C_FIELD(*slider2, M2C_UNK(**)(), 4)(slider2);
    }
    button1 = (void **) self->saveButton;
    if (button1 != NULL) {
        M2C_FIELD(*button1, M2C_UNK(**)(), 4)(button1);
    }
    button2 = (void **) self->quitButton;
    if (button2 != NULL) {
        M2C_FIELD(*button2, M2C_UNK(**)(), 4)(button2);
    }
    button3 = (void **) self->backlightButton;
    if (button3 == NULL) {
        return;
    }
    M2C_FIELD(*button3, M2C_UNK(**)(), 4)(button3);
}
