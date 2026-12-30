/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

typedef struct Menu0206fcf4 {
    u8 unk0[0x1C];
    s32 count;
    s32 unk20;
    s32 selected;
} Menu0206fcf4;

s32 Sound_Play(s32);
void CActorSprite_SetFrame(void *, s32);
void GPMenu_CTabRelations_ShowNpc(Menu0206fcf4 *);

/* Touch on an arrow of the Relations tab: goes to the previous or next character and waits 10 frames before
 * repeating. */
void GPMenu_CButtonArrow_OnTouchStart(GPMenu_CButtonArrow *self) {
    Menu0206fcf4 *menu;
    u16 direction;
    if (((u32) self->flags & 1) == 1) {
        Sound_Play(0x161);
    }
    CActorSprite_SetFrame(self, 1);
    menu      = (Menu0206fcf4 *) self->scale.x;
    direction = self->id;
    if (menu->count != 0) {
        if (direction == 0) {
            menu->selected--;
        } else {
            menu->selected++;
        }
        if (menu->selected < 0) {
            menu->selected = 0;
        } else if (menu->selected >= menu->count) {
            menu->selected = menu->count - 1;
        } else {
            GPMenu_CTabRelations_ShowNpc(menu);
        }
    }
    self->scale.y = 10;
}
