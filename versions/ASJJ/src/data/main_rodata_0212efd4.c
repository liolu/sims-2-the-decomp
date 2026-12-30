/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 FSi_CloseFileCommand[];
extern u8 FSi_OpenFileDirectCommand[];
extern u8 FSi_OpenFileFastCommand[];
extern u8 FSi_GetPathCommand[];
extern u8 FSi_FindPathCommand[];
extern u8 FSi_ReadDirCommand[];
extern u8 FSi_SeekDirCommand[];
extern u8 FSi_WriteFileCommand[];
extern u8 FSi_ReadFileCommand[];

const u32 data_0212efd4[9]  = {(u32) &FSi_ReadFileCommand,     (u32) &FSi_WriteFileCommand,      (u32) &FSi_SeekDirCommand,
                               (u32) &FSi_ReadDirCommand,      (u32) &FSi_FindPathCommand,       (u32) &FSi_GetPathCommand,
                               (u32) &FSi_OpenFileFastCommand, (u32) &FSi_OpenFileDirectCommand, (u32) &FSi_CloseFileCommand};
const u32 data_0212eff8[16] = {0xDEC00621, 0x3FCE98BA, 0x9DE392A6, 0x01EDF246, 0x08CCE376, 0xFA632356, 0xDFECD4CA, 0x3478629A,
                               0x3C636D8F, 0x92CA22FE, 0x23978820, 0xC2AECFD2, 0xFE8D6732, 0x986483CA, 0x373EFDAC, 0x24584687};
const u32 data_0212f038[64] = {0x00040004, 0x00040004, 0x00040004, 0x00040004, 0x01060004, 0x01040104, 0x01040104, 0x00040004,
                               0x00040004, 0x00040004, 0x00040004, 0x00040004, 0x00040004, 0x00040004, 0x00040004, 0x00040004,
                               0x00D00142, 0x00D000D0, 0x00D000D0, 0x00D000D0, 0x00D000D0, 0x00D000D0, 0x00D000D0, 0x00D000D0,
                               0x04580458, 0x04580458, 0x04580458, 0x04580458, 0x04580458, 0x00D000D0, 0x00D000D0, 0x00D000D0,
                               0x065100D0, 0x06510651, 0x06510651, 0x02510651, 0x02510251, 0x02510251, 0x02510251, 0x02510251,
                               0x02510251, 0x02510251, 0x02510251, 0x02510251, 0x02510251, 0x00D00251, 0x00D000D0, 0x00D000D0,
                               0x047100D0, 0x04710471, 0x04710471, 0x00710471, 0x00710071, 0x00710071, 0x00710071, 0x00710071,
                               0x00710071, 0x00710071, 0x00710071, 0x00710071, 0x00710071, 0x00D00071, 0x00D000D0, 0x000400D0};
