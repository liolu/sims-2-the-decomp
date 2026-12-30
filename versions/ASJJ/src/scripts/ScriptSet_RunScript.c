/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 gScriptOpSizes[];
void Script_RunCommand(u32, u32, s32);

typedef struct {
    u8 *str;
    s32 x;
} Line;

typedef struct {
    u32 font;
    u32 f4;
    Line *lines;
    u8 pad[0xe];
    u16 count;
    u8 pad2[6];
    u8 flag;
} T;

/* Runs all the commands of script scriptNumber (from 1); the parameter size comes from gScriptOpSizes. */
void ScriptSet_RunScript(T *scriptSet, u32 scriptNumber) {
    u32 context;
    u8 *bytecode;
    u8 commandCount;
    s32 argsPtr;
    u8 k;
    u8 opcode;
    u16 i;
    Line *l;

    if (scriptSet->count == 0) {
        return;
    }
    if (scriptSet->flag == 1 && scriptNumber <= 1) {
        return;
    }
    i = scriptNumber - 1;
    if (scriptSet->flag == 0) {
        scriptSet->flag = 1;
        i               = 0;
    }
    if (i >= scriptSet->count) {
        return;
    }
    context      = scriptSet->font;
    l            = &scriptSet->lines[i];
    bytecode     = l->str;
    commandCount = *bytecode++;
    argsPtr      = l->x;
    for (k = 0; k < commandCount; k++) {
        opcode = *bytecode++;
        Script_RunCommand(opcode, context, argsPtr);
        argsPtr += gScriptOpSizes[opcode];
    }
}
