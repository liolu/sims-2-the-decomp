/* compiler: 1.2/sp2p3 -thumb */
#include "m2c.h"

extern u8 gMusicModule;

M2C_UNK Music_SlidePitch(s32, s32);

typedef struct {
    u8 m : 2;
    u8 rest : 6;
} MB;

/* Slides the pitch of channel channelIndex towards the target note (+0xC) at speed +0x11, without overshooting it
 * (effect G). */
void Music_TickTonePortamento(s32 channelIndex) {
    u8 *channel;
    u8 *voiceState;
    u8 *module;

    module  = *(u8 **) &gMusicModule;
    channel = module + 0x3c + channelIndex * 0x24;
    if (channel[8] == 0xFF) {
        return;
    }
    if (channel[1] == 0) {
        return;
    }
    voiceState = module + 0x93C + (channel[8] << 5);
    if (*(u32 *) voiceState > *(u32 *) (channel + 0xC)) {
        *(u32 *) voiceState = Music_SlidePitch(*(u32 *) voiceState, -(s32) (channel[0x11] << 2));
        if (*(u32 *) voiceState < *(u32 *) (channel + 0xC)) {
            *(u32 *) voiceState = *(u32 *) (channel + 0xC);
        }
        ((MB *) (voiceState + 0x11))->m = ((MB *) (voiceState + 0x11))->m | 1;
    } else {
        if (*(u32 *) voiceState >= *(u32 *) (channel + 0xC)) {
            return;
        }
        *(u32 *) voiceState = Music_SlidePitch(*(u32 *) voiceState, channel[0x11] << 2);
        if (*(u32 *) voiceState > *(u32 *) (channel + 0xC)) {
            *(u32 *) voiceState = *(u32 *) (channel + 0xC);
        }
        ((MB *) (voiceState + 0x11))->m = ((MB *) (voiceState + 0x11))->m | 1;
    }
}
