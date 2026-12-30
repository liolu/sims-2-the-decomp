/* compiler: 1.2/sp2p3  */
/* func_020acfe4 from sims-2-the/src/auto/func_020acfe4.cpp (same code in another game of this workspace), reused by
 * tools/donor_match.py */
typedef unsigned char u8;
typedef long s32;
typedef unsigned long u32;
typedef struct {
    u8 pad[0x19];
    u8 f19;
} A;
typedef struct {
    u8 pad[0x8c];
    u8 f8c;
} B;
typedef struct {
    u8 pad[0xfc];
    B **list;
    u32 *arr;
    s32 f104;
} O;
extern "C" {
extern s32 gScreen;
extern u32 data_027e0004;
extern A *gGame;
extern u8 data_0212593c[];
extern void Game_OpenMenu(A *, s32, s32, s32, s32, s32);
extern void Sound_Play(s32);
extern void CMusicSaveMenu_SaveToSlot(O *, s32);
extern s32 Keyboard_Update(void *);
extern void CActorSprite_SetResource(u32, void *);
extern void CActorSprite_SetPaletteSlot(u32, s32);

/* Handles the three slots, the cancel button (back to the mixer) and the keys of the name input keyboard. */
void CMusicSaveMenu_Update(O *self) {
    s32 zero;
    s32 clicked;
    if (data_027e0004 & (0x20 << gScreen)) {
        return;
    }
    zero       = 0;
    clicked    = gGame->f19;
    gGame->f19 = zero;
    if (clicked != 0) {
        Game_OpenMenu(gGame, 0x12, 1, 2, self->f104, zero);
        return;
    }
    clicked            = self->list[0]->f8c;
    self->list[0]->f8c = zero;
    if (clicked != 0) {
        Sound_Play(0x159);
        CMusicSaveMenu_SaveToSlot(self, 0);
        return;
    }
    clicked            = self->list[1]->f8c;
    self->list[1]->f8c = zero;
    if (clicked != 0) {
        Sound_Play(0x159);
        CMusicSaveMenu_SaveToSlot(self, 1);
        return;
    }
    clicked            = self->list[2]->f8c;
    self->list[2]->f8c = zero;
    if (clicked != 0) {
        Sound_Play(0x159);
        CMusicSaveMenu_SaveToSlot(self, 2);
        return;
    }
    clicked            = self->list[3]->f8c;
    self->list[3]->f8c = zero;
    if (clicked != 0) {
        Sound_Play(0x160);
        Game_OpenMenu(gGame, 0x12, 1, 2, self->f104, 0);
        return;
    }
    s32 key = Keyboard_Update((u8 *) self + 0x2c);
    switch (key) {
        case 0xc37:
        case 0xc38:
        case 0xc39: {
            s32 i        = 0;
            u8 *iconData = data_0212593c;
            do {
                if (i == key + (s32) 0xfffff3c9) {
                    CActorSprite_SetResource(self->arr[i], iconData + 8);
                    CActorSprite_SetPaletteSlot(self->arr[i], 2);
                } else {
                    CActorSprite_SetResource(self->arr[i], iconData);
                    CActorSprite_SetPaletteSlot(self->arr[i], 1);
                }
                i++;
                iconData += 0x10;
            } while (i < 3);
            break;
        }
        case 0xc3a:
        case 0xc3b:
        default:
            break;
    }
}
}
