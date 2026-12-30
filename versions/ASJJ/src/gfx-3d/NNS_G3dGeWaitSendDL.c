/* compiler: 1.2/sp2p3 -O4,p -lang c99 -inline on,noauto */
/* func_01ff9048 from https://github.com/RonyxDumb/mkds src/arm9/01ff9048_func_01ff9048.c (license: none),
 * reused by tools/donor_match.py */
extern void NNS_G3dGeWaitSendDL(void);
extern volatile int data_02145a38;

/* Waits for the end of the display list DMA transfer. */
void NNS_G3dGeWaitSendDL(void) {
    while (data_02145a38)
        ;
}
