/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

typedef struct {
    s32 a, b, c;
} W3;

void Music_StopAll(void);
void Music_Play(s32);
void Music_ResetChannel(s32);
s32 _s32_div_f(s32, s32);
void MusicSong_BuildPatterns(void *, s32);
extern u8 gMusicPool;

/* Starts song +0x946, replaces one of its instruments with the player's sound, rebuilds its patterns, computes a
 * tick duration and rounds the tempo to a multiple of 5. */
void CMusicGame_LoadSong(void *self) {
    u8 *game = (u8 *) self;
    s32 k;
    s32 i;
    s32 m;
    s32 j;
    u8 *songPlayer;
    u8 *d;
    u8 *instrumentData;
    u8 *sampleTable;
    u8 *sampleEntry;
    s32 x;

    Music_StopAll();
    Music_Play(((CMusicGame *) game)->songDataId);
    ((CMusicGame *) game)->player = *(u8 **) ((u8 *) &gMusicPool + 8);
    for (i = *(u8 *) (((CMusicGame *) game)->player + 0x26); i < 0x40; i++) {
        Music_ResetChannel((u8) i);
    }
    for (i = 0, k = 0; i < 3; i++) {
        songPlayer = ((CMusicGame *) game)->player;
        if (i + 0x20 >= *(u8 *) (songPlayer + 0x26)) {
            *(u8 *) (songPlayer + 0x4C2 + k) = 0x40;
        }
        k += 0x24;
    }
    *(u8 *) (((CMusicGame *) game)->player + 0x26) = 0x40;
    ((CMusicGame *) game)->mixerFlags              = ((CMusicGame *) game)->mixerFlags & ~0x10;
    ((CMusicGame *) game)->unk_8BC                 = _s32_div_f(0x9C4, *(u8 *) (((CMusicGame *) game)->player + 0x2D));
    for (j = 0, m = 0; j < 0x20; j++) {
        *(u8 *) (game + 0x8EE + j) = *(u8 *) (((CMusicGame *) game)->player + 0x42 + m);
        m += 0x24;
    }
    if (((CMusicGame *) game)->gameMode == 0) {
        songPlayer                       = ((CMusicGame *) game)->player;
        d                                = *(u8 **) songPlayer;
        ((CMusicGame *) game)->unk_9F0   = *(s32 *) (d + 0x24);
        instrumentData                   = d + 0x24;
        ((CMusicGame *) game)->unk_9F4   = instrumentData[4];
        ((CMusicGame *) game)->unk_9F5   = instrumentData[5];
        ((CMusicGame *) game)->unk_9F6   = instrumentData[6];
        ((CMusicGame *) game)->unk_9F7   = instrumentData[7];
        ((CMusicGame *) game)->unk_9F8   = *(s32 *) (instrumentData + 8);
        ((CMusicGame *) game)->unk_9FC   = *(s32 *) (instrumentData + 0xC);
        ((CMusicGame *) game)->unk_A00   = *(s32 *) (instrumentData + 0x10);
        ((CMusicGame *) game)->unk_A04   = *(s32 *) (instrumentData + 0x14);
        ((CMusicGame *) game)->unk_A08   = *(s32 *) (instrumentData + 0x18);
        ((CMusicGame *) game)->unk_A0C   = *(s32 *) (instrumentData + 0x1C);
        ((CMusicGame *) game)->unk_A10   = instrumentData[0x20];
        ((CMusicGame *) game)->unk_A11   = instrumentData[0x21];
        ((CMusicGame *) game)->unk_A12   = instrumentData[0x22];
        ((CMusicGame *) game)->unk_A13   = instrumentData[0x23];
        sampleTable                      = *(u8 **) (((CMusicGame *) game)->player + 4);
        ((CMusicGame *) game)->unk_A14   = sampleTable[0xA0];
        sampleEntry                      = sampleTable + 0xA0;
        ((CMusicGame *) game)->unk_A15   = sampleEntry[1];
        ((CMusicGame *) game)->unk_A16   = sampleEntry[2];
        ((CMusicGame *) game)->unk_A17   = sampleEntry[3];
        ((CMusicGame *) game)->unk_A18   = *(u16 *) (sampleEntry + 4);
        ((CMusicGame *) game)->unk_A1A   = *(s8 *) (sampleEntry + 6);
        ((CMusicGame *) game)->unk_A1B   = sampleEntry[7];
        ((CMusicGame *) game)->unk_A1C   = sampleEntry[8];
        ((CMusicGame *) game)->unk_A1D   = sampleEntry[9];
        ((CMusicGame *) game)->unk_A1E   = sampleEntry[0xA];
        ((CMusicGame *) game)->unk_A1F   = sampleEntry[0xB];
        ((CMusicGame *) game)->unk_A20   = *(s32 *) (sampleEntry + 0xC);
        ((CMusicGame *) game)->unk_A24   = *(s32 *) (sampleEntry + 0x10);
        *(W3 *) (game + 0xA28)           = *(W3 *) (sampleEntry + 0x14);
        songPlayer                       = ((CMusicGame *) game)->player;
        d                                = *(u8 **) (((CMusicGame *) game)->player);
        *(s32 *) (d + 0x24)              = ((CMusicGame *) game)->unk_9AC;
        instrumentData                   = d + 0x24;
        *(u8 *) (instrumentData + 4)     = ((CMusicGame *) game)->unk_9B0;
        *(u8 *) (instrumentData + 5)     = ((CMusicGame *) game)->unk_9B1;
        *(u8 *) (instrumentData + 6)     = ((CMusicGame *) game)->unk_9B2;
        *(u8 *) (instrumentData + 7)     = ((CMusicGame *) game)->unk_9B3;
        *(s32 *) (instrumentData + 8)    = ((CMusicGame *) game)->unk_9B4;
        *(s32 *) (instrumentData + 0xC)  = ((CMusicGame *) game)->unk_9B8;
        *(s32 *) (instrumentData + 0x10) = ((CMusicGame *) game)->unk_9BC;
        *(s32 *) (instrumentData + 0x14) = ((CMusicGame *) game)->unk_9C0;
        *(s32 *) (instrumentData + 0x18) = ((CMusicGame *) game)->unk_9C4;
        *(s32 *) (instrumentData + 0x1C) = ((CMusicGame *) game)->unk_9C8;
        *(u8 *) (instrumentData + 0x20)  = ((CMusicGame *) game)->unk_9CC;
        *(u8 *) (instrumentData + 0x21)  = ((CMusicGame *) game)->unk_9CD;
        *(u8 *) (instrumentData + 0x22)  = ((CMusicGame *) game)->unk_9CE;
        *(u8 *) (instrumentData + 0x23)  = ((CMusicGame *) game)->unk_9CF;
        songPlayer                       = ((CMusicGame *) game)->player;
        sampleTable                      = *(u8 **) (songPlayer + 4);
        sampleTable[0xA0]                = ((CMusicGame *) game)->unk_9D0;
        sampleEntry                      = sampleTable + 0xA0;
        sampleEntry[1]                   = ((CMusicGame *) game)->unk_9D1;
        sampleEntry[2]                   = ((CMusicGame *) game)->unk_9D2;
        sampleEntry[3]                   = ((CMusicGame *) game)->unk_9D3;
        *(u16 *) (sampleEntry + 4)       = ((CMusicGame *) game)->unk_9D4;
        *(s8 *) (sampleEntry + 6)        = ((CMusicGame *) game)->unk_9D6;
        sampleEntry[7]                   = ((CMusicGame *) game)->unk_9D7;
        sampleEntry[8]                   = ((CMusicGame *) game)->unk_9D8;
        sampleEntry[9]                   = ((CMusicGame *) game)->unk_9D9;
        sampleEntry[0xA]                 = ((CMusicGame *) game)->unk_9DA;
        sampleEntry[0xB]                 = ((CMusicGame *) game)->unk_9DB;
        *(s32 *) (sampleEntry + 0xC)     = ((CMusicGame *) game)->sampleBufferA;
        *(s32 *) (sampleEntry + 0x10)    = ((CMusicGame *) game)->sampleBufferB;
        *(W3 *) (sampleEntry + 0x14)     = *(W3 *) (game + 0x9E4);
    } else {
        *(u16 *) (*(u8 **) (((CMusicGame *) game)->player + 4) + 0x24) = 0x80;
        *(u8 *) (*(u8 **) (((CMusicGame *) game)->player + 4) + 0x29)  = 0x20;
    }
    x                                = *(u8 *) (((CMusicGame *) game)->player + 0x2D);
    ((CMusicGame *) game)->songTempo = x - x % 5;
    ((CMusicGame *) game)->tempo     = ((CMusicGame *) game)->songTempo;
    MusicSong_BuildPatterns((u8 *) &((CMusicGame *) game)->patterns, (u8) (((CMusicGame *) game)->gameMode == 1));
    songPlayer                           = ((CMusicGame *) game)->player;
    *(s32 *) (songPlayer + 0x14)         = *(s32 *) (((CMusicGame *) game)->patterns + 0x10);
    ((CMusicGame *) game)->keyboardState = **(u8 **) (((CMusicGame *) game)->player + 0x14) + 1;
    *(s32 *) (((CMusicGame *) game)->player + 0x14) += 1;
    *(u16 *) (((CMusicGame *) game)->player + 0x22) = 0x100;
}
