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
void SetFirstObject(NNSFndList *, void *);
static inline NNSFndLink *GetLink(NNSFndList *list, void *obj) {
    return (NNSFndLink *) ((u32) obj + list->offset);
}

/* Library function: appends the object object at the end of the list list. */
void NNS_FndAppendListObject(NNSFndList *list, void *object) {
    if (list->headObject == NULL) {
        SetFirstObject(list, object);
    } else {
        NNSFndLink *link                            = GetLink(list, object);
        link->prevObject                            = list->tailObject;
        link->nextObject                            = NULL;
        GetLink(list, list->tailObject)->nextObject = object;
        list->tailObject                            = object;
        list->numObjects++;
    }
}
