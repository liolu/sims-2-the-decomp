/* compiler: 1.2/sp2p3 -O4,p -lang c99 -inline on,noauto */

typedef unsigned short int u16;
typedef unsigned long u32;
typedef signed short int s16;
typedef signed long s32;
typedef int BOOL;
typedef void (*OSAlarmHandler)(void *);
typedef struct OSiVAlarm OSVAlarm;
struct OSiVAlarm {
    OSAlarmHandler handler;
    void *arg;
    u32 tag;
    u32 frame;
    s16 fire;
    s16 delay;
    OSVAlarm *prev;
    OSVAlarm *next;
    BOOL period;
    BOOL finish;
    BOOL canceled;
};
extern void OS_InitVAlarm(void);
typedef u32 OSIrqMask;
extern OSIrqMask OS_DisableIrqMask(OSIrqMask mask);
extern struct OSiVAlarmQueue {
    OSVAlarm *head;
    OSVAlarm *tail;
} data_0214631c;
extern u16 data_02146310;
extern s32 data_02146318;
extern s32 data_02146314;

/* Library function: initializes the VCount alarms. */
void OS_InitVAlarm(void) {
    if (!data_02146310) {
        data_02146310 = 1;

        data_0214631c.head = ((void *) 0);
        data_0214631c.tail = ((void *) 0);

        (void) OS_DisableIrqMask((1UL << 2));

        data_02146318 = 0;
        data_02146314 = 0;
    }
}
