/* compiler: 1.2/b56 */
#include "m2c.h"
typedef struct NNSFndLink {
    void *prevObject;
    void *nextObject;
} NNSFndLink;
typedef struct NNSFndList {
    void *headObject;
    void *tailObject;
    u16 numObjects;
    u16 offset;
} NNSFndList;
static inline NNSFndLink *GetLink(NNSFndList *list, void *obj) {
    return (NNSFndLink *) ((u32) obj + list->offset);
}

/* Inserts the very first object into an empty list: head and tail point to object, its links become NULL and the
 * counter goes up by 1. */
void SetFirstObject(NNSFndList *list, void *object) {
    NNSFndLink *link = GetLink(list, object);
    link->nextObject = NULL;
    link->prevObject = NULL;
    list->headObject = object;
    list->tailObject = object;
    list->numObjects++;
}
