/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func02112740Obj {
    u8 unk_00[4];
    s32 unk_04;
} Func02112740Obj;

s32 strcmp(s32, s32);

/* MSL C++ runtime: std::type_info equality operator. */
s32 _ZNKSt9type_infoeqERKS_(void *self, void *other) {
    Func02112740Obj *a = self;
    Func02112740Obj *b = other;

    if ((a == b) || (strcmp(a->unk_04, b->unk_04) == 0)) {
        return 1;
    }
    return 0;
}
