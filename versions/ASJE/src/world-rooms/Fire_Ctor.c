/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u8 pad[0xc];
    s32 arr[7];
} Obj;

/* Constructor of the fires: sets the 7 times (+0xC) to the empty value 0x80000000 and returns the object. */
Obj *Fire_Ctor(Obj *fires) {
    s32 *times = fires->arr;
    do {
        *times++ = 0x80000000;
    } while (times != fires->arr + 7);
    return fires;
}
