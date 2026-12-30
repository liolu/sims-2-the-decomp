/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

void CUseObjectControllerParams_Ctor(u8 *);
void CControllerManager_SendMessage(u8 *, s32, u8 *, s32);
void ControllerParams_Dtor(u8 *);

/* Message 0xB: on a couch or bench (0x3A, 0x46, 0x80-0x8F), makes sim play animations 0x1E to 0x20, probably a
 * nap; returns 2. */
s32 CChairController_StartLieDown(CChairController *self, u8 *sim) {
    u8 useParams[0x58];
    u16 objectId;

    objectId = self->actor->id;
    if (objectId == 0x3A || objectId == 0x46 || (objectId >= 0x80 && objectId <= 0x8F)) {
        CUseObjectControllerParams_Ctor(useParams);
        ((CUseObjectControllerParams *) useParams)->targetObject = self->actor;
        ((CUseObjectControllerParams *) useParams)->unk_24       = 1;
        ((CUseObjectControllerParams *) useParams)->startAnim    = 0x1E;
        ((CUseObjectControllerParams *) useParams)->loopAnim     = 0x1F;
        ((CUseObjectControllerParams *) useParams)->endAnim      = 0x20;
        ((CUseObjectControllerParams *) useParams)->unk_24       = 0;
        ((CUseObjectControllerParams *) useParams)->unk_2A       = 4;
        ((CUseObjectControllerParams *) useParams)->unk_2C       = 4;
        ((CUseObjectControllerParams *) useParams)->unk_27       = 1;
        ((CUseObjectControllerParams *) useParams)->unk_28       = 1;
        ((CUseObjectControllerParams *) useParams)->unk_30       = 0;
        ((CUseObjectControllerParams *) useParams)->unk_29       = 1;
        ((CUseObjectControllerParams *) useParams)->unk_38       = 0x1FE;
        ((CUseObjectControllerParams *) useParams)->unk_3E       = 2;
        if (objectId >= 0x80) {
            if (objectId <= 0x8F) {
                ((CUseObjectControllerParams *) useParams)->unk_3C = 0xC2;
                ((CUseObjectControllerParams *) useParams)->unk_40 = 0xC2;
            }
        }
        CControllerManager_SendMessage(sim + 0x128, 0xD, useParams, 2);
        ControllerParams_Dtor(useParams);
        return 2;
    }
    return 0;
}
