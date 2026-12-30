/* compiler: 1.2/sp2p3 -O4,p -lang c99 -inline on,noauto */
/* CARD_IdentifyBackup from https://github.com/aricloverEXTRA/PartnersInTimeDECOMP src/nitro/card/card_backup.c (license:
 * none), reused by tools/donor_match.py */
typedef unsigned char u8;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef u16 OsThreadQueue;
typedef struct OsMutex OsMutex;
typedef struct OsContext {
    u32 cpsr;
    u32 registers[13];
    u32 sp;
    u32 lr;
    u32 pc;
    u32 supervisor_sp;
    u32 coprocessor[7];
} OsContext;
typedef struct OsThread {
    OsContext context;
    u32 state;
    struct OsThread *next;
    u32 id;
    u32 priority;
    u32 unknown74;
    OsMutex *waiting_mutex;
    OsMutex *mutex_head;
    OsMutex *mutex_tail;
    u32 *stack_bottom;
    u32 *stack_top;
    u32 stack_offset;
    OsThreadQueue join_waiters;
    u16 padding92;
} OsThread;
typedef void (*OsThreadSwitchCallback)(OsThread *previous, OsThread *next);
struct OsMutex {
    OsThreadQueue queue;
    u16 padding02;
    OsThread *owner;
    s32 count;
    OsMutex *previous;
    OsMutex *next;
};
typedef struct OsThreadInfo {
    u16 needs_reschedule;
    u16 thread_count;
    u16 reschedule_lock;
    u16 padding06;
    OsThread *current;
    OsThread *head;
    OsThreadSwitchCallback callback;
    OsThread *threads[16];
} OsThreadInfo;
extern OsThreadInfo gOsThreadInfo;
extern u32 OS_DisableInterrupts(void);
extern u32 OS_RestoreInterrupts(u32 state);
extern void OS_SleepThread(OsThreadQueue *queue);
typedef void (*CardCallback)(void *argument);
typedef struct CardCommand {
    u32 result;
    u32 backup_type;
    u32 rom_id;
    u32 source;
    u32 destination;
    u32 length;
    u32 total_size;
    u32 sector_size;
    u32 page_size;
    u32 address_width;
    u32 write_delay;
    u32 erase_delay;
    u32 erase_timeout;
    u32 total_erase_delay;
    u32 total_erase_timeout;
    u32 program_timeout;
} CardCommand;
typedef struct CardWork CardWork;
typedef void (*CardTask)(CardWork *work);
struct CardWork {
    CardCommand *command;
    u32 reserved04;
    volatile s32 lock_owner;
    volatile s32 lock_count;
    OsThreadQueue lock_queue;
    u16 padding12;
    u32 resource;
    const u8 *volatile source;
    u8 *volatile destination;
    volatile u32 length;
    int dma;
    CardCallback callback;
    void *argument;
    CardTask task;
    volatile u32 flags;
    volatile u32 priority;
    OsThread thread;
    OsThread *volatile current_thread;
    OsThreadQueue task_queue;
    u16 paddingd6;
    u32 reservedd8[2];
    u8 buffer[256];
};
extern CardWork gCardCommon;
static inline CardWork *CARDi_GetCommon(void) {
    return (CardWork *) (u32) &gCardCommon;
}
extern void CARD_CheckEnabled(void);
extern void CARDi_SetBackupSpec(int type);
extern int CARD_IdentifyBackup(int type);
extern void CARDi_EndBackupTask(CardWork *work);
extern int CARDi_Request(CardWork *work, u32 command, int retries);
static inline void CARDi_BeginTask(CardWork *work) {
    u32 state = OS_DisableInterrupts();
    while (work->flags & 4) {
        OS_SleepThread(&work->task_queue);
    }
    work->flags |= 4;
    OS_RestoreInterrupts(state);
}
void CARDi_EndBackupTask(CardWork *work);

/* Library function: declares the type of backup memory of the game card. */
int CARD_IdentifyBackup(int type) {
    CardWork *work = CARDi_GetCommon();
    CARD_CheckEnabled();
    CARDi_BeginTask(work);
    CARDi_SetBackupSpec(type);
    work->callback             = 0;
    work->argument             = 0;
    gCardCommon.current_thread = gOsThreadInfo.current;
    CARDi_Request(work, 2, 1);
    work->command->source      = 0;
    work->command->destination = (u32) work->buffer;
    work->command->length      = 1;
    CARDi_Request(work, 6, 1);
    CARDi_EndBackupTask(work);
    return work->command->result == 0;
}
