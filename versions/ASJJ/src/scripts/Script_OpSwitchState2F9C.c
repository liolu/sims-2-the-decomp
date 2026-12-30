/* compiler: 1.2/sp2p3  */
#include "game.h"
#include "m2c.h"

M2C_UNK ScriptSet_SpawnGroup(s32, u8);
M2C_UNK ScriptSet_RunScript(s32, u8);
extern GameState *gState;

/* Script command 0x3D: runs one of ten group/script pairs according to the value 0 to 9 of State+0x2FA4. */
void Script_OpSwitchState2F9C(void *context, void *params) {
    u8 choice;
    u8 groupId;
    u8 scriptId;

    groupId  = 0;
    choice   = gState->unk_2FA4;
    scriptId = 0;
    switch (choice) {
        default:
            break;
        case 0:
            groupId  = M2C_FIELD(params, u8 *, 0);
            scriptId = M2C_FIELD(params, u8 *, 1);
            break;
        case 1:
            groupId  = M2C_FIELD(params, u8 *, 2);
            scriptId = M2C_FIELD(params, u8 *, 3);
            break;
        case 2:
            groupId  = M2C_FIELD(params, u8 *, 4);
            scriptId = M2C_FIELD(params, u8 *, 5);
            break;
        case 3:
            groupId  = M2C_FIELD(params, u8 *, 6);
            scriptId = M2C_FIELD(params, u8 *, 7);
            break;
        case 4:
            groupId  = M2C_FIELD(params, u8 *, 8);
            scriptId = M2C_FIELD(params, u8 *, 9);
            break;
        case 5:
            groupId  = M2C_FIELD(params, u8 *, 0xA);
            scriptId = M2C_FIELD(params, u8 *, 0xB);
            break;
        case 6:
            groupId  = M2C_FIELD(params, u8 *, 0xC);
            scriptId = M2C_FIELD(params, u8 *, 0xD);
            break;
        case 7:
            groupId  = M2C_FIELD(params, u8 *, 0xE);
            scriptId = M2C_FIELD(params, u8 *, 0xF);
            break;
        case 8:
            groupId  = M2C_FIELD(params, u8 *, 0x10);
            scriptId = M2C_FIELD(params, u8 *, 0x11);
            break;
        case 9:
            groupId  = M2C_FIELD(params, u8 *, 0x12);
            scriptId = M2C_FIELD(params, u8 *, 0x13);
            break;
    }
    ScriptSet_SpawnGroup(M2C_FIELD(context, s32 *, 4) + 0x24, groupId);
    ScriptSet_RunScript(M2C_FIELD(context, s32 *, 4) + 0x24, scriptId);
}
