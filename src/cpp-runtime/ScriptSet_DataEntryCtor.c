#include "m2c.h"

/* Element constructor: ScriptSet_Load builds an array of these 8-byte entries. */
typedef struct Func020523B8Entry {
    u8 *data;
    u8 kind;
} Func020523B8Entry;

/* Constructor of a data entry (+0xC) of a script set: pointer and type set to zero. */
void ScriptSet_DataEntryCtor(void *self) {
    Func020523B8Entry *entry = (Func020523B8Entry *) self;

    entry->data = NULL;
    entry->kind = 0;
}
