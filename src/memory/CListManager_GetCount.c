#include "m2c.h"

typedef struct Func0204560cObj {
    u8 unk_00[0x2A];
    u16 unk_2A;
} Func0204560cObj;

/* Returns the number of elements (+0x2A) of the list self. */
u16 CListManager_GetCount(void *self) {
    return ((Func0204560cObj *) self)->unk_2A;
}
