/* compiler: 1.2/sp2p3 -O4,p -lang c99 -inline on,noauto */

typedef unsigned int u32;
typedef int s32;
extern u32 OS_DisableInterrupts(void);
extern u32 OS_RestoreInterrupts(u32 state);
typedef struct UnkSndCommand {
    struct UnkSndCommand *next;
    s32 id;
    u32 arg[4];
} UnkSndCommand;
extern s32 SND_CountFreeCommand(void);
extern UnkSndCommand *data_02146248;

/* Sound library: returns the number of commands in the free list. */
s32 SND_CountFreeCommand(void) {
    u32 irqState = OS_DisableInterrupts();
    s32 count    = 0;
    UnkSndCommand *cmd;

    for (cmd = data_02146248; cmd != 0; cmd = cmd->next) {
        count++;
    }
    OS_RestoreInterrupts(irqState);
    return count;
}
