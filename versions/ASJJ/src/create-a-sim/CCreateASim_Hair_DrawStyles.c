/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

extern u8 gHairStyles;

void CActorSprite_SetResource(void *, s32);
void Oam_LoadPaletteSlot(u32, s32);

/* Updates the icons of the four visible hairstyles according to page +0x38, with their accessory and its palette,
 * from gHairStyles. */
void CCreateASim_Hair_DrawStyles(CCreateASim_Hair *self) {
    u8 *style;
    s32 offset;

    offset = self->scrollPos * 3;
    style  = &gHairStyles + offset;
    CActorSprite_SetResource(self->styleIcon0, self->iconFileBase + style[0] * 8);
    if (style[1] == 0xFF) {
        *(s32 *) (self->accessoryIcon0 + 4) &= ~1;
    } else {
        CActorSprite_SetResource(self->accessoryIcon0, self->iconFileBase + style[1] * 8);
        Oam_LoadPaletteSlot(((u32) (*(s32 *) (self->accessoryIcon0 + 0x14) << 16)) >> 28, self->paletteBase + style[2] * 2);
        *(s32 *) (self->accessoryIcon0 + 4) |= 1;
    }

    offset = (self->scrollPos + 1) * 3;
    style  = &gHairStyles + offset;
    CActorSprite_SetResource(self->styleIcon1, self->iconFileBase + style[0] * 8);
    if (style[1] == 0xFF) {
        *(s32 *) (self->accessoryIcon1 + 4) &= ~1;
    } else {
        CActorSprite_SetResource(self->accessoryIcon1, self->iconFileBase + style[1] * 8);
        Oam_LoadPaletteSlot(((u32) (*(s32 *) (self->accessoryIcon1 + 0x14) << 16)) >> 28, self->paletteBase + style[2] * 2);
        *(s32 *) (self->accessoryIcon1 + 4) |= 1;
    }

    style = &gHairStyles + 0x1B + self->scrollPos * 3;
    CActorSprite_SetResource(self->styleIcon2, self->iconFileBase + style[0] * 8);
    if (style[1] == 0xFF) {
        *(s32 *) (self->accessoryIcon2 + 4) &= ~1;
    } else {
        CActorSprite_SetResource(self->accessoryIcon2, self->iconFileBase + style[1] * 8);
        Oam_LoadPaletteSlot(((u32) (*(s32 *) (self->accessoryIcon2 + 0x14) << 16)) >> 28, self->paletteBase + style[2] * 2);
        *(s32 *) (self->accessoryIcon2 + 4) |= 1;
    }

    style = &gHairStyles + 0x1B + (self->scrollPos + 1) * 3;
    CActorSprite_SetResource(self->styleIcon3, self->iconFileBase + style[0] * 8);
    if (style[1] == 0xFF) {
        *(s32 *) (self->accessoryIcon3 + 4) &= ~1;
        return;
    }
    CActorSprite_SetResource(self->accessoryIcon3, self->iconFileBase + style[1] * 8);
    Oam_LoadPaletteSlot(((u32) (*(s32 *) (self->accessoryIcon3 + 0x14) << 16)) >> 28, self->paletteBase + style[2] * 2);
    *(s32 *) (self->accessoryIcon3 + 4) |= 1;
}
