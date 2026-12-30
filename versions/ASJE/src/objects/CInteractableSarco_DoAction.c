#include "m2c.h"

M2C_UNK IInteractablePlaceable_DoAction();

/* Mummy sarcophagus: no action of its own, forwards everything to the furniture actions (pick up, move). */
void CInteractableSarco_DoAction(void) {
    IInteractablePlaceable_DoAction();
}
