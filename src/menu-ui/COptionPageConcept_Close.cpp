/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

struct VA {
    virtual void f0();
    virtual void f1();
};

/* Closes the concept art page of the options: hides its title and destroys the 12 thumbnails stored from +0xC. */
extern "C" void COptionPageConcept_Close(u8 *self) {
    u32 *titleWords;
    VA *thumbnail;
    s32 i;

    i             = 0;
    titleWords    = (u32 *) ((COptionPageConcept *) self)->titleActor;
    titleWords[1] = titleWords[1] & ~1u;
    do {
        thumbnail = ((VA **) (self + 0xC))[i];
        if (thumbnail != 0) {
            thumbnail->f1();
        }
        ((VA **) (self + 0xC))[i] = 0;
        i++;
    } while (i < 12);
}
