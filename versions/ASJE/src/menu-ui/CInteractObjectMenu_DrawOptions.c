/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"
s32 Text_DrawLine(s32, M2C_UNK, M2C_UNK, M2C_UNK *, s32);
M2C_UNK *Npc_GetName(s32);
s32 Npc_GetConversation(s32, u16);
M2C_UNK sprintf(M2C_UNK *, M2C_UNK *);
extern M2C_UNK data_021326c4;
extern M2C_UNK data_021326cc;
extern M2C_UNK data_021326e0;
extern M2C_UNK data_021326ec;
extern GameState *gState;

/* Writes the menu lines: the character name or "Object", then "Interact Mission"if available,"Interact"and"Exit". */
void CInteractObjectMenu_DrawOptions(CInteractObjectMenu *self) {
    M2C_UNK label[16];
    s32 exitCursor;
    s32 textCursor;
    CActor *target;
    CActor *npcActor;
    target = self->targetActor;
    if (target->type == 2) {
        textCursor = Text_DrawLine(
            1, 0x28, 0x28, Npc_GetName((M2C_FIELD(((void *) target), u16 *, 0xA) * 0x2C) + (((s32) gState) + 0x21DC)), 0);
    } else {
        sprintf(label, &data_021326c4);
        textCursor = Text_DrawLine(1, 0x28, 0x28, label, 0);
    }
    npcActor = self->targetActor;
    if ((npcActor->type == 2) &&
        (Npc_GetConversation(((s32) gState) + 0x2FA4, M2C_FIELD(((void *) npcActor), u16 *, 0xA)) != 0xD8)) {
        self->hasMission = 1;
        sprintf(label, &data_021326cc);
        textCursor = Text_DrawLine(textCursor, 0x28, 0x3C, label, 0);
    }
    sprintf(label, &data_021326e0);
    exitCursor = Text_DrawLine(textCursor, 0x28, 0x50, label, 0);
    sprintf(label, &data_021326ec);
    Text_DrawLine(exitCursor, 0x28, 0x64, label, 0);
}
