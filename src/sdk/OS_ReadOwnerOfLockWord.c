#include "m2c.h"

typedef struct Func020F9C88Obj {
    u8 unk_00[4];
    u16 unk_04;
} Func020F9C88Obj;

/* Library function: returns the owner id of a lock word. */
u16 OS_ReadOwnerOfLockWord(void *lockWord) {
    Func020F9C88Obj *obj = lockWord;

    return obj->unk_04;
}
