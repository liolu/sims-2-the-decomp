/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func020460FCVtable {
    u8 unk_00[0x38];
    M2C_UNK (*unk_38)(void **, M2C_UNK, M2C_UNK);
} Func020460FCVtable;

/* Appends the value value to the list through the virtual function InsertParallel. */
void CListManagerParallel_Add(void **list, M2C_UNK value) {
    Func020460FCVtable *vtable = *list;

    vtable->unk_38(list, value, 0);
}
