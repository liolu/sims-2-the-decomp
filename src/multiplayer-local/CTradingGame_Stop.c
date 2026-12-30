/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

void ActorList_DestroyAll(u8 *arg0);
void Mem_DeleteArray(u32 arg0);
extern s32 gScreen;
extern u8 gActorLists;

/* Closes the trading step: destroys the screen icons and frees buffers +0xC4 and +0xC8 depending on step +0x28. */
void CTradingGame_Stop(CTradingGame *self) {
    ActorList_DestroyAll((u8 *) &gActorLists + gScreen * 0x34);
    switch ((u32) self->step) {
        case 3:
        case 4:
            Mem_DeleteArray((u32) self->tradeData);
            return;
        case 6:
            Mem_DeleteArray((u32) self->previewData);
        case 7:
            Mem_DeleteArray((u32) self->tradeData);
            return;
        case 2:
            Mem_DeleteArray((u32) self->tradeData);
        default:
            return;
    }
}
