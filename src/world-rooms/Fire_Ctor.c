/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Func0206403CObj {
    u8 unk_00[0xC];
    s32 unk_0C[7];
} Func0206403CObj;

/* Constructor of the fires: sets the 7 times (+0xC) to the empty value 0x80000000 and returns the object. */
Func0206403CObj *Fire_Ctor(Func0206403CObj *fires) {
    s32 *times = fires->unk_0C;
    do {
        *times++ = 0x80000000;
    } while (times != fires->unk_0C + 7);
    return fires;
}
