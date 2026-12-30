/* compiler: 1.2/b56 */
#include "m2c.h"
typedef struct S {
    u32 head;
    u32 tail;
    u16 count;
    u16 size;
} S;

/* Inserts the very first object into an empty list: head and tail point to n, its links become NULL and the
 * counter goes up by 1. */
void SetFirstObject(S *s, u8 *n) {
    u16 sz                = s->size;
    *(s32 *) (n + sz + 4) = 0;
    *(s32 *) (n + sz)     = 0;
    s->head               = (u32) n;
    s->tail               = (u32) n;
    s->count++;
}
