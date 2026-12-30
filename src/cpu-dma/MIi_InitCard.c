/* compiler: 1.2/sp2p3 -O4,p -lang c99 -inline on,noauto */
/* MIi_InitCard from https://github.com/ntrtwl/NitroSDK libraries/mi/src/mi_card.c (license: none), reused by
 * tools/donor_match.py */
typedef unsigned short int u16;
typedef unsigned long u32;
typedef signed long s32;
typedef int BOOL;
typedef u32 OSIntrMode;
extern OSIntrMode OS_DisableInterrupts(void);
extern OSIntrMode OS_RestoreInterrupts(OSIntrMode state);
extern s32 OS_GetLockID(void);
typedef void (*MIDmaCallback)(void *);
typedef struct {
    BOOL data_02147f58;
    u16 lock_id;
    u16 padding;
    MIDmaCallback dma_callback;
} MIi_CardParam;
extern MIi_CardParam data_02146364;

/* Library function: initializes the game card access of the memory module. */
void MIi_InitCard(void) {
    MIi_CardParam *const p = &data_02146364;
    OSIntrMode bak_psr     = OS_DisableInterrupts();

    if (!p->data_02147f58) {
        s32 lock_id = OS_GetLockID();

        p->data_02147f58 = 1;
        p->lock_id       = (u16) lock_id;
    }

    (void) OS_RestoreInterrupts(bak_psr);
}
