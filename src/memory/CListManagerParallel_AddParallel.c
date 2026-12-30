/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func020460D4Obj Func020460D4Obj;

typedef struct Func020460D4Vtable {
    u8 unk_00[0x44];
    void (*unk_44)(Func020460D4Obj *, M2C_UNK, s32, M2C_UNK);
} Func020460D4Vtable;

struct Func020460D4Obj {
    Func020460D4Vtable *vtable;
    u8 unk_04[0x4];
    s32 unk_08;
};

/* Adds a value in parallel to an existing node, through the virtual function InsertParallel. */
void CListManagerParallel_AddParallel(void *self, M2C_UNK value, M2C_UNK mode) {
    Func020460D4Obj *list = self;

    list->vtable->unk_44(list, value, list->unk_08, mode);
}
