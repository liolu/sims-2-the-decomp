/* compiler: 1.2/sp2 -thumb */
#include "m2c.h"

typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    u8 f4;
    u8 p5[0x1a];
    u8 lo : 4;
    u8 hi : 4;
    u8 p20[2];
    u8 f22;
    u8 p23;
} C;

typedef struct {
    u8 p0[0x14];
    u8 *ptr;
    u8 p18[0xe];
    u8 f26;
    u8 p27[0x15];
    C ch[0x40];
} G;

extern G *gMusicModule;

void Music_StartRowEffect(u8);
void Music_ApplyVolumeColumn(u8);
void Music_TriggerChannel(u8, u8);

/* Reads one row of the compressed pattern of the current module: note, instrument, volume and effect of each
 * channel, with note delay (effect 0x13, parameter 0xDx). */
void Music_ProcessRow(void) {
    s32 i;
    u8 ctrlByte;
    s32 channelIndex;
    C *channel;
    s32 delayed;
    s32 note;
    s32 k;
    u8 volumeByte;
    s32 effect;
    s32 effectParam;
    s32 delayTicks;
    u8 param;

    for (i = gMusicModule->f26 - 1; i >= 0; i--) {
        gMusicModule->ch[i].f22 = 0;
    }
    while (*gMusicModule->ptr != 0) {
        note         = 0xff;
        k            = 0xff;
        volumeByte   = 0xff;
        effect       = 0xff;
        effectParam  = 0xff;
        delayed      = 0;
        ctrlByte     = *gMusicModule->ptr++;
        channelIndex = ctrlByte;
        channelIndex &= 0x3f;
        channel = &gMusicModule->ch[channelIndex];
        switch ((u32) ctrlByte >> 6) {
            case 0:
                break;
            case 1:
                volumeByte = *gMusicModule->ptr++;
                break;
            case 2:
                note = *gMusicModule->ptr++;
                if (*gMusicModule->ptr != 0) {
                    k = *gMusicModule->ptr;
                }
                gMusicModule->ptr++;
                if (note & 0x80) {
                    volumeByte = *gMusicModule->ptr++;
                    note &= 0x7f;
                }
                break;
            case 3:
                effect      = *gMusicModule->ptr++;
                effectParam = *gMusicModule->ptr++;
                if (effect & 0x20) {
                    note = *gMusicModule->ptr++;
                }
                if (effect & 0x40) {
                    k = *gMusicModule->ptr++;
                }
                if (effect & 0x80) {
                    volumeByte = *gMusicModule->ptr++;
                }
                effect &= 0x1f;
                break;
        }
        if (k != 0xff) {
            channel->f1 = k;
            channel->f22 |= 2;
        }
        if (note != 0xff) {
            channel->f0 = note;
            channel->f22 |= 1;
        }
        if (volumeByte != 0xff) {
            channel->f2 = volumeByte;
            channel->f22 |= 4;
        }
        if (effect != 0xff) {
            channel->f3 = effect;
            channel->f4 = effectParam;
            channel->f22 |= 8;
        }
        if ((channel->f22 & 8) && channel->f3 == 0x13) {
            param = channel->f4;
            if ((param >> 4) == 0xd) {
                delayTicks = param & 0xf;
                if (delayTicks == 0) {
                    channel->f4 = param | channel->hi;
                } else {
                    channel->hi = delayTicks;
                }
                if (channel->f4 & 0xf) {
                    channel->f22 |= 0x10;
                    delayed = 1;
                }
            }
        }
        if (delayed == 0) {
            Music_TriggerChannel(channelIndex, (effect == 7 || (volumeByte >= 0xc1 && volumeByte <= 0xca)) ? 1 : 0);
            Music_ApplyVolumeColumn(channelIndex);
            Music_StartRowEffect(channelIndex);
        }
    }
    gMusicModule->ptr++;
}
