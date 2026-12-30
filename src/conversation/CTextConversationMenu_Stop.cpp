/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

struct VA {
    virtual ~VA();
    virtual void f1();
};

extern "C" void Bg_ResetAllLayers(void);

/* Closes the conversation: destroys button +0x2C and portrait +0x30 if they exist, then resets the backgrounds. */
extern "C" void CTextConversationMenu_Stop(CTextConversationMenu *self) {
    VA *widget;

    widget = (VA *) self->nextButton;
    if (widget != 0) {
        delete widget;
        self->nextButton = 0;
    }
    widget = (VA *) self->portrait;
    if (widget != 0) {
        delete widget;
        self->portrait = 0;
    }
    Bg_ResetAllLayers();
}
