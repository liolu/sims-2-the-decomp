#include "m2c.h"

typedef struct Func02072DA4Obj {
    u8 unk_00[0x31C];
    u16 unk_31C[1]; /* indexed by arg1, real length unknown */
} Func02072DA4Obj;

/* Returns the object id stored at +0x31C for month month; used by the script that creates the console's object of
 * the month. */
u16 Hotel_GetObjectOfMonth(s32 hotel, s32 month) {
    Func02072DA4Obj *obj = (Func02072DA4Obj *) hotel;

    return obj->unk_31C[month];
}
