/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "m2c.h"

/* Converts height height (8 to 1024 pixels) into the hardware code 0 to 7, stored at +0x1D; other values are
 * ignored. */
void TexImage_SetHeightCode(TexImage *image, s32 height) {
    switch (height) {                                 /* irregular */
        case 0x8:
            image->heightCode = 0;
            return;
        case 0x20:
            image->heightCode = 2;
            return;
        case 0x80:
            image->heightCode = 4;
            return;
        case 0x200:
            image->heightCode = 6;
            return;
        case 0x400:
            image->heightCode = 7;
            return;
        case 0x10:
            image->heightCode = 1;
            return;
        case 0x40:
            image->heightCode = 3;
            return;
        case 0x100:
            image->heightCode = 5;
            return;
    }
}
