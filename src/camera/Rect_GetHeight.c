#include "m2c.h"

typedef struct Func020BDDACObj {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
    s32 unk_0C;
} Func020BDDACObj;

/* Returns the height of a 4-integer rectangle: fourth field minus second field. */
s32 Rect_GetHeight(void *rect) {
    Func020BDDACObj *rectData = (Func020BDDACObj *) rect;

    return rectData->unk_0C - rectData->unk_04;
}
