/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

void CActorSprite_SetText(s32, void *);
void Mem_Set(void *, s32, s32);
void Text_SetFont(s32, s32, s32);
void *Text_GetString(s32);
void strcpy(void *, void *);

extern GameState *gState;

/* Shows both names: player and "Opponent" (text 0x7E7) locally, or the names received from the wireless session;
 * copies them to +0x308 and +0x320. */
void CPirateCards_DrawPlayerNames(CPirateCards *self) {
    u8 name[0x38];
    u8 *netName;

    Text_SetFont(0, 0, 0);
    Mem_Set(name, 0, 0x32);
    if (self->netRole == 0) {
        strcpy(name, gState->playerName);
    } else {
        netName = gState->wirelessSession;
        netName = (u8 *) ((s32) netName + 0x220);
        netName = (u8 *) ((s32) netName + 0x14);
        strcpy(name, netName);
    }
    strcpy((u8 *) self + 0x308, name);
    CActorSprite_SetText(self->playerNameText, name);
    if (self->netRole == 0) {
        strcpy(name, Text_GetString(0x7E7));
    } else {
        netName = gState->wirelessSession;
        netName = (u8 *) ((s32) netName + 0x26c);
        netName = (u8 *) ((s32) netName + 0x14);
        strcpy(name, netName);
    }
    strcpy((u8 *) self + 0x320, name);
    CActorSprite_SetText(self->opponentNameText, name);
    self->namesDirty = 0;
}
