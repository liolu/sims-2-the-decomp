/* compiler: 1.2/sp2p3 */
#include "m2c.h"
extern M2C_UNK gScriptOps;

/* Runs opcode command opcode (0 to 0x51) of the gScriptOps table with context context and parameters params. */
void Script_RunCommand(u32 opcode, M2C_UNK context, M2C_UNK params) {
    M2C_UNK (*f)(M2C_UNK, M2C_UNK);
    if (opcode >= 0x52U) {
        return;
    }
    f = *(M2C_UNK(**)(M2C_UNK, M2C_UNK))((u8 *) &gScriptOps + opcode * 4);
    if (f == NULL) {
        return;
    }
    f(context, params);
}
