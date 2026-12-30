/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK Oam_FreeTilesDeferred(u16, u16, u8);
extern u8 data_021392c0[];
extern s32 gScreen;

/* Frees the video tiles of the sprite, or decrements the cache counter if they are shared. */
void CActorSprite_FreeTiles(u8 *self) {
    s32 frameSlot;
    s32 cacheOffset;
    u8 *ip;
    u8 *r2;
    u32 flags;

    flags = ((CActorSprite *) self)->drawFlags;
    if (flags & 3) {
        if (((CActorSprite *) self)->tileStart == 0xFFFF) {
            return;
        }
        cacheOffset   = ((CActorSprite *) self)->tileCacheIndex;
        frameSlot     = (flags & 1) ? 0 : self[0x1A];
        cacheOffset   = cacheOffset * 0x38;
        ip            = *(u8 **) (data_021392c0 + gScreen * 4) + 0x28 + cacheOffset;
        ip[frameSlot] = ip[frameSlot] - 1;
        r2            = *(u8 **) (data_021392c0 + gScreen * 4) + cacheOffset;
        if (r2[frameSlot + 0x28] == 0) {
            *(u16 *) (r2 + frameSlot * 2 + 8) = 0xFFFF;
            Oam_FreeTilesDeferred(((CActorSprite *) self)->tileStart, ((CActorSprite *) self)->tileBytes,
                                  (u8) (((u32) (((CActorSprite *) self)->velocity.x) << 0x12) >> 0x1F));
        }
        ((CActorSprite *) self)->tileStart = 0xFFFF;
        ((CActorSprite *) self)->tileBytes = 0;
        return;
    }
    if (((CActorSprite *) self)->tileStart == 0xFFFF) {
        return;
    }
    Oam_FreeTilesDeferred(((CActorSprite *) self)->tileStart, ((CActorSprite *) self)->tileBytes,
                          (u8) (((u32) (((CActorSprite *) self)->velocity.x) << 0x12) >> 0x1F));
    ((CActorSprite *) self)->tileStart = 0xFFFF;
    ((CActorSprite *) self)->tileBytes = 0;
}
