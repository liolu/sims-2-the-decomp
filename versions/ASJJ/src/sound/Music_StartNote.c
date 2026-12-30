/* compiler: 1.2/sp2p3 -thumb */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned int u32;
typedef int s32;

extern u8 *gMusicModule;
extern u32 *data_02136698;
extern u8 gSoftwareVoices[];

/* Starts the note of channel channelIndex on its software voice: picks note and sample through the instrument
 * tables, computes the pitch, then the end and loop addresses. */
void Music_StartNote(s32 channelIndex) {
    u8 *channel, *voices, *voiceState, *b, *sample, *A, *base, *sp8, *sampleData, *softVoice;
    u8 idx;
    s32 sampleFlags, k4, kc;
    u8 *g = gMusicModule;

    base                       = g;
    channel                    = base + 0x3c + channelIndex * 0x24;
    voices                     = base + 0x93c;
    k4                         = channel[8] << 5;
    voiceState                 = voices + k4;
    sp8                        = *(u8 **) (g + 4);
    kc                         = channel[1] << 5;
    b                          = sp8 + kc;
    idx                        = channel[0];
    A                          = *(u8 **) g;
    sample                     = A + (*(u8 **) (b + 0x10))[idx] * 0x24;
    voiceState[4]              = idx;
    voiceState[5]              = channel[1];
    voiceState[6]              = channel[5];
    voiceState[7]              = channel[7];
    voiceState[8]              = (*(u8 **) (b + 0xc))[channel[0]];
    voiceState[9]              = (*(u8 **) (b + 0x10))[channel[0]];
    *(s8 *) (voiceState + 0xa) = channelIndex;
    voiceState[0x11]           = (voiceState[0x11] & ~0xc) | ((sp8[kc] & 3) << 2);
    voiceState[0x11]           = (voiceState[0x11] & ~3) | 3;
    *(u32 *) (voices + k4)     = (*(u32 *) (sample + 0x14) >> 1) * (data_02136698[voiceState[8]] >> 5) >> 10;
    sampleData                 = *(u8 **) gMusicModule + voiceState[9] * 0x24;
    softVoice                  = gSoftwareVoices + channel[8] * 0x18;
    *(u32 *) softVoice         = *(u32 *) (*(u8 **) gMusicModule + voiceState[9] * 0x24);
    *(s32 *) (softVoice + 4)   = 0;
    sampleFlags                = sampleData[5];
    if (sampleFlags & 0x20) {
        *(s32 *) (softVoice + 0x10) = *(s32 *) sampleData + *(s32 *) (sampleData + 0x1c);
        *(s32 *) (softVoice + 0x14) = *(s32 *) (sampleData + 0x1c) - *(s32 *) (sampleData + 0x18);
        return;
    }
    if (sampleFlags & 0x10) {
        *(s32 *) (softVoice + 0x10) = *(s32 *) sampleData + *(s32 *) (sampleData + 0x10);
        *(s32 *) (softVoice + 0x14) = *(s32 *) (sampleData + 0x10) - *(s32 *) (sampleData + 0xc);
        return;
    }
    *(s32 *) (softVoice + 0x10) = *(s32 *) sampleData + *(s32 *) (sampleData + 8);
    *(s32 *) (softVoice + 0x14) = 0;
}
