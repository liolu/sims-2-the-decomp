/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func02074368Entry {
    u8 unk_0;
    u8 unk_1;
} Func02074368Entry;

typedef struct Func02074368Obj {
    Func02074368Entry unk_00[0x1E];
} Func02074368Obj;

/* Returns the number of dirt piles present in the whole hotel, 30 at most. */
u16 Ick_Count(s32 piles) {
    Func02074368Obj *list = (Func02074368Obj *) piles;
    u16 count;
    u8 i;

    count = 0;
    i     = 0;
    do {
        if (list->unk_00[i].unk_1 != 0) {
            count += 1;
        }
        i += 1;
    } while ((u32) i < 0x1EU);
    return count;
}
