#include "engine.h"
#include "m2c.h"

/* Library function (cartridge files): unlinks file file and appends it to the end of the list that contains list. */
void FSi_AppendToList(s32 file, s32 list) {
    s32 last;
    s32 next;
    void **following;
    void *prev;

    last      = list;
    prev      = M2C_FIELD(file, void **, 0);
    following = M2C_FIELD(file, void ***, 4);
    if (prev != NULL) {
        M2C_FIELD(prev, void ***, 4) = following;
    }
    if (following != NULL) {
        *following = prev;
    }
    next = M2C_FIELD(last, s32 *, 4);
    if (next != 0) {
        do {
            last = next;
            next = M2C_FIELD(next, s32 *, 4);
        } while (next != 0);
    }
    M2C_FIELD(last, s32 *, 4)    = file;
    M2C_FIELD(file, void **, 0)  = (void *) last;
    M2C_FIELD(file, void ***, 4) = NULL;
}
