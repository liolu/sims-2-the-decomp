/* compiler: 1.2/sp2p3 -O4,p -lang c99 -inline on,noauto */
/* func_02068a1c from https://github.com/GoldieLeGenie/DQIV-DECOMP libs/NitroSystem/src/fnd/fnd_allocator.c (license: none),
 * reused by tools/donor_match.py */
typedef unsigned int u32;
struct UnkFndAllocator;
typedef void *(*UnkFndAllocFunc)(struct UnkFndAllocator *allocator, u32 size);
typedef void (*UnkFndFreeFunc)(struct UnkFndAllocator *allocator, void *memBlock);
typedef struct UnkFndAllocatorFunc {
    UnkFndAllocFunc unk_00;
    UnkFndFreeFunc unk_04;
} UnkFndAllocatorFunc;
typedef struct UnkFndAllocator {
    const UnkFndAllocatorFunc *unk_00;
    void *unk_04;
    u32 unk_08;
    u32 unk_0c;
} UnkFndAllocator;

/* Library function: allocates size bytes through an allocator. */
void *NNS_FndAllocFromAllocator(UnkFndAllocator *allocator, u32 size) {
    return allocator->unk_00->unk_00(allocator, size);
}
