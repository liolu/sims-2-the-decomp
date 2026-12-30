/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"
struct VC0 {
    virtual void f0();
    virtual M2C_UNK f1();
};

extern "C" M2C_UNK State_SetFlag(s32 *, M2C_UNK, M2C_UNK);
extern "C" s32 *gState;

/* Picks up the vacuum: sets flag 4 and State bit 2, which probably mark its ownership, then removes the object
 * from the room. */
extern "C" s32 CInteractableVacuum_DoAction(void *self) {
    void *actor;
    void *vacuum;

    State_SetFlag(gState, 4, 1);
    *gState |= 2;
    actor                                               = (void *) ((CInteractableVacuum *) self)->actor;
    ((CActor *) actor)->flags                           = ((CActor *) actor)->flags & ~1;
    vacuum                                              = (void *) ((CInteractableVacuum *) self)->actor;
    ((CActor *) vacuum)->flags                          = ((CActor *) vacuum)->flags | 0x82;
    ((CInteractableVacuum *) self)->actor->interactable = 0;
    if (self != NULL) {
        ((VC0 *) (self))->f1();
    }
    return 0;
}
