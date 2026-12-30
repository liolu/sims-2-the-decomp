#include "m2c.h"

/* Element constructor: ScriptSet_Load builds an array of these 8-byte groups. */
typedef struct Func0205250CGroup {
    void *entries;
    u16 unk_04;
    u16 count;
} Func0205250CGroup;

/* Constructor of a room spawn group: no slot, count set to zero. */
void ScriptGroup_Ctor(void *self) {
    Func0205250CGroup *group = (Func0205250CGroup *) self;

    group->entries = NULL;
    group->count   = 0;
}
