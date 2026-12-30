/* compiler: 1.2/sp2p3 -O4,p -lang c99 -inline on,noauto */
/* func_020730c8 from https://github.com/GoldieLeGenie/DQIV-DECOMP libs/NitroSystem/src/gfd/gfd_lnkpltt.c (license: none),
 * reused by tools/donor_match.py */
typedef unsigned int u32;
typedef int s32;
typedef s32 BOOL;
typedef struct UnkLnkVramBlock {
    u32 addr;
    u32 szByte;
    struct UnkLnkVramBlock *pPrev;
    struct UnkLnkVramBlock *pNext;
} UnkLnkVramBlock;
typedef struct {
    UnkLnkVramBlock *pFreeList;
} UnkLnkVramMan;
extern BOOL NNSi_GfdFreeLnkVram(UnkLnkVramMan *pMgr, UnkLnkVramBlock **ppBlockPool, u32 baseAddr, u32 szByte);
typedef struct {
    UnkLnkVramMan mgr;
    UnkLnkVramBlock *pBlockPool;
    u32 szByte;
    void *pWork;
    u32 szWork;
} UnkLnkPlttVramManager;
extern UnkLnkPlttVramManager data_021430bc;
extern int NNS_GfdFreeLnkPlttVram(u32 plttKey);

/* Library function: frees palette VRAM with the linked list manager. */
int NNS_GfdFreeLnkPlttVram(u32 plttKey) {
    u32 addr    = (plttKey & 0xffff) << 3;
    u32 szByte  = ((plttKey & 0xffff0000) >> 16) << 3;
    BOOL result = NNSi_GfdFreeLnkVram(&data_021430bc.mgr, &data_021430bc.pBlockPool, addr, szByte);

    return result ? 0 : 1;
}
