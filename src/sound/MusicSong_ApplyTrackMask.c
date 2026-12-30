/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u8 f : 2;
    u8 rest : 6;
} B1;
typedef struct {
    u8 v;
    u8 pad[0x23];
} E;
typedef struct {
    u8 pad[0x3b];
    u8 id;
    u8 pad2[6];
    E e[32];
} G;
typedef struct {
    u8 pad[0xe];
    u8 v[8][4];
} P;
extern G *gMusicModule;
extern u8 gSoundMixer[];
extern s32 gSoftwareVoices[];

/* Restores or cuts the volume of the player's 32 channels according to the 8-track mask (+2) of state trackState,
 * each track taking 4 channels. */
void MusicSong_ApplyTrackMask(P *trackState) {
    s32 i, j;
    for (i = 0; i < 8; i++) {
        if (((u8 *) trackState)[2] & (1 << i)) {
            for (j = 0; j < 4; j++) {
                gMusicModule->e[i * 4 + j].v = trackState->v[i][j];
            }
        } else {
            for (j = 0; j < 4; j++) {
                gMusicModule->e[i * 4 + j].v = 0;
            }
        }
    }
    for (i = gSoundMixer[0x10] - 1; i >= 0; i--) {
        if (gMusicModule->id == gSoundMixer[i + 0x634] && *(s32 *) ((u8 *) gSoftwareVoices + i * 0x18) != 0) {
            B1 *dirtyBits = (B1 *) ((u8 *) gMusicModule + 0x94d + i * 0x20);
            dirtyBits->f  = (u8) (dirtyBits->f | 2);
        }
    }
}
