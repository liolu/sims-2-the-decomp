/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK CActorSprite_SetResource(void *, M2C_UNK *);
M2C_UNK Sound_Play(M2C_UNK);
extern M2C_UNK data_021273c8;

/* Shows the rotate button pressed; if it is disabled (+0x94 is 0), only plays sound 0x160. */
void CRotateButton_OnTouchStart(CRotateButton *self) {
    if (M2C_FIELD(self, u8 *, 0x94) == 0) {
        Sound_Play(0x160);
        return;
    }
    self->velocity.y = (self->velocity.y & ~0xF000) | 0xE000;
    CActorSprite_SetResource(self, &data_021273c8);
}
