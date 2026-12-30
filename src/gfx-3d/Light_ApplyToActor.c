/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

extern u8 gState;
extern GameWorld *gWorld;
extern u8 data_027e0004;
extern s32 Npc_HasQuest(void *, s32, s32);
extern u8 *Npc_FindQuest(void *, s32, s32);
extern void Light_SetDiscoLight(void *, s32);
extern void Light_ApplyPointLight(s32, s32, void *);
extern s32 Light_FindInRange(void *, s32, void *, void *);

/* Sets material light 3 from the lights near actor actor, or from the disco light during a party (flag 0x865). */
void Light_ApplyToActor(void *lightList, void *actor) {
    u32 slot;
    s32 light;
    s32 cursor;
    s32 *actorWords;
    s32 curRoom;
    s32 partyRoom;

    actorWords = (s32 *) actor;
    if (Npc_HasQuest(*(u8 **) &gState + 0x21dc, 0x865, -1) != 0) {
        curRoom   = gWorld->roomId;
        partyRoom = *(u16 *) (Npc_FindQuest(*(u8 **) &gState + 0x21dc, 0x865, -1) + 0x32);
        if (partyRoom != curRoom) {
            return;
        }
        Light_SetDiscoLight(lightList, 3);
        return;
    }
    if ((*(s32 *) &data_027e0004 & 8) == 8) {
        Light_SetDiscoLight(lightList, 3);
        return;
    }
    if ((actorWords[1] & 0x20000) == 0x20000 && actorWords[0x4e] != 0) {
        slot = 0;
        do {
            Light_ApplyPointLight(actorWords[slot + 0x4e], slot + 3, actorWords + 0x1e);
            slot = slot + 1;
        } while (actorWords[slot + 0x4e] != 0);
        return;
    }
    cursor = 0;
    light  = Light_FindInRange(lightList, 0, actorWords + 0x1e, &cursor);
    slot   = 3;
    while (light != 0 && slot <= 3) {
        Light_ApplyPointLight(light, slot, actorWords + 0x1e);
        if ((actorWords[1] & 0x20000) == 0x20000) {
            actorWords[slot + 0x4b] = light;
        }
        slot = slot + 1;
        if (slot <= 3) {
            light = Light_FindInRange(lightList, cursor, actorWords + 0x1e, &cursor);
        }
    }
}
