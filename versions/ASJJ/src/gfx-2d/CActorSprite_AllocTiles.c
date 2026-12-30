/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

s16 Oam_AllocTiles(M2C_UNK, u16, u32);

/* Reserves the video tiles of the sprite and stores their position at +0x46 (0xFFFF = none). */
void CActorSprite_AllocTiles(CActorSprite *self, M2C_UNK tileData) {
    self->tileStart = Oam_AllocTiles(tileData, self->tileBytes, (u32) (self->velocity.x << 0x12) >> 0x1F);
}
