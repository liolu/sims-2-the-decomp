#include "m2c.h"

typedef struct Func020480F0Obj {
    u8 unk_000[0xE38];
    s32 unk_E38;
} Func020480F0Obj;

/* Returns 1 if a message is waiting to be shown (text id at gGame+0xE38 differs from -1). */
s32 Game_HasPendingPopup(void *game) {
    Func020480F0Obj *popup = game;

    if (popup->unk_E38 != -1) {
        return 1;
    }
    return 0;
}
