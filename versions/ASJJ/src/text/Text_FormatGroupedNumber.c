/* compiler: 1.2/sp2p3 */
#include "m2c.h"

u8 Text_GetLanguage(void);
int sprintf(char *, const char *, ...);
s32 FX_ModS32(s32, s32);
extern char gTextThousandSeparators[];
extern char data_021322a8[];

/* Writes number value into out with a separator every three digits, comma or dot depending on the language (table
 * gTextThousandSeparators). */
void Text_FormatGroupedNumber(char *out, s32 value) {
    char buf[12];
    char *p        = buf;
    char separator = gTextThousandSeparators[Text_GetLanguage()];
    s32 len        = sprintf(p, data_021322a8, value);
    s32 n          = FX_ModS32(len, 3);
    if (n == 0) {
        n = 3;
    }
    while (n-- != 0) {
        *out++ = *p++;
        len--;
    }
    while (len != 0) {
        *out++ = separator;
        *out++ = *p++;
        *out++ = *p++;
        *out++ = *p++;
        len -= 3;
    }
    *out = 0;
}
