/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

typedef struct {
    u16 v;
} H16;

void Bg_ClearMapRect(s32, s32, s32, s32, s32);
s32 Goal_IsUnlocked(s32, s32);
s32 Goal_IsCompleted(s32, s32);
void Text_SetLayer(H16);
void Text_SetFont(s32, s32, s32);
void *Text_GetString(s32);
void Text_DrawLine(s32, s32, s32, void *, s32);
void Text_DrawWrapped(s32, s32, s32, s32, void *, s32);
extern GameState *gState;
extern u8 data_ov006_0214ac20;
extern u8 data_ov006_0214ac24;
extern u16 data_ov006_0214aaa8;

/* Selects pocket item pocketIndex (-1 = none): frame, name and description; blocks quest items, except for their
 * recipient (e.g. 0x4E for NPC 0x15). */
void CGiveGiftMenu_SelectPocket(CGiveGiftMenu *self, s32 pocketIndex) {
    s32 npcId;
    s32 itemId;
    s32 item;
    void *text;
    GameState *state;
    volatile s32 fr[3];
    s32 coord;

    if (pocketIndex == self->selectedPocket) {
        return;
    }
    self->selectedPocket = pocketIndex;
    Bg_ClearMapRect(0, 0, 0x12, 0x20, 6);
    if (self->selectedPocket != -1) {
        state = gState;
        item  = *(u16 *) ((u8 *) state + self->selectedPocket * 2 + 0x28);
        if (item == 0x4e) {
            npcId = self->recipient->id;
            if (npcId != 0x15) {
                goto cf4;
            }
        }
        if (item == 0x52) {
            npcId = self->recipient->id;
            if (npcId != 4) {
                goto cf4;
            }
        }
        if (item == 0x4d) {
            npcId = self->recipient->id;
            if (npcId != 4) {
                goto cf4;
            }
        }
        if (item == 0x50) {
            npcId = self->recipient->id;
            if (npcId != 0xe) {
                goto cf4;
            }
        }
        if ((u16) (item + 0xfed3) <= 2) {
            npcId = self->recipient->id;
            if (npcId == 6) {
                if (Goal_IsUnlocked((s32) ((u8 *) &state->mission), 0x11) != 0) {
                    if (Goal_IsCompleted((s32) ((u8 *) &gState->mission), 0x11) == 0) {
                        goto cf4;
                    }
                }
            }
        }
        state  = gState;
        itemId = *(u16 *) ((u8 *) state + self->selectedPocket * 2 + 0x28);
        if (itemId == 0x4f || itemId == 0x51 || itemId == 0x27 || itemId == 0x22 || itemId == 0x24) {
            goto cf4;
        }
        if (itemId == 0x26) {
            goto cf4;
        }
        goto d08;
    cf4:
        *(u8 *) (*(u8 **) ((u8 *) self + (self->selectedPocket << 2) + 0x34) + 0x94) = 1;
    d08:
        *(u32 *) (self->frameSprite + 4) |= 1;
        text                                = self->frameSprite;
        coord                               = *(s32 *) (&data_ov006_0214ac20 + self->selectedPocket * 8);
        fr[0]                               = coord;
        *(s32 *) (self->frameSprite + 0x50) = coord;
        coord                               = *(s32 *) (&data_ov006_0214ac24 + self->selectedPocket * 8);
        fr[1]                               = coord;
        *(s32 *) (self->frameSprite + 0x54) = coord;
        Text_SetLayer(*(H16 *) &data_ov006_0214aaa8);
        Text_SetFont(3, 0, 0);
        text = Text_GetString(0x1cf + *(u16 *) ((u8 *) gState + self->selectedPocket * 2 + 0x28));
        Text_DrawLine(0x40, 0xa, 0x96, text, 0);
        Text_SetFont(0, 0, -1);
        text = Text_GetString(*(u16 *) ((u8 *) gState + self->selectedPocket * 2 + 0x28) + 0x336);
        Text_DrawWrapped(0x80, 0xa, 0xa5, 0xd0, text, 0);
    } else {
        *(u32 *) (self->frameSprite + 4) &= ~1;
    }
}
