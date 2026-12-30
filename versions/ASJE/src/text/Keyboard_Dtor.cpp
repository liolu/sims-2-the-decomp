/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct VA {
    virtual void f0();
    virtual void f1();
};

/* Touch keyboard destructor: deletes the erase key sprite and the 16 letter sprites if it was opened. */
extern "C" u8 *Keyboard_Dtor(u8 *self) {
    VA *sprite;
    s32 i;

    if (self[0xC4] != 0) {
        sprite = *(VA **) (self + 0x58);
        if (sprite != 0) {
            sprite->f1();
        }
        for (i = 0; i < 16; i++) {
            sprite = ((VA **) (self + 0x18))[i];
            if (sprite != 0) {
                sprite->f1();
            }
        }
    }
    return self;
}
