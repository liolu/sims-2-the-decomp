/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

M2C_UNK CActorSprite_SetFrame(s32, u8);
s32 WH_GetLinkLevel();

/* Every 20 frames (at once if force is nonzero), reads the wireless link quality again and changes the frame of
 * icon +0x24. */
void CMooGooMonkey_UpdateLinkIcon(CMooGooMonkey *self, s32 force) {
    s32 linkLevel;

    if (force != 0) {
        self->linkTimer = 0;
    }
    self->linkTimer = (s32) (self->linkTimer + 1);
    if ((self->linkTimer < 0x14) && (force == 0)) {
        return;
    }
    self->linkTimer = 0;
    linkLevel       = WH_GetLinkLevel();
    if ((linkLevel == self->linkLevel) && (force == 0)) {
        return;
    }
    self->linkLevel = linkLevel;
    CActorSprite_SetFrame((s32) self->linkIcon, (u8) (self->linkLevel + 1));
}
