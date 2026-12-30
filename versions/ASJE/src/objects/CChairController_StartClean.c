/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

void CUseObjectControllerParams_Ctor(u8 *);
void CControllerManager_SendMessage(u8 *, s32, u8 *, s32);
void ControllerParams_Dtor(u8 *);

/* Message 0xF: makes actor clean a toilet (ids 0xD1-0xE8) or remake a bed (0x6A-0x7F); the object becomes clean
 * again. */
s32 CChairController_StartClean(CChairController *self, u8 *actor) {
    u8 useParams[0xB0];
    u16 objectId;

    objectId = self->actor->id;
    if (((objectId >= 0xD1) && (objectId <= 0xDC)) || ((objectId >= 0xDD) && (objectId <= 0xE8))) {
        CUseObjectControllerParams_Ctor(useParams);
        ((CUseObjectControllerParams *) useParams)->targetObject = self->actor;
        ((CUseObjectControllerParams *) useParams)->startAnim    = 0xC;
        ((CUseObjectControllerParams *) useParams)->loopAnim     = 0xD;
        ((CUseObjectControllerParams *) useParams)->endAnim      = 0xE;
        ((CUseObjectControllerParams *) useParams)->unk_27       = 1;
        ((CUseObjectControllerParams *) useParams)->unk_35       = 0;
        ((CUseObjectControllerParams *) useParams)->unk_36       = 0xD1;
        ((CUseObjectControllerParams *) useParams)->unk_38       = 0x3C;
        ((CUseObjectControllerParams *) useParams)->unk_3A       = 0;
        ((CUseObjectControllerParams *) useParams)->unk_48       = 0xFB;
        CControllerManager_SendMessage(actor + 0x128, 0xD, useParams, 2);
        ControllerParams_Dtor(useParams);
    } else if ((objectId >= 0x6A) && (objectId <= 0x7F)) {
        CUseObjectControllerParams_Ctor(useParams + 0x58);
        ((CUseObjectControllerParams *) (useParams + 0x58))->targetObject = self->actor;
        ((CUseObjectControllerParams *) (useParams + 0x58))->startAnim    = 0x135;
        ((CUseObjectControllerParams *) (useParams + 0x58))->loopAnim     = 0x135;
        ((CUseObjectControllerParams *) (useParams + 0x58))->endAnim      = 0x93;
        ((CUseObjectControllerParams *) (useParams + 0x58))->unk_27       = 1;
        ((CUseObjectControllerParams *) (useParams + 0x58))->unk_35       = 0;
        ((CUseObjectControllerParams *) (useParams + 0x58))->unk_36       = 0x6A;
        CControllerManager_SendMessage(actor + 0x128, 0xD, useParams + 0x58, 2);
        ControllerParams_Dtor(useParams + 0x58);
    }
    return 0;
}
