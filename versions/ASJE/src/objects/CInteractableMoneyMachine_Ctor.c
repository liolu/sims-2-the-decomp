/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

void *ObjectDef_GetObject(s32);
extern M2C_UNK IInteractable_vtable;
extern M2C_UNK IPocketable_vtable;
extern M2C_UNK CInteractableMoneyMachine_vtable;
extern M2C_UNK data_021342e0;
extern u8 *gState;

/* Creates the money machine (object 0xA1) with "Print Money"(0x60), and"Process Bars" (0x61) if a pocket holds
 * 0x12D-0x12F (bars) or 0x13E (chocolate). */
u8 *CInteractableMoneyMachine_Ctor(u8 *self, s32 owner, s32 objectId) {
    s32 slot;
    s32 count;
    u8 *state;
    u8 *entry;
    s32 pos;
    s32 insertPos;
    s32 item;

    ((CInteractableMoneyMachine *) self)->vtable           = &IInteractable_vtable;
    *(s32 *) (self + 4)                                    = owner;
    ((CInteractableMoneyMachine *) self)->actionCount      = 0;
    ((CInteractableMoneyMachine *) self)->insertIndex      = 0;
    ((CInteractableMoneyMachine *) self)->savedActionCount = 0;
    ((CInteractableMoneyMachine *) self)->unk_1C           = 1;
    ((CInteractableMoneyMachine *) self)->pocketableVtable = &IPocketable_vtable;
    ((CInteractableMoneyMachine *) self)->objectId         = objectId;
    ((CInteractableMoneyMachine *) self)->unk_28           = *(s16 *) ((u8 *) ObjectDef_GetObject(objectId) + 0xe);
    ((CInteractableMoneyMachine *) self)->unk_2C           = 0;
    ((CInteractableMoneyMachine *) self)->unk_2D           = 1;
    ((CInteractableMoneyMachine *) self)->vtable           = &CInteractableMoneyMachine_vtable;
    ((CInteractableMoneyMachine *) self)->pocketableVtable = &data_021342e0;
    pos                                                    = ((CInteractableMoneyMachine *) self)->actionCount;
    insertPos                                              = ((CInteractableMoneyMachine *) self)->insertIndex;
    if (pos > insertPos) {
        do {
            entry     = self + (pos - 1);
            insertPos = entry[0x10];
            entry     = self + pos;
            pos -= 1;
            entry[0x10] = insertPos;
            insertPos   = ((CInteractableMoneyMachine *) self)->insertIndex;
        } while (pos > insertPos);
    }
    entry                                             = self + insertPos;
    entry[0x10]                                       = 0x60;
    ((CInteractableMoneyMachine *) self)->insertIndex = ((CInteractableMoneyMachine *) self)->insertIndex + 1;
    slot                                              = 0;
    ((CInteractableMoneyMachine *) self)->actionCount = ((CInteractableMoneyMachine *) self)->actionCount + 1;
    state                                             = gState;
    count                                             = *(s32 *) (state + 0x2000 + 0x15c);
    if (count > 0) {
        do {
            item = ((u16 *) ((GameState *) state)->pockets)[slot];
            if ((item >= 0x12d && item <= 0x12f) || item == 0x13e) {
                pos       = ((CInteractableMoneyMachine *) self)->actionCount;
                insertPos = ((CInteractableMoneyMachine *) self)->insertIndex;
                if (pos > insertPos) {
                    do {
                        entry     = self + (pos - 1);
                        insertPos = entry[0x10];
                        entry     = self + pos;
                        pos -= 1;
                        entry[0x10] = insertPos;
                        insertPos   = ((CInteractableMoneyMachine *) self)->insertIndex;
                    } while (pos > insertPos);
                }
                entry                                             = self + insertPos;
                entry[0x10]                                       = 0x61;
                ((CInteractableMoneyMachine *) self)->insertIndex = ((CInteractableMoneyMachine *) self)->insertIndex + 1;
                ((CInteractableMoneyMachine *) self)->actionCount = ((CInteractableMoneyMachine *) self)->actionCount + 1;
                break;
            }
            slot += 1;
        } while (slot < count);
    }
    return self;
}
