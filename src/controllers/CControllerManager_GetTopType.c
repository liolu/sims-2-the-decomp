#include "m2c.h"

typedef struct Func020187ecData {
    u8 unk_00[0x10];
    u16 unk_10;
} Func020187ecData;

typedef struct Func020187ecObj {
    u8 unk_00[8];
    Func020187ecData **unk_08;
} Func020187ecObj;

/* Returns the type (+0x10) of the current controller, the one in the node at +8 of the manager. */
u16 CControllerManager_GetTopType(void *self) {
    Func020187ecData **topNode;
    u16 result;

    topNode = ((Func020187ecObj *) self)->unk_08;
    result  = 0;
    if (topNode != NULL) {
        result = (*topNode)->unk_10;
    }
    return result;
}
