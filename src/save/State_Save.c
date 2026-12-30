/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

extern GameWorld *gWorld;
extern s32 gLoadSave;
extern s32 gSaveSlots;

void State_WriteSaveHeader(void *o, void *p);
void Save_WriteBytes(void *p, s32 n);
void Clothing_WriteToSave(void *p);
void Player_WriteSave(void *p);
void Goal_WriteSave(void *p);
void Hotel_WriteSave(void *p);
void Npc_WriteConversationSave(void *p);
void Npc_WriteSave(void *p);
void Sanity_WriteSave(void *p);
void Money_WriteSave(void *p);
void Phone_WriteToSave(void *p);
void Treasure_WriteCharge(void *p);
void Bills_WriteSave(void *p);
void Dust_WriteToSave(void *p);
void Fire_WriteToSave(void *p);
void Ick_WriteSave(void *p);
void Weather_WriteSave(void *p);

/* Writes the whole game into the save buffer: room (+0x50) and position (+0x44), a 0x30-byte header, then each
 * State block, ending with 0x075BCD15. */
void State_Save(GameState *state) {
    volatile s32 fr[4];
    s32 *playerPos;
    s32 i;
    s32 coord;
    u8 *block;

    state->savedRoom                              = (u8) * (s32 *) &gWorld->roomId;
    playerPos                                     = *(s32 **) ((u8 *) ((s32) gWorld) + 0xf8);
    coord                                         = playerPos[0x78 / 4];
    playerPos                                     = (s32 *) ((u8 *) playerPos + 0x78);
    fr[1]                                         = coord;
    *(volatile s32 *) ((u8 *) &state->savedPos.x) = coord;
    coord                                         = playerPos[1];
    fr[2]                                         = coord;
    *(volatile s32 *) ((u8 *) &state->savedPos.y) = coord;
    coord                                         = playerPos[2];
    fr[3]                                         = coord;
    *(volatile s32 *) ((u8 *) &state->savedPos.z) = coord;
    State_WriteSaveHeader(state, (u8 *) &gSaveSlots + *(s32 *) ((u8 *) &gLoadSave + 0xa4) * 0x30);
    Save_WriteBytes(state, 3);
    Save_WriteBytes((u8 *) state + 4, 7);
    Save_WriteBytes(state->storyFlags, 0xb);
    Save_WriteBytes((u8 *) state->specialItems, 4);
    Save_WriteBytes((u8 *) &state->unk_467C, 0x30);
    Save_WriteBytes(state->playerLook, 0x28);
    Clothing_WriteToSave((u8 *) state + 0xc);
    Player_WriteSave(state->player);
    Goal_WriteSave((u8 *) &state->mission);
    Hotel_WriteSave(state->hotel);
    Npc_WriteConversationSave(state->conversations);
    Npc_WriteSave(state->npcs);
    Sanity_WriteSave((u8 *) &state->sanity);
    Money_WriteSave((u8 *) &state->money);
    Phone_WriteToSave((u8 *) &state->unk_3030);
    Treasure_WriteCharge((u8 *) state + 0x31c8);
    Bills_WriteSave((u8 *) state + 0x41e4);
    Dust_WriteToSave((u8 *) state + 0x4530);
    Fire_WriteToSave((u8 *) state + 0x4620);
    Ick_WriteSave((u8 *) state + 0x45e4);
    Weather_WriteSave((u8 *) state + 0x4648);
    i     = 0;
    block = (u8 *) state + 0x46dc;
    do {
        Save_WriteBytes(block, 0x40);
        i     = i + 1;
        block = block + 0x40;
    } while (i < 3);
    fr[0] = 0x75bcd15;
    Save_WriteBytes(fr, 4);
}
