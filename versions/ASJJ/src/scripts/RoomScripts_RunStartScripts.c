/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 gScriptOpSizes[];

void Script_RunCommand(s32, s32, s32);

/* On entering a room, runs the first script of the common set, then that of the mission set. */
void RoomScripts_RunStartScripts(u8 *roomScripts) {
    s32 scriptBase;
    u8 *scriptSet;
    u8 *scriptTable;
    u8 *bytecode;
    u32 scriptIndex;
    u8 commandCount;
    s32 argsPtr;
    u8 k;
    u8 opcode;

    scriptSet = *(u8 **) (roomScripts + 4);
    if (*(u16 *) (scriptSet + 0x1A) != 0 && *(u8 *) (scriptSet + 0x22) != 1) {
        scriptIndex = 0xFFFF;
        if (*(u8 *) (scriptSet + 0x22) == 0) {
            *(u8 *) (scriptSet + 0x22) = 1;
            scriptIndex                = 0;
        }
        if (scriptIndex < *(u16 *) (scriptSet + 0x1A)) {
            scriptTable  = *(u8 **) (scriptSet + 8);
            scriptBase   = *(s32 *) scriptSet;
            bytecode     = *(u8 **) (scriptTable + scriptIndex * 8);
            commandCount = *bytecode;
            argsPtr      = *(s32 *) (scriptTable + scriptIndex * 8 + 4);
            bytecode     = bytecode + 1;
            k            = 0;
            if (k < commandCount) {
                do {
                    opcode   = *bytecode;
                    bytecode = bytecode + 1;
                    Script_RunCommand(opcode, scriptBase, argsPtr);
                    argsPtr += gScriptOpSizes[opcode];
                    k++;
                } while (k < commandCount);
            }
        }
    }
    scriptSet = *(u8 **) (roomScripts + 4) + 0x24;
    if (*(u16 *) (scriptSet + 0x1A) != 0 && *(u8 *) (scriptSet + 0x22) != 1) {
        scriptIndex = 0xFFFF;
        if (*(u8 *) (scriptSet + 0x22) == 0) {
            *(u8 *) (scriptSet + 0x22) = 1;
            scriptIndex                = 0;
        }
        if (scriptIndex < *(u16 *) (scriptSet + 0x1A)) {
            scriptTable  = *(u8 **) (scriptSet + 8);
            scriptBase   = *(s32 *) scriptSet;
            bytecode     = *(u8 **) (scriptTable + scriptIndex * 8);
            commandCount = *bytecode;
            argsPtr      = *(s32 *) (scriptTable + scriptIndex * 8 + 4);
            bytecode     = bytecode + 1;
            k            = 0;
            if (k < commandCount) {
                do {
                    opcode   = *bytecode;
                    bytecode = bytecode + 1;
                    Script_RunCommand(opcode, scriptBase, argsPtr);
                    argsPtr += gScriptOpSizes[opcode];
                    k++;
                } while (k < commandCount);
            }
        }
    }
}
