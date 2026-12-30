/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u16 l;
    u16 r;
} Node;
extern u8 *data_02139964;
extern u32 *data_02139960;
extern Node *data_02139968;

/* Decodes the Huffman-coded text of id id into out (at most max bytes). Returns 0 on success, 1 without a table, 2
 * if the buffer is too small. */
u32 Text_DecodeString(s32 id, u8 *out, u32 max) {
    u8 *stream;
    u32 length;
    u32 bitpos;
    u8 bits;
    u32 node;
    u16 code;
    s32 isPair;
    u8 *base;
    u8 c;

    code   = 0;
    isPair = 0;
    base   = data_02139964;
    if (base == NULL) {
        return 1;
    }
    length = 0;
    bitpos = 0;
    stream = base + data_02139960[id];
    bits   = *stream++;
    do {
        node = 0x100;
        do {
            if ((bits >> bitpos) & 1) {
                node = data_02139968[node - 0x100].r;
            } else {
                node = data_02139968[node - 0x100].l;
            }
            bitpos++;
            if (bitpos == 8) {
                bitpos = 0;
                bits   = *stream++;
            }
        } while (node >= 0x100);
        c           = node;
        out[length] = c;
        length++;
        if (c >= 0xf0 && !isPair) {
            code   = c << 8;
            isPair = 1;
        } else if (isPair) {
            code |= (u8) node;
            isPair = 0;
        } else if (!isPair) {
            code = 0;
            code |= (u8) node;
        }
        if (out[length - 1] != 0 && length == max) {
            return 2;
        }
    } while (code != 0);
    return 0;
}
