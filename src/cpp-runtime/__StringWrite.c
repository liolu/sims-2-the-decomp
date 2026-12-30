/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func021083f8Buf {
    u8 *unk_00;
    u32 unk_04;
    s32 unk_08;
} Func021083f8Buf;

void *__copy_mem(void *, const void *, u32);

/* MSL library function: write callback that sends formatted output to a string. */
s32 __StringWrite(void *arg0, M2C_UNK buffer, s32 count) {
    Func021083f8Buf *buf = (Func021083f8Buf *) arg0;
    s32 pos;
    s32 len;
    u32 size;

    pos  = buf->unk_08;
    len  = count;
    size = buf->unk_04;
    if ((u32) (pos + len) > size) {
        len = size - pos;
    }
    __copy_mem(buf->unk_00 + pos, (const void *) buffer, len);
    buf->unk_08 = buf->unk_08 + len;
    return 1;
}
