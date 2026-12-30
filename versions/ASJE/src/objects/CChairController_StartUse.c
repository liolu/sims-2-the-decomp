/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"
M2C_UNK ControllerParams_Dtor(M2C_UNK *);
M2C_UNK CControllerManager_SendMessage(s32, M2C_UNK, M2C_UNK *, M2C_UNK);
M2C_UNK CUseObjectControllerParams_Ctor(M2C_UNK *);
u32 Random_GetUpTo(M2C_UNK);

/* Message 0xA: prepares the use according to the id: sit (4 to 6), toilet (8 to 0xA), bed (0x1B to 0x1D); beds and
 * toilets may get dirty. */
s32 CChairController_StartUse(CChairController *self, s32 sim) {
    u8 useParams[0x58];
    u16 objectId;
    objectId = self->actor->id;
    CUseObjectControllerParams_Ctor((M2C_UNK *) useParams);
    ((CUseObjectControllerParams *) useParams)->targetObject = self->actor;
    ((CUseObjectControllerParams *) useParams)->unk_24       = 1;
    if (objectId == 0x95 || objectId == 0x39 || objectId == 0x3A || objectId == 0x3C || objectId == 0x40 || objectId == 0x46 ||
        ((u32) objectId >= 0x80U && (u32) objectId <= 0x94U)) {
        ((CUseObjectControllerParams *) useParams)->startAnim = 4;
        ((CUseObjectControllerParams *) useParams)->loopAnim  = 5;
        ((CUseObjectControllerParams *) useParams)->endAnim   = 6;
        ((CUseObjectControllerParams *) useParams)->unk_27    = 1;
        ((CUseObjectControllerParams *) useParams)->unk_29    = 1;
        ((CUseObjectControllerParams *) useParams)->unk_38    = 0x1FE;
        ((CUseObjectControllerParams *) useParams)->unk_2C    = 5;
        ((CUseObjectControllerParams *) useParams)->unk_30    = 0;
        if ((u32) objectId >= 0x80U) {
            if ((u32) objectId <= 0x8FU) {
                ((CUseObjectControllerParams *) useParams)->unk_3C = 0xC2;
            }
        }
    } else if (((u32) objectId >= 0xD1U && (u32) objectId <= 0xE8U) || objectId == 0x3F || objectId == 0x44) {
        ((CUseObjectControllerParams *) useParams)->startAnim = 8;
        ((CUseObjectControllerParams *) useParams)->loopAnim  = 9;
        ((CUseObjectControllerParams *) useParams)->endAnim   = 0xA;
        ((CUseObjectControllerParams *) useParams)->unk_48    = 0xFC;
        ((CUseObjectControllerParams *) useParams)->unk_40    = 0x10D;
        ((CUseObjectControllerParams *) useParams)->unk_27    = 1;
        ((CUseObjectControllerParams *) useParams)->unk_57    = 1;
        ((CUseObjectControllerParams *) useParams)->unk_2A    = 2;
        ((CUseObjectControllerParams *) useParams)->unk_2C    = 2;
        ((CUseObjectControllerParams *) useParams)->unk_29    = 1;
        ((CUseObjectControllerParams *) useParams)->unk_38    = 0x1FE;
        if ((u32) objectId >= 0xDDU && (u32) objectId <= 0xE8U) {
            ((CUseObjectControllerParams *) useParams)->unk_30 = 2;
        }
        if ((u32) objectId > 0xD1U && (u32) objectId <= 0xE8U && ((objectId - 0xD1) & 1)) {
            ((CUseObjectControllerParams *) useParams)->unk_30 = 0;
        }
        if ((u32) objectId >= 0xD1U && (u32) objectId <= 0xE8U && Random_GetUpTo(0x64) < 0x14U) {
            ((CUseObjectControllerParams *) useParams)->unk_35 = 1;
            ((CUseObjectControllerParams *) useParams)->unk_36 = 0xD1;
            ((CUseObjectControllerParams *) useParams)->unk_40 = 0x10C;
        }
    } else if (((u32) objectId >= 0x6AU && (u32) objectId <= 0x7FU) || objectId == 0x3B || objectId == 0x3D ||
               (u32) (u16) (objectId + 0xFFBF) <= 2U) {
        ((CUseObjectControllerParams *) useParams)->startAnim = 0x1B;
        ((CUseObjectControllerParams *) useParams)->loopAnim  = 0x1C;
        ((CUseObjectControllerParams *) useParams)->endAnim   = 0x1D;
        ((CUseObjectControllerParams *) useParams)->unk_24    = 0;
        ((CUseObjectControllerParams *) useParams)->unk_2A    = 4;
        ((CUseObjectControllerParams *) useParams)->unk_34    = 4;
        ((CUseObjectControllerParams *) useParams)->unk_2C    = 4;
        ((CUseObjectControllerParams *) useParams)->unk_27    = 1;
        ((CUseObjectControllerParams *) useParams)->unk_28    = 1;
        ((CUseObjectControllerParams *) useParams)->unk_3C    = 0xC2;
        ((CUseObjectControllerParams *) useParams)->unk_3E    = 2;
        ((CUseObjectControllerParams *) useParams)->unk_40    = 0xC2;
        ((CUseObjectControllerParams *) useParams)->unk_29    = 1;
        ((CUseObjectControllerParams *) useParams)->unk_38    = 0x1FE;
        if ((u32) objectId >= 0x74U && (u32) objectId <= 0x7EU) {
            ((CUseObjectControllerParams *) useParams)->unk_30 = 2;
        }
        if ((u32) objectId >= 0x6AU && (u32) objectId <= 0x7FU && ((objectId - 0x6A) & 1)) {
            ((CUseObjectControllerParams *) useParams)->unk_30 = 0;
        }
        if ((u32) objectId >= 0x6AU) {
            if ((u32) objectId <= 0x7FU) {
                ((CUseObjectControllerParams *) useParams)->unk_35 = 1;
                ((CUseObjectControllerParams *) useParams)->unk_36 = 0x6A;
            }
        }
    } else if (objectId == 0xB4) {
        ((CUseObjectControllerParams *) useParams)->loopAnim  = 0xD5;
        ((CUseObjectControllerParams *) useParams)->startAnim = 4;
        ((CUseObjectControllerParams *) useParams)->endAnim   = 6;
        ((CUseObjectControllerParams *) useParams)->unk_3E    = 0xFA;
    } else if (objectId == 0x38) {
        ((CUseObjectControllerParams *) useParams)->startAnim = 0x21;
        ((CUseObjectControllerParams *) useParams)->loopAnim  = 0x22;
        ((CUseObjectControllerParams *) useParams)->endAnim   = 0x23;
        ((CUseObjectControllerParams *) useParams)->unk_34    = 5;
        ((CUseObjectControllerParams *) useParams)->unk_27    = 1;
        ((CUseObjectControllerParams *) useParams)->unk_28    = 1;
        ((CUseObjectControllerParams *) useParams)->unk_24    = 0;
        ((CUseObjectControllerParams *) useParams)->unk_30    = 1;
        ((CUseObjectControllerParams *) useParams)->unk_2C    = 5;
        ((CUseObjectControllerParams *) useParams)->unk_29    = 1;
        ((CUseObjectControllerParams *) useParams)->unk_38    = 0x1FE;
    }
    CControllerManager_SendMessage(sim + 0x128, 0xD, (M2C_UNK *) useParams, 2);
    ControllerParams_Dtor((M2C_UNK *) useParams);
    return 0;
}
