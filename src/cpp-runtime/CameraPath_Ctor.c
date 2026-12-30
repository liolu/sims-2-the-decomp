#include "m2c.h"

/* Element constructor: ScriptSet_Load builds an array of these 8-byte entries. */
typedef struct Func020523A4Entry {
    u8 *data;
    u8 kind;
} Func020523A4Entry;

/* Constructor of a room camera path: sets the point pointer and the count to zero. */
void CameraPath_Ctor(void *self) {
    Func020523A4Entry *entry = (Func020523A4Entry *) self;

    entry->data = NULL;
    entry->kind = 0;
}
