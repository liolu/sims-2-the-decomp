/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "m2c.h"

/* Converts width width (8 to 1024 pixels) into the hardware code 0 to 7, stored at +0x1C; other values are
 * ignored. */
void TexImage_SetWidthCode(TexImage *image, s32 width) {
    switch (width) {                                 /* irregular */
        case 0x8:
            image->widthCode = 0;
            return;
        case 0x20:
            image->widthCode = 2;
            return;
        case 0x80:
            image->widthCode = 4;
            return;
        case 0x200:
            image->widthCode = 6;
            return;
        case 0x400:
            image->widthCode = 7;
            return;
        case 0x10:
            image->widthCode = 1;
            return;
        case 0x40:
            image->widthCode = 3;
            return;
        case 0x100:
            image->widthCode = 5;
            return;
    }
}
