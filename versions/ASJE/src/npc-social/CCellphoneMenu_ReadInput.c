/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK Sound_Play(s32);
extern void *gPad;
extern StylusState *gStylus;

/* Reads D-pad up, down, A and the three on-screen keys; sets +0x8F (up), +0x8E (down), +0x90 (confirm), or page 10
 * if the close cross is touched. */
void CCellphoneMenu_ReadInput(CCellphoneMenu *self) {
    s32 temp_r0;
    s32 temp_r1_2;
    s8 keyTimer;
    u16 pressed;
    u16 touchX;
    u16 touchY;
    void *temp_r1_3;
    void *temp_r1_4;
    void *temp_r2;
    void *temp_r2_10;
    void *temp_r2_11;
    void *temp_r2_12;
    void *temp_r2_13;
    void *temp_r2_14;
    void *temp_r2_15;
    void *temp_r2_16;
    void *temp_r2_17;
    void *temp_r2_18;
    void *temp_r2_2;
    void *temp_r2_3;
    void *temp_r2_4;
    void *temp_r2_5;
    void *temp_r2_6;
    void *temp_r2_7;
    void *temp_r2_8;
    void *temp_r2_9;

    self->downPressed = 0;
    self->okPressed   = 0;
    self->upPressed   = 0;
    pressed           = M2C_FIELD(gPad, u16 *, 6);
    if (pressed & 0x40) {
        Sound_Play(0x159);
        self->upPressed                = 1;
        temp_r2                        = self->upKeySprite;
        M2C_FIELD(temp_r2, s32 *, 4)   = (s32) (M2C_FIELD(temp_r2, s32 *, 4) & ~1);
        temp_r2_2                      = self->upKeyPressedSprite;
        M2C_FIELD(temp_r2_2, s32 *, 4) = (s32) (M2C_FIELD(temp_r2_2, s32 *, 4) | 1);
        self->keyTimer                 = 5;
        self->redraw                   = 1U;
    } else if (pressed & 0x80) {
        Sound_Play(0x159);
        self->downPressed              = 1;
        temp_r2_3                      = self->downKeySprite;
        M2C_FIELD(temp_r2_3, s32 *, 4) = (s32) (M2C_FIELD(temp_r2_3, s32 *, 4) & ~1);
        temp_r2_4                      = self->downKeyPressedSprite;
        M2C_FIELD(temp_r2_4, s32 *, 4) = (s32) (M2C_FIELD(temp_r2_4, s32 *, 4) | 1);
        self->keyTimer                 = 5;
        self->redraw                   = 1U;
    } else if (pressed & 1) {
        Sound_Play(0x159);
        self->okPressed                = 1;
        temp_r2_5                      = self->okKeySprite;
        M2C_FIELD(temp_r2_5, s32 *, 4) = (s32) (M2C_FIELD(temp_r2_5, s32 *, 4) & ~1);
        temp_r2_6                      = self->okKeyPressedSprite;
        M2C_FIELD(temp_r2_6, s32 *, 4) = (s32) (M2C_FIELD(temp_r2_6, s32 *, 4) | 1);
        self->keyTimer                 = 5;
        self->redraw                   = 1U;
    }
    if ((((u32) (gStylus->touching << 0x1B) >> 0x1F) != 0) && (self->redraw == 0)) {
        touchX    = gStylus->x;
        touchY    = gStylus->y;
        temp_r1_2 = touchX + 0x10;
        if ((temp_r1_2 >= 0xED) && (temp_r1_2 <= 0x10D)) {
            temp_r0 = touchY + 0x10;
            if ((temp_r0 >= 0x11) && (temp_r0 <= 0x31)) {
                self->page                     = 0xA;
                temp_r1_3                      = self->closeSprite;
                M2C_FIELD(temp_r1_3, s32 *, 4) = (s32) (M2C_FIELD(temp_r1_3, s32 *, 4) & ~1);
                temp_r1_4                      = self->closePressedSprite;
                M2C_FIELD(temp_r1_4, s32 *, 4) = (s32) (M2C_FIELD(temp_r1_4, s32 *, 4) | 1);
            }
        }
        if (((u32) touchX >= 8U) && ((u32) touchX <= 0x58U) && ((u32) touchY >= 0x88U) && ((u32) touchY <= 0xC4U)) {
            Sound_Play(0x159);
            self->upPressed                = 1;
            temp_r2_7                      = self->upKeySprite;
            M2C_FIELD(temp_r2_7, s32 *, 4) = (s32) (M2C_FIELD(temp_r2_7, s32 *, 4) & ~1);
            temp_r2_8                      = self->upKeyPressedSprite;
            M2C_FIELD(temp_r2_8, s32 *, 4) = (s32) (M2C_FIELD(temp_r2_8, s32 *, 4) | 1);
            self->keyTimer                 = 5;
            self->redraw                   = 1U;
        }
        if (((u32) touchX >= 0x58U) && ((u32) touchX <= 0xA8U) && ((u32) touchY >= 0x90U) && ((u32) touchY <= 0xCCU)) {
            Sound_Play(0x159);
            self->okPressed                 = 1;
            temp_r2_9                       = self->okKeySprite;
            M2C_FIELD(temp_r2_9, s32 *, 4)  = (s32) (M2C_FIELD(temp_r2_9, s32 *, 4) & ~1);
            temp_r2_10                      = self->okKeyPressedSprite;
            M2C_FIELD(temp_r2_10, s32 *, 4) = (s32) (M2C_FIELD(temp_r2_10, s32 *, 4) | 1);
            self->keyTimer                  = 5;
            self->redraw                    = 1U;
        }
        if (((u32) touchX >= 0xA8U) && ((u32) touchX <= 0xF8U) && ((u32) touchY >= 0x88U) && ((u32) touchY <= 0xC4U)) {
            Sound_Play(0x159);
            self->downPressed               = 1;
            temp_r2_11                      = self->downKeySprite;
            M2C_FIELD(temp_r2_11, s32 *, 4) = (s32) (M2C_FIELD(temp_r2_11, s32 *, 4) & ~1);
            temp_r2_12                      = self->downKeyPressedSprite;
            M2C_FIELD(temp_r2_12, s32 *, 4) = (s32) (M2C_FIELD(temp_r2_12, s32 *, 4) | 1);
            self->keyTimer                  = 5;
            self->redraw                    = 1U;
        }
    }
    if (self->keyTimer == 0) {
        temp_r2_13                      = self->upKeySprite;
        M2C_FIELD(temp_r2_13, s32 *, 4) = (s32) (M2C_FIELD(temp_r2_13, s32 *, 4) | 1);
        temp_r2_14                      = self->upKeyPressedSprite;
        M2C_FIELD(temp_r2_14, s32 *, 4) = (s32) (M2C_FIELD(temp_r2_14, s32 *, 4) & ~1);
        temp_r2_15                      = self->okKeySprite;
        M2C_FIELD(temp_r2_15, s32 *, 4) = (s32) (M2C_FIELD(temp_r2_15, s32 *, 4) | 1);
        temp_r2_16                      = self->okKeyPressedSprite;
        M2C_FIELD(temp_r2_16, s32 *, 4) = (s32) (M2C_FIELD(temp_r2_16, s32 *, 4) & ~1);
        temp_r2_17                      = self->downKeySprite;
        M2C_FIELD(temp_r2_17, s32 *, 4) = (s32) (M2C_FIELD(temp_r2_17, s32 *, 4) | 1);
        temp_r2_18                      = self->downKeyPressedSprite;
        M2C_FIELD(temp_r2_18, s32 *, 4) = (s32) (M2C_FIELD(temp_r2_18, s32 *, 4) & ~1);
        self->keyTimer                  = -1;
    }
    keyTimer = self->keyTimer;
    if ((s32) keyTimer > 0) {
        self->keyTimer = (s8) (keyTimer - 1);
    }
}
