/* compiler: 1.2/sp3 */

typedef unsigned char u8;
typedef unsigned short u16;
typedef long s32;
typedef unsigned long u32;
extern u32 data_02142d88;
extern u32 data_02142d8c;
void SND_LockChannel(s32, s32);
typedef struct {
    u8 pad[0x78];
    s32 type;
    u8 pad2[0xc];
    s32 b;
    s32 c;
    s32 a;
} Obj;

/* Takes a free alarm and a free channel (two channels in stereo) for a Bink sound track and locks them. Returns 0
 * if not enough are available. */
s32 BinkSound_AllocChannels(Obj *track) {
    u16 channelMask;
    u8 alarmMask;
    int channelBit;
    s32 alarm;
    s32 channel0;
    s32 channel1;
    s32 i;
    channelMask = data_02142d88;
    channel0    = -1;
    alarmMask   = data_02142d8c;
    channel1    = -1;
    alarm       = -1;
    for (i = 0; alarmMask != 0; alarmMask >>= 1) {
        if (alarmMask & 1) {
            alarm = i;
            break;
        }
        i++;
    }

    for (i = 0; channelMask != 0; channelMask >>= 1) {
        if (channelMask & 1) {
            channel0 = i++;
            break;
        }
        i++;
    }

    if (track->type == 2) {
        for (; channelMask != 0; channelMask >>= 1) {
            if (channelMask & 1) {
                channel1 = i;
                break;
            }
            i++;
        }
    }
    if (((alarm < 0) || (channel0 < 0)) || ((track->type == 2) && (channel1 < 0))) {
        return 0;
    }
    channelBit = 1 << channel0;
    data_02142d8c &= ~(1 << alarm);
    track->a = alarm;
    data_02142d88 &= ~channelBit;
    track->b = channel0;
    SND_LockChannel(channelBit, 0);
    if (track->type == 2) {
        data_02142d88 &= ~(1 << channel1);
        track->c = channel1;
        SND_LockChannel(1 << channel1, 0);
    }
    return 1;
}
