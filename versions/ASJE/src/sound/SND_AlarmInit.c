/* compiler: 1.2/sp2p3 -O4,p -lang c99 -inline on,noauto */

typedef unsigned char u8;
typedef int s32;
typedef void (*UnkSndAlarmHandler)(void *arg);
typedef struct UnkSndAlarm {
    UnkSndAlarmHandler func;
    void *arg;
    u8 id;
} UnkSndAlarm;
extern void SND_AlarmInit(void);
extern UnkSndAlarm data_02147d20[8];

/* Sound library: clears the 8 sound alarm slots. */
void SND_AlarmInit(void) {
    s32 i;

    for (i = 0; i < 8; i++) {
        data_02147d20[i].func = 0;
        data_02147d20[i].arg  = 0;
        data_02147d20[i].id   = 0;
    }
}
