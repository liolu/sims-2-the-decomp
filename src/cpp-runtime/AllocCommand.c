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
extern UnkSndCommand *AllocCommand(void);
extern UnkSndCommand *data_02146398;
extern UnkSndCommand *data_02146388;

/* Library function: allocates a sound command. */
UnkSndCommand *AllocCommand(void) {
    UnkSndCommand *cmd;
    u32 enabled = OS_DisableInterrupts();

    cmd = data_02146388;
    if (cmd == 0) {
        OS_RestoreInterrupts(enabled);
        return 0;
    }
    data_02146388 = cmd->next;
    if (data_02146388 == 0) {
        data_02146398 = 0;
    }
    OS_RestoreInterrupts(enabled);
    return cmd;
}
