/* compiler: 1.2/sp2p3 -O4,p -lang c99 -inline on,noauto */
/* func_02072884 from https://github.com/GoldieLeGenie/DQIV-DECOMP libs/NitroSystem/src/gfd/gfd_vramtransfer.c (license: none),
 * reused by tools/donor_match.py */
typedef unsigned int u32;
typedef unsigned short u16;
typedef int s32;
typedef s32 BOOL;
typedef struct {
    u32 type;
    const void *pSrc;
    u32 dstAddr;
    u32 szByte;
} UnkVramTransferTask;
typedef struct {
    UnkVramTransferTask *pTaskArray;
    u32 lengthOfArray;
    u16 idxFront;
    u16 idxRear;
    u16 numTasks;
    u32 totalSize;
} UnkVramTransferManager;
extern UnkVramTransferManager data_02142cec;
BOOL IsVramTransferTaskQueueFull_(UnkVramTransferManager *mgr);
BOOL NNSi_GfdPushVramTransferTaskQueue(UnkVramTransferManager *mgr);
UnkVramTransferTask *NNSi_GfdGetEndVramTransferTaskQueue(UnkVramTransferManager *mgr);

/* Library function: adds a task to the VRAM transfer queue. */
BOOL NNS_GfdRegisterNewVramTransferTask(u32 type, u32 dstAddr, const void *pSrc, u32 szByte) {
    UnkVramTransferManager *mgr = &data_02142cec;
    UnkVramTransferTask *task;

    if (IsVramTransferTaskQueueFull_(mgr)) {
        return 0;
    }
    task          = NNSi_GfdGetEndVramTransferTaskQueue(mgr);
    task->type    = type;
    task->pSrc    = pSrc;
    task->dstAddr = dstAddr;
    task->szByte  = szByte;
    NNSi_GfdPushVramTransferTaskQueue(mgr);
    mgr->totalSize += task->szByte;
    return 1;
}
