/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

typedef struct {
    s32 v[6];
} W6;

extern u8 data_ov003_02150724;
extern u8 data_ov003_0215073c;

void CActorSprite_SetResource(s32, s32);

/* Refreshes the six visible clothing icons (two rows of three) from the category at +0x14, the scroll at +0x16 and
 * the sex. */
void CCreateASim_Threads_DrawIcons(CCreateASim_Threads *self) {
    W6 maleBases;
    W6 femaleBases;
    u8 itemIcon;
    s32 iconBase;
    s32 itemIndex;
    s32 slotIndex;
    s32 category;

    itemIndex = self->scrollPos;
    slotIndex = 0;
    do {
        category = self->category;
        if ((u32) category <= 1) {
            if (slotIndex == 3) {
                itemIndex = ((u32) * (u16 *) (self->categories + category * 8 + 4) >> 1) + itemIndex - slotIndex;
            }
            itemIcon = *((u8 *) (*(s32 *) (self->categories + category * 8)) + (slotIndex + itemIndex) * 6);
        } else {
            s32 r3 = category - 2;
            if (slotIndex == 3) {
                itemIndex = ((u32) * (u16 *) (self->categories + r3 * 8 + 0x14) >> 1) + itemIndex - slotIndex;
            }
            itemIcon = *((u8 *) (*(s32 *) (self->categories + r3 * 8 + 0x10)) + (slotIndex + itemIndex) * 12);
        }
        maleBases   = *(W6 *) &data_ov003_0215073c;
        femaleBases = *(W6 *) &data_ov003_02150724;
        iconBase    = maleBases.v[category];
        if (*(u16 *) (self->menu + 0x76) == 1) {
            iconBase = femaleBases.v[category];
        }
        category = slotIndex + 9;
        CActorSprite_SetResource(((s32 *) self->sprites)[category], iconBase + itemIcon * 8);
        slotIndex += 1;
    } while (slotIndex < 6);
}
