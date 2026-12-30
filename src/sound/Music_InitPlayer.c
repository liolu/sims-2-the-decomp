/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK Mem_Set(M2C_UNK *, M2C_UNK, M2C_UNK);
s32 Mem_AllocRaw(s32, M2C_UNK, M2C_UNK);
extern s32 gMusicModule;
extern M2C_UNK gMusicPool;

/* Resets the state of the three module players and reserves 500,000 bytes (0x7A120) to load the music songs. */
void Music_InitPlayer(void) {
    Mem_Set(&gMusicPool, 0, 0x20);
    M2C_FIELD(&gMusicPool, s32 *, 4)    = Mem_AllocRaw(0x7A120, 3, 4);
    M2C_FIELD(&gMusicPool, s32 *, 0x14) = 0;
    M2C_FIELD(&gMusicPool, s32 *, 0x18) = 0x7A120;
    M2C_FIELD(&gMusicPool, s32 *, 0x1C) = 0;
    gMusicModule                        = 0;
}
