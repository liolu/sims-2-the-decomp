/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

typedef struct Mode0208b078 {
    s32 unk0;
    s32 state;
} Mode0208b078;

typedef struct Child0208b078 {
    u8 unk0[0x130];
    s32 unk130;
} Child0208b078;

typedef struct Unk0208b078 {
    void *vtable;
    Child0208b078 *child;
} Unk0208b078;

extern u8 IInteractable_vtable[];
extern u8 *gGame;
void GPMenu_CCore_RemoveTarget(void *, Child0208b078 *);
void Mem_Delete(void *);

/* Deleting destructor: warns the GPMenu if it is open, clears the actor link +0x130, then frees the interaction's
 * memory. */
Unk0208b078 *IInteractable_DeletingDtor(Unk0208b078 *self) {
    CPopupManager *popup;
    self->vtable   = IInteractable_vtable;
    ((u8 *) popup) = gGame;
    if (self->child != NULL) {
        Mode0208b078 *menu = (Mode0208b078 *) popup->menuBottom;
        s32 menuType;
        if (menu != NULL) {
            menuType = menu->state;
        } else {
            menuType = 0x32;
        }
        if (menuType == 12) {
            GPMenu_CCore_RemoveTarget(menu, self->child);
        }
    }
    if (self->child != NULL) {
        self->child->unk130 = 0;
    }
    Mem_Delete(self);
    return self;
}
