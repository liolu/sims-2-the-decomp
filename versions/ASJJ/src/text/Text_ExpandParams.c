/* compiler: 1.2/sp2p3 */
#include "m2c.h"
M2C_UNK strcpy(u8 *, void *);
s32 strlen(void *);
extern u8 gTextParam1;

/* Copies string string into out, replacing parameters @1, @2..., and returns the resulting length. */
s32 Text_ExpandParams(u8 *string, u8 *out) {
    s32 length;
    u8 *dst;
    u8 *src;
    u8 ch;
    u8 *param;
    src    = string;
    ch     = *src;
    dst    = out;
    length = 0;
    if (ch != 0) {
        do {
            if (ch == 0x40) {
                strcpy(dst, &gTextParam1 + ((M2C_FIELD(src, u8 *, 1) - 0x31) << 6));
                param = &gTextParam1 + ((M2C_FIELD(src, u8 *, 1) - 0x31) << 6);
                length += strlen(param);
                dst = &dst[strlen(param)];
                src += 2;
            } else {
                *dst = ch;
                length += 1;
                if ((u32) M2C_FIELD(src, u8 *, 0) >= 0xF0U) {
                    src += 1;
                    dst += 1;
                    *dst = *src;
                }
                src += 1;
                dst += 1;
            }
            ch = *src;
        } while (ch != 0);
    }
    *dst = 0;
    return length;
}
