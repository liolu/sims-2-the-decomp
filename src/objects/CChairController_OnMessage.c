/* compiler: 1.2/sp2p3  */
#include "m2c.h"

s32 CChairController_StartClean(M2C_UNK, M2C_UNK);
s32 CChairController_StartLieDown(M2C_UNK, M2C_UNK);
s32 CChairController_StartUse(M2C_UNK, M2C_UNK);

/* Dispatches the furniture messages: 0xA use, 0xB lie down, 0xF clean; actor is the one acting. */
s32 CChairController_OnMessage(M2C_UNK arg0, s32 message, M2C_UNK actor) {
    switch (message) {                                 /* irregular */
        case 10:
            return CChairController_StartUse(arg0, actor);
        case 11:
            return CChairController_StartLieDown(arg0, actor);
        case 15:
            return CChairController_StartClean(arg0, actor);
        default:
            return 0;
    }
}
