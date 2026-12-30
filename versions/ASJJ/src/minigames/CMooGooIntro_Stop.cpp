/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

struct VA {
    virtual ~VA();
    virtual void f1();
};

/* Closes the Moogoo Monkey rules screen: destroys the button kept at +0x24 and clears the field. */
extern "C" void CMooGooIntro_Stop(CMooGooIntro *self) {
    VA *button = (VA *) self->startButton;
    if (button != 0) {
        delete button;
    }
    self->startButton = 0;
}
