/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Unk02048b7c {
    u8 unk0;
    u8 unk1[0xF];
    void *unk10;
    s32 unk14;
    void *unk18;
    s32 unk1C;
} Unk02048b7c;

void Mem_Free(void *);
void BinkClose(void *);
void Sound_ReleaseVideoChannels(void);

/* Closes the current Bink video and frees its buffers. */
s32 Video_Close(Unk02048b7c *player) {
    if (player->unk18 != NULL) {
        if (player->unk0 == 0) {
            Mem_Free(player->unk18);
        }
        player->unk18 = NULL;
    }
    if (player->unk10 != NULL) {
        BinkClose(player->unk10);
        player->unk10 = NULL;
    }
    Sound_ReleaseVideoChannels();
    player->unk1C = 0;
    return 1;
}
