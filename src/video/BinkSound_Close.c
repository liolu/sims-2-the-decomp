#include "m2c.h"
M2C_UNK BinkSound_StopChannels(void *);
M2C_UNK BinkSound_FreeChannels(void *);
M2C_UNK radfree(void *);

typedef struct Func020db0f4Obj {
    u8 unk_00[0x18];
    void (*unk_18)(struct Func020db0f4Obj *, s32);
    u8 unk_1C[0x78];
    void *unk_94;
} Func020db0f4Obj;

/* Closes a Bink sound track: mutes it, stops channels and alarm, gives them back to the game, then frees the
 * buffer. */
void BinkSound_Close(u8 *track) {
    Func020db0f4Obj *snd = (Func020db0f4Obj *) track;

    snd->unk_18(snd, 0);
    BinkSound_StopChannels(snd);
    BinkSound_FreeChannels(snd);
    radfree(snd->unk_94);
}
