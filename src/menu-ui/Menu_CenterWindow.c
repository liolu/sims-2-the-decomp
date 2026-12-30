/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* Computes the start cell (*outX, *outY) of a centered window of width x height cells on a 32 x 24 screen. */
void Menu_CenterWindow(s32 *outX, s32 *outY, s32 width, s32 height) {
    *outX = (0x20 - width) / 2;
    *outY = (0x18 - height) / 2;
}
