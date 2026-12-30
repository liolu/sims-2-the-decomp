/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 data_0213e220[];
extern u8 gState[];
extern u8 data_021250b8[];
extern u8 gMusicPlayers[];
extern u8 gMusicModule[];
extern u8 MusicSong_OnPlayerEvent[];

u8 *Mem_New();
void Mem_Set(void *, s32, s32);
void BitStream_Ctor(void *);
void Music_StopRingtone();
void BitStream_Alloc(void *, s32, s32);
u8 *Mem_Copy(u8 *, u8 *, u32);
s32 BitStream_ReadBits32(void *, s32);
s32 Mem_NewArray(s32, s32, s32);
void MusicSong_DecodeKeyboard(void *, s32, void *);
void BitStream_Free(void *);
void Music_PlayRingtone(s32);
void Sound_StopOutput();
void MusicSong_BuildPatterns(void *, s32);
void Music_SetCallback(s32);
void Sound_StartOutput();
void BitStream_Dtor(void *);
void Music_ResetChannel(s32);

typedef struct {
    s32 a, b, c, d;
} FRS;

/* Plays ringtone number ringtoneArg (0 to 2) composed by the player, read from State+0x46E4 (0x40 bytes each), on
 * player 2 with music 0x19. */
void MusicSong_PlayRingtone(u8 *ringtoneArg) {
    FRS bitStream;
    s32 ringtoneIndex;
    u8 *song;
    u8 *module;
    s32 channelIndex;
    s32 i;

    ringtoneIndex = (s32) ringtoneArg;
    BitStream_Ctor(&bitStream);
    Music_StopRingtone();
    song                         = Mem_New(0xc4, 3, 4);
    *(u8 **) (data_0213e220 + 8) = song;
    Mem_Set(song, 0, 0xc4);
    song[0xc0] = 2;
    BitStream_Alloc(&bitStream, 0x200, 3);
    Mem_Copy((u8 *) bitStream.c, *(u8 **) gState + 0x46e4 + (ringtoneIndex << 6), 0x40);
    bitStream.a            = 0x80;
    *(s32 *) (song + 0xbc) = BitStream_ReadBits32(&bitStream, 0x10);
    bitStream.a            = bitStream.a - 0x10;
    *(s32 *) (song + 0xac) = Mem_NewArray(*(s32 *) (song + 0xbc) * 2, 3, 4);
    MusicSong_DecodeKeyboard(&bitStream, *(s32 *) (song + 0xac), song + 0xbc);
    *(s32 *) (song + 0xb4) = *(s32 *) (song + 0xac);
    BitStream_Free(&bitStream);
    Music_PlayRingtone(*(u16 *) (data_021250b8 + 0x20));
    Sound_StopOutput();
    module                = *(u8 **) (gMusicPlayers + song[0xc0] * 4);
    *(u8 **) gMusicModule = module;
    channelIndex          = module[0x26];
    while (channelIndex < 0x40) {
        Music_ResetChannel(channelIndex & 0xff);
        channelIndex++;
    }
    module[0x26] = 0x40;
    for (i = 0; i < 3; i++) {
        *(u8 *) ((u8 *) (module + (i + 0x20) * (u32) 0x24) + 0x42) = 0x40;
    }
    *(u16 *) (*(u8 **) (module + 4) + 0x24) = 0x80;
    (*(u8 **) (module + 4))[0x29]           = 0x20;
    song[7]                                 = 1;
    MusicSong_BuildPatterns(song + 0xa4, 1);
    song[0xd]                = 0;
    *(s32 *) (module + 0x14) = *(s32 *) (*(u8 **) (song + 0xa4) + 0x10);
    *(u16 *) song            = (u16) (*(u8 *) *(u8 **) (module + 0x14) + 1);
    *(s32 *) (module + 0x14) = *(s32 *) (module + 0x14) + 1;
    *(u16 *) (module + 0x22) = 0x100;
    Music_SetCallback((s32) MusicSong_OnPlayerEvent);
    Sound_StartOutput();
    BitStream_Dtor(&bitStream);
}
