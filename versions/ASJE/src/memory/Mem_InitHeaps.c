/* compiler: 1.2/sp2p3 */
#include "m2c.h"

s32 OS_GetArenaLo(s32 a);
s32 OS_GetArenaHi(s32 a);
void *NNS_FndCreateExpHeapEx(void *a, u32 b, u16 c);
void NNS_FndInitAllocatorForExpHeap(void *a, void *b, s32 c);
void NNS_FndSetAllocModeForExpHeap(void *a, s32 b);

typedef struct {
    s32 blk;
    s32 pad[4];
    s32 start;
    s32 end;
    s32 size;
} E;

typedef struct {
    s32 count;
    E e[5];
} G;

extern s32 data_0211e4fc[];
extern G data_02139d5c;
extern u8 data_02139d64[];
extern u8 data_02139dc4;
extern u8 data_02139de4;

/* Creates the five game heaps (gHeaps): 0xA000, 0x4800 and 0x4F38 bytes, the rest of main memory, then the DTCM. */
void Mem_InitHeaps(void) {
    s32 restSize;
    s32 arenaLo;
    s32 blockStart;
    s32 blockEnd;
    s32 i;
    s32 heapSize;
    s32 arenaTop;
    s32 arenaHi;
    s32 dtcmStart;
    s32 dtcmSize;
    s32 dtcmEnd;
    void *heap;

    arenaLo    = OS_GetArenaLo(0);
    arenaHi    = OS_GetArenaHi(0);
    blockEnd   = (arenaLo + 3) & ~3;
    blockStart = blockEnd;
    for (i = 0; (u32) i < 3; i++) {
        blockEnd += data_0211e4fc[i] & ~3;
        heapSize = blockEnd - blockStart;
        heap     = NNS_FndCreateExpHeapEx((void *) blockStart, heapSize, 2);
        NNS_FndInitAllocatorForExpHeap(data_02139d64 + i * 0x20, heap, 4);
        NNS_FndSetAllocModeForExpHeap(heap, 1);
        data_02139d5c.e[i].blk   = (s32) heap;
        data_02139d5c.e[i].start = blockStart;
        data_02139d5c.e[i].end   = blockEnd;
        data_02139d5c.e[i].size  = heapSize;
        data_02139d5c.count += 1;
        blockStart = blockEnd;
    }
    arenaTop = arenaHi & ~3;
    restSize = arenaTop - blockEnd;
    heap     = NNS_FndCreateExpHeapEx((void *) blockEnd, restSize, 2);
    NNS_FndInitAllocatorForExpHeap(&data_02139dc4, heap, 4);
    NNS_FndSetAllocModeForExpHeap(heap, 1);
    data_02139d5c.e[3].blk   = (s32) heap;
    data_02139d5c.e[3].start = blockEnd;
    data_02139d5c.e[3].end   = arenaTop;
    data_02139d5c.e[3].size  = restSize;
    data_02139d5c.count += 1;
    arenaLo   = OS_GetArenaLo(4);
    arenaHi   = OS_GetArenaHi(4);
    dtcmStart = (arenaLo + 3) & ~3;
    dtcmEnd   = arenaHi & ~3;
    dtcmSize  = dtcmEnd - dtcmStart;
    heap      = NNS_FndCreateExpHeapEx((void *) dtcmStart, dtcmSize, 2);
    NNS_FndInitAllocatorForExpHeap(&data_02139de4, heap, 4);
    NNS_FndSetAllocModeForExpHeap(heap, 1);
    data_02139d5c.e[4].blk   = (s32) heap;
    data_02139d5c.e[4].start = dtcmStart;
    data_02139d5c.e[4].end   = dtcmEnd;
    data_02139d5c.e[4].size  = dtcmSize;
    data_02139d5c.count += 1;
}
