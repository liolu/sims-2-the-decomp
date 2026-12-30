/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK CControllerManager_SendMessage();
M2C_UNK CInteractableNPC_BuildActions();

/* Gives mood mood (0 neutral, 1 angry, 2 romantic, 3 sad, 4 loopy) to NPC npc, notifies its actor if notify = 1
 * and rebuilds its action list. */
void Npc_SetMood(NpcRecord *npc, u8 mood, s32 notify) {
    u8 newMood;
    u8 oldMood;
    IInteractable *menu;
    CActor *actor;

    oldMood   = npc->mood;
    npc->mood = mood;
    actor     = npc->actor;
    if (actor == NULL) {
        return;
    }
    if ((notify == 1) && ((newMood = npc->mood, (newMood != 0)) || (oldMood != 5))) {
        CControllerManager_SendMessage((u8 *) actor + 0x128, 0x5F, newMood, 2);
    }
    menu = actor->interactable;
    if (menu == NULL) {
        return;
    }
    menu->actionCount = 0;
    menu->insertIndex = 0;
    CInteractableNPC_BuildActions(actor->interactable, actor);
}
