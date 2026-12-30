/* compiler: 1.2/sp2p3 -pragma "opt_common_subs off" */
#include "m2c.h"

struct Node {
    u32 val;
    Node *next;
    Node *prev;
};

struct List {
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1c();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void Grow();
    Node *head;
    Node *tail;
    u8 pad[0x20 - 0xc];
    Node *freeHead;
    Node *freeTail;
    u16 cap;
    u16 count;
    void PushBack(u32 v);
};

extern "C" void CListManager_Add(List *l, u32 v);

/* Appends the value value at the end of the list list, growing the node reserve if needed. */
void CListManager_Add(List *list, u32 value) {
    Node *cursor;
    Node *node;
    int wasEmpty;
    if (list->count >= list->cap) {
        list->Grow();
    }
    node           = list->freeHead;
    list->freeHead = node->next;
    if (list->freeHead == 0) {
        list->freeTail = 0;
    }
    node->val = value;
    cursor    = 0;
    if (cursor == 0) {
        cursor = list->tail;
    }
    wasEmpty = (list->head == 0);
    if (wasEmpty) {
        list->tail = node;
        list->head = list->tail;
        node->next = 0;
        node->prev = 0;
    }
    if (!wasEmpty) {
        while (cursor->next != 0) {
            cursor = cursor->next;
        }
        node->prev   = cursor;
        node->next   = 0;
        cursor->next = node;
        if (cursor == list->tail) {
            list->tail = node;
        }
    }
    list->count++;
}
