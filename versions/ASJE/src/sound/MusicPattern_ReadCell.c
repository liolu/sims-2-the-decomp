/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* Reads a compressed pattern cell and advances the pointer src: channel, note, instrument, volume, effect,
 * parameter; missing fields are 0xFF, a zero byte = end of row. */
void MusicPattern_ReadCell(u8 **src, u8 *channelOut, u8 *noteOut, u8 *instrOut, u8 *volumeOut, u8 *effectOut, u8 *paramOut) {
    s32 ctrlByte;
    u8 *s;

    *channelOut = 0xFF;
    *noteOut    = 0xFF;
    *instrOut   = 0xFF;
    *volumeOut  = 0xFF;
    *effectOut  = 0xFF;
    *paramOut   = 0xFF;
    s           = *src;
    *src        = s + 1;
    ctrlByte    = *s;
    if (ctrlByte == 0) {
        return;
    }
    *channelOut = ctrlByte & 0x3F;
    switch (ctrlByte >> 6) {
        case 0:
            break;
        case 1:
            *volumeOut = *(*src)++;
            break;
        case 2:
            *noteOut = *(*src)++;
            if (**src != 0) {
                *instrOut = **src;
            }
            (*src)++;
            if (*noteOut & 0x80) {
                *volumeOut = *(*src)++;
                *noteOut &= 0x7F;
            }
            break;
        case 3:
            *effectOut = *(*src)++;
            *paramOut  = *(*src)++;
            if (*effectOut & 0x20) {
                *noteOut = *(*src)++;
            }
            if (*effectOut & 0x40) {
                *instrOut = *(*src)++;
            }
            if (*effectOut & 0x80) {
                *volumeOut = *(*src)++;
            }
            *effectOut &= 0x1F;
            break;
    }
}
