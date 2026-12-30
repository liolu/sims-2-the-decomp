/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct V {
    virtual void f0();
    virtual void f1();
};

extern "C" void Keyboard_TypeChar(void *arg0, u8 *arg1);

/* Erases all the typed text then types the characters of string str one by one. */
extern "C" void Keyboard_SetText(u8 *keyboard, u8 *str) {
    u32 letter;

    while (keyboard[0xCC] != 0) {
        if (keyboard[0xCC] != 0) {
            keyboard[0xCC]--;
            if (*(V **) (keyboard + keyboard[0xCC] * 4 + 0x18) != 0) {
                (*(V **) (keyboard + keyboard[0xCC] * 4 + 0x18))->f1();
            }
            *(V **) (keyboard + keyboard[0xCC] * 4 + 0x18) = 0;
            *(s16 *) (keyboard + 0x82) -= (keyboard + keyboard[0xCC])[0xBC];
            *(u16 *) (keyboard + keyboard[0xCC] * 2 + 0x5C) = 0;
        }
    }
    while (*str != 0) {
        letter = str[0] | str[1] << 8;
        Keyboard_TypeChar(keyboard, (u8 *) &letter);
        str += 2;
    }
}
