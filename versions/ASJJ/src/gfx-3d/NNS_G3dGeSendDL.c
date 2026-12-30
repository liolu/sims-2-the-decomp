/* compiler: 1.2/sp2p3 -O4,p -lang c99 -inline on,noauto */
/* func_01ff9048 from https://github.com/RonyxDumb/mkds src/arm9/01ff9048_func_01ff9048.c (license: none), reused by
 * tools/donor_match.py */
typedef unsigned long u32;
typedef int BOOL;
extern u32 data_02138814;
typedef void (*MIDmaCallback)(void *);
extern void MI_SendGXCommandAsync(u32 dmaNo, const void *src, u32 commandLength, MIDmaCallback callback, void *arg);
extern void MI_SendGXCommandAsyncFast(u32 dmaNo, const void *src, u32 commandLength, MIDmaCallback callback, void *arg);
extern void NNS_G3dGeFlushBuffer(void);
extern void NNS_G3dGeSendDL(const void *src, u32 szByte);
extern void NNS_G3dGeBufferOP_N(u32 op, const u32 *args, u32 num);
extern volatile int data_02145a38;
void NNS_G3dGeFlushBuffer(void);
void simpleUnlock_(void *arg);
extern BOOL data_02145a3c;

/* Sends display list displayList of byteSize bytes to the geometry engine, by DMA when it is large, otherwise
 * through the command buffer. */
void NNS_G3dGeSendDL(const void *displayList, u32 byteSize) {
    ((void) 0);
    ((void) 0);

    if (byteSize < 256 || (data_02138814) == ((u32) ~0)) {
        NNS_G3dGeBufferOP_N(*(const u32 *) displayList, (const u32 *) displayList + 1, (byteSize >> 2) - 1);
    } else {
        NNS_G3dGeFlushBuffer();
        data_02145a38 = 1;

        if (data_02145a3c) {
            MI_SendGXCommandAsyncFast((data_02138814), displayList, byteSize, &simpleUnlock_, (void *) &data_02145a38);
        } else {
            MI_SendGXCommandAsync((data_02138814), displayList, byteSize, &simpleUnlock_, (void *) &data_02145a38);
        }
    }
}
void NNS_G3dGeBufferOP_N(u32 op, const u32 *args, u32 num);
