/* compiler: 1.2/sp2p3 */
#include "m2c.h"

u32 Random_GetUpTo(u32 n);
void ScriptSet_RunScript(s32 a, u8 b);

typedef struct S {
    s32 x0;
    s32 x4;
} S;

/* Script command 0x32: runs at random one of the five scripts p0 to p4, zeros being skipped. */
void Script_OpRunRandomScript(S *context, volatile u8 *scriptIds) {
    u32 i = Random_GetUpTo(0x7FFF) % 5U;
    while (scriptIds[i] == 0) {
        i = (u16) (i - 1);
    }
    ScriptSet_RunScript(context->x4 + 0x24, scriptIds[i]);
}
