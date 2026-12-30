/* compiler: 1.2/sp2p3 -O4,p -lang c99 -inline on,noauto */

typedef unsigned int u32;
typedef unsigned short u16;
typedef struct UnkFndLink {
    void *unk_00;
    void *unk_04;
} UnkFndLink;
typedef struct UnkFndList {
    void *unk_00;
    void *unk_04;
    u16 unk_08;
    u16 unk_0a;
} UnkFndList;
typedef struct UnkFndHeapHead {
    u32 unk_00;
    UnkFndLink unk_04;
    UnkFndList unk_0c;
    void *unk_18;
    void *unk_1c;
    u32 unk_20;
} UnkFndHeapHead;
extern UnkFndList data_02142ce0;
extern UnkFndHeapHead *FindContainHeap(UnkFndList *list, const void *memBlock);

/* Library function: finds the heap list that should contain the heap heap. */
UnkFndList *FindListContainHeap(void *heap) {
    UnkFndList *list            = &data_02142ce0;
    UnkFndHeapHead *containHeap = FindContainHeap(list, heap);

    if (containHeap != 0) {
        list = &containHeap->unk_0c;
    }
    return list;
}
