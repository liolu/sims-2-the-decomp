/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK CControllerManager_SendMessage(s32, M2C_UNK, void *, M2C_UNK);
M2C_UNK Hotel_RemoveObjectFromCurrentRoom(void *, s32);
extern GameState *gState;

/* 10: asks the Sim sim to pick up this trash (message 0x10); 0: removes it from the room objects (State+0x4200)
 * and deletes the actor. */
s32 CTrashController_OnMessage(CTrashController *self, s32 message, s32 sim) {
    s32 trashActor;
    s32 entry;
    s32 i;
    HotelData *hotelData;
    s32 objectCount;
    CActor *trash;

    switch (message) {
        case 0xA:
            CControllerManager_SendMessage(sim + 0x128, 0x10, self->actor, 2);
            return 0;
        case 0:
            ((u8 *) hotelData) = (u8 *) ((GameState *) gState)->hotel;
            objectCount        = *(s32 *) ((u8 *) hotelData + hotelData->currentRoom * 0x58 + 0x54);
            trashActor         = (s32) self->actor;
            i                  = 0;
            if (objectCount > 0) {
                do {
                    entry = ((s32 *) hotelData)[i + 0xB9];
                    if (entry == trashActor) {
                        goto found;
                    }
                    i += 1;
                } while (i < objectCount);
            }
            i = -1;
        found:
            Hotel_RemoveObjectFromCurrentRoom(hotelData, i);
            trash        = self->actor;
            trash->flags = trash->flags | 0x82;
            return 0;
    }
    return 0;
}
