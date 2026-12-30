/* compiler: 1.2/sp2p3 -O4,p -lang c99 -inline on,noauto */
/* func_0207a478 from https://github.com/GoldieLeGenie/DQIV-DECOMP libs/NitroSDK/src/snd/snd_interface.c (license: none),
 * reused by tools/donor_match.py */
typedef unsigned int u32;
typedef int s32;
extern void PushCommand_impl(s32 id, u32 arg0, u32 arg1, u32 arg2, u32 arg3);
extern void SNDi_IncAlarmId(s32 no);

/* Sound library: invalidates the alarms of remaining alarmMask, then queues command 0x0D to stop channels,
 * captures and alarms. */
void SND_StopTimer(u32 channelMask, u32 captureMask, u32 alarmMask, u32 flags) {
    s32 i;
    u32 remaining = alarmMask;

    for (i = 0; i < 8 && remaining != 0; i++, remaining >>= 1) {
        if (remaining & 1) {
            SNDi_IncAlarmId(i);
        }
    }
    PushCommand_impl(13, channelMask, captureMask, alarmMask, flags);
}
void PushCommand_impl(s32 id, u32 arg0, u32 arg1, u32 arg2, u32 arg3);
