/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Item {
    u8 unk_0[0x10];
    u16 unk_10;
    u8 unk_12;
} Item;

typedef struct Node {
    Item *item;
} Node;

typedef struct List {
    u32 unk_0;
    Node *head;
} List;

extern Node *CControllerManager_NextNode(List *, Node *, Node *, s32);
extern s32 CControllerManager_IsDescendant(List *, Item *, s32);

/* Finds a live controller by type (id compared with +0x10), optionally under parent arg2. Returns the controller
 * or 0. */
Item *CControllerManager_FindByType(List *list, s32 id, s32 arg2) {
    Node *cur   = list->head;
    Node *head  = cur;
    Item *found = NULL;
    Item *item;
    Node *next;

    if (cur != NULL) {
        do {
            next = CControllerManager_NextNode(list, head, cur, arg2);
            item = cur->item;
            cur  = next;
            if ((item->unk_12 & 1) == 0 && id == item->unk_10) {
                if (arg2 == 0 || CControllerManager_IsDescendant(list, item, arg2) != 0) {
                    found = item;
                    break;
                }
            }
        } while (cur != NULL);
    }
    return found;
}
