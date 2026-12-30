#include "globals.h"

typedef struct Func0204561cObj {
    s32 unk_00;
    s32 unk_04;
} Func0204561cObj;

/* Returns the first node (+4) of the list self, or zero if it is empty. */
s32 CListManager_GetHead(void *self) {
    Func0204561cObj *list = self;
    return list->unk_04;
}
