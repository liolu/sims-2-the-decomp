#include "m2c.h"

typedef struct Func020EC4F4Obj {
    s32 unk_00;
    u8 unk_04[6];
    u16 unk_0A;
} Func020EC4F4Obj;

typedef struct Func020EC4F4Entry {
    u8 unk_00[4];
    s32 unk_04;
} Func020EC4F4Entry;

/* Walks a NNSFndList linked list: returns the object following object, or the first object of the list list if
 * object is 0 (link offset at +0xA). */
s32 NNS_FndGetNextListObject(Func020EC4F4Obj *list, s32 object) {
    if (object == 0) {
        return list->unk_00;
    }
    return ((Func020EC4F4Entry *) (object + list->unk_0A))->unk_04;
}
