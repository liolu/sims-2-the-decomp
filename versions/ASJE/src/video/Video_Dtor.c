/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Unk02048f7c {
    u8 unk0;
    u8 unk1[0xF];
    void *unk10;
    s32 unk14;
    void *unk18;
    s32 unk1C;
} Unk02048f7c;

void Mem_Free(void *);
void BinkClose(void *);
void Sound_ReleaseVideoChannels(void);

/* Destructor of the global Bink video player: closes the video and releases its resources. */
Unk02048f7c *Video_Dtor(Unk02048f7c *player) {
    if (player->unk10 != NULL) {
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
    }
    return player;
}
