/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef union Func02100690Word {
    s32 value;
    u8 bytes[4];
} Func02100690Word;

typedef struct Func02100690Obj {
    u8 unk_00[8];
    u32 unk_08;
    u8 unk_0C[0x10];
    Func02100690Word unk_1C;
} Func02100690Obj;

/* Library function (cartridge files): returns the size of the overlay file (compressed size if compressed). */
u32 FSi_GetOverlayBinarySize(Func02100690Obj *overlay) {
    if (overlay->unk_1C.bytes[3] & 1) {
        return (u32) (overlay->unk_1C.value << 8) >> 8;
    }
    return overlay->unk_08;
}
