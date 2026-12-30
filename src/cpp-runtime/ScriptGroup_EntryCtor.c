#include "m2c.h"

/* Element constructor: ScriptGroup_Load builds an array of these 8-byte entries. */
typedef struct Func020524F8Entry {
    s32 unk_00;
    u8 *data;
} Func020524F8Entry;

/* Constructor of a spawn group slot: actor and record set to zero. */
void ScriptGroup_EntryCtor(void *self) {
    Func020524F8Entry *entry = (Func020524F8Entry *) self;

    entry->unk_00 = 0;
    entry->data   = NULL;
}
