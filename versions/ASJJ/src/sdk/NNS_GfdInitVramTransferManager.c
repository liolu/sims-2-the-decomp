#include "m2c.h"

M2C_UNK ResetTaskQueue_(M2C_UNK *);
extern M2C_UNK data_02142cec;

/* Library function: initializes the VRAM transfer task queue. */
void NNS_GfdInitVramTransferManager(s32 tasks, s32 taskCount) {
    M2C_FIELD(&data_02142cec, s32 *, 0) = tasks;
    M2C_FIELD(&data_02142cec, s32 *, 4) = taskCount;
    ResetTaskQueue_(&data_02142cec);
}
