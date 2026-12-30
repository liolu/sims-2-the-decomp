/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

void Sound_Play(s32 id);
s32 CTextConversationMenu_ShowNextLine(u8 *a);
void State_SetInputLock(s32 a, s32 b, s32 c);
s32 Hotel_IsStatueOfferingActive(s32 p);
s32 State_GetFlag(s32 a, s32 b);
void CControllerManager_SendMessage(s32 p, s32 a, s32 b, s32 c);
void Game_OpenMenu(s32 p, s32 a, s32 b, s32 c, s32 d, s32 e);
void Actor_PlayAnim(s32 p, s32 a, s32 b, s32 c, s32 d);

extern u8 *gPad;
extern u8 *gState;
extern u8 *gGame;
extern GameWorld *gWorld;

/* Moves to the next line with the A button or the on-screen button. At the end, gives back the controls, releases
 * the character and returns to menu 0xC. */
void CTextConversationMenu_Update(CTextConversationMenu *self) {
    u8 *button;
    u8 *player;
    u8 clicked;

    if ((*(u16 *) (gPad + 6) & 1) != 0 || (clicked = (self->nextButton)[0x8C], (self->nextButton)[0x8C] = 0, clicked != 0)) {
        Sound_Play(0x162);
        if ((*(u16 *) (gPad + 6) & 1) != 0) {
            button = self->nextButton;
            ((void (*)(u8 *, s32))(*(u32 **) button)[9])(button, 1);
            self->buttonHeld = 1;
        }
        if (CTextConversationMenu_ShowNextLine(((u8 *) self)) == 1) {
            if (self->blockedActor != 0) {
                State_SetInputLock(self->blockedActor, 0, 0);
            }
            if (self->speakerActor != 0 && self->onPhone != 1) {
                if (self->npcId != 0xD || Hotel_IsStatueOfferingActive((s32) (((GameState *) gState)->hotel)) != 0 ||
                    State_GetFlag((s32) gState, 0x26) == 0) {
                    CControllerManager_SendMessage(self->speakerActor + 0x128, 2, 0, 2);
                }
            }
            if (*(s32 *) ((CPopupManager *) gGame)->requestBottom == 0x32) {
                Game_OpenMenu((s32) gGame, 0xC, 1, 0, 0, 0);
            }
        }
    }
    if (self->buttonHeld != 0) {
        if ((*(u16 *) (gPad + 8) & 1) != 0) {
            button = self->nextButton;
            ((void (*)(u8 *, s32))(*(u32 **) button)[9])(button, 0);
            self->buttonHeld = 0;
        }
    }
    if (self->onPhone != 1) {
        return;
    }
    player = *(u8 **) (((u8 *) gWorld) + 0xF8);
    if (((u32) (((CActor *) player)->unk_1F8 << 31) >> 31) != 1) {
        return;
    }
    Actor_PlayAnim((s32) player, 0x25, 1, 1, 0);
}
