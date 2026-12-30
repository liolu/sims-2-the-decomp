/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK Bubble_SetPosition();
M2C_UNK Bubble_LoadImage();

/* Updates bubble bubble of the actor actor: remaining duration (+8), position above the head, type 1 blinking and
 * visibility. */
void Bubble_Update(Bubble *bubble, CActor *actor) {
    s32 visible;
    u16 timeLeft;
    u16 blink;
    void *model;
    void *modelObj;

    if (((u32) (bubble->flags << 0x1F) >> 0x1F) != 1) {
        return;
    }
    timeLeft = bubble->duration;
    if (timeLeft != 0) {
        bubble->duration = (u16) (timeLeft - 1);
        if (bubble->duration == 0) {
            if (((u32) (bubble->flags << 0x1F) >> 0x1F) != 1) {
                return;
            }
            model = bubble->model;
            if (model != NULL) {
                if (model != NULL) {
                    M2C_FIELD(M2C_FIELD(model, void **, 0), M2C_UNK(**)(void *), 4)(model);
                }
                bubble->model = NULL;
            }
            bubble->flags = (u16) (bubble->flags & ~1);
            return;
        }
    }
    Bubble_SetPosition(bubble, (u8 *) &actor->pos.x);
    if (((u32) (bubble->flags << 0x1B) >> 0x1C) == 1) {
        bubble->blinkTimer = (u16) (bubble->blinkTimer - 1);
        blink              = bubble->blinkTimer;
        if (blink == 0) {
            bubble->blinkTimer = 0x10U;
            Bubble_LoadImage(bubble);
        } else if (blink == 8) {
            Bubble_LoadImage(bubble);
        }
    }
    modelObj = bubble->model;
    if ((actor->flags & 1) == 1) {
        visible = 1;
    } else {
        visible = 0;
    }
    if (visible != 0) {
        M2C_FIELD(modelObj, s32 *, 4) = (s32) (M2C_FIELD(modelObj, s32 *, 4) | 1);
        return;
    }
    M2C_FIELD(modelObj, s32 *, 4) = (s32) (M2C_FIELD(modelObj, s32 *, 4) & ~1);
}
