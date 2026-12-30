#include "m2c.h"

/* Element constructor: ScriptSet_LoadScripts builds an array of these 8-byte entries. */
typedef struct Func020523CCEntry {
    u8 *name;
    u8 *data;
} Func020523CCEntry;

/* Constructor of a script entry: pointers to the commands and the parameters set to zero. */
void ScriptSet_ScriptCtor(void *self) {
    Func020523CCEntry *entry = (Func020523CCEntry *) self;

    entry->name = NULL;
    entry->data = NULL;
}
