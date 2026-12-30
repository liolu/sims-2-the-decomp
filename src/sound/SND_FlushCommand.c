/* compiler: 1.2/sp2p3 -O4,p -lang c99 -inline on,noauto */
/* Sound_FlushCommand from https://github.com/RonyxDumb/mkds src/arm9/020211e4_Sound_FlushCommand.c (license: none), reused by
 * tools/donor_match.py */
typedef unsigned long u32;
typedef signed long s32;
typedef int BOOL;
struct SNDCommand {
    struct SNDCommand *llNext;
    s32 id;
    u32 arg[4];
};
extern const struct SNDCommand *SND_RecvCommandReply(u32 flags);
extern BOOL SND_FlushCommand(u32 flags);
typedef enum {
    OS_INTRMODE_DISABLE_IRQ = 0x80,
    OS_INTRMODE_DISABLE_FIQ = 0x40,
    OS_INTRMODE_ENABLE      = 0
} OSIntrMode;
extern OSIntrMode OS_DisableInterrupts(void);
extern OSIntrMode OS_RestoreInterrupts(OSIntrMode state);
extern void OS_SpinWait(u32 cycles);
extern void DC_FlushRange(register const void *startAddr, register u32 nBytes);
extern s32 PXI_SendWordByFifo(s32 fifotag, u32 data, BOOL err);
extern struct SNDCommand data_02146660[256];
extern struct SNDCommand *data_021463ac[8 + 1];
extern struct SNDCommand *data_02146390;
extern struct SNDCommand *data_02146394;
extern s32 data_021463a0;
extern s32 data_021463a4;
extern u32 data_021463a8;
extern void RequestCommandProc(void);
const struct SNDCommand *SND_RecvCommandReply(u32 flags);

/* Sound library: sends the queued commands to the ARM7. Bit 0 of flags blocks until sent, bit 1 asks the ARM7 to
 * process them now. */
BOOL SND_FlushCommand(u32 flags) {
    OSIntrMode irqState = OS_DisableInterrupts();

    if (data_02146390 == ((void *) 0)) {
        (void) OS_RestoreInterrupts(irqState);
        return 1;
    }

    if (data_021463a4 >= 8) {
        if ((flags & 0x1) == 0) {
            (void) OS_RestoreInterrupts(irqState);
            return 0;
        }

        do {
            (void) SND_RecvCommandReply(0x1);
        } while (data_021463a4 >= 8);
    }

    DC_FlushRange(data_02146660, sizeof(data_02146660));

    s32 result = PXI_SendWordByFifo(7, (u32) data_02146390, 0);
    if (result < 0) {
        if ((flags & 0x1) == 0) {
            (void) OS_RestoreInterrupts(irqState);
            return 0;
        }

        result = PXI_SendWordByFifo(7, (u32) data_02146390, 0);
        while (result < 0) {
            (void) OS_RestoreInterrupts(irqState);
            OS_SpinWait(100);
            irqState = OS_DisableInterrupts();
            result   = PXI_SendWordByFifo(7, (u32) data_02146390, 0);
        }
    }

    if ((flags & 0x2) != 0) {
        RequestCommandProc();
    }

    data_021463ac[data_021463a0] = data_02146390;

    if (++data_021463a0 > 8) {
        data_021463a0 = 0;
    }

    data_02146390 = ((void *) 0);
    data_02146394 = ((void *) 0);
    data_021463a4++;
    data_021463a8++;

    (void) OS_RestoreInterrupts(irqState);
    return 1;
}
void RequestCommandProc(void);
