#include "m2c.h"

extern char data_02145ea8[];
extern char data_02145eac[];
extern char data_02145eb0[];
extern char data_02145eb4[];
extern char data_02145eb8[];
extern char data_02145ebc[];
extern char data_02145ec0[];
extern char data_02145ec4[];
extern char data_02145ec8[];
extern char data_02145f00[];
extern char data_02146180[];
extern char data_02147180[];
extern char data_02147968[];
extern char gSndSharedWork[];
extern void InitPXI();
extern void SND_FlushCommand();
extern void SND_PushCommand();
extern void SND_AllocCommand();
extern void SNDi_InitSharedWork();
// clang-format on

/* Sound library: sets up the sound command free list and shared work, then sends the shared work address to the
 * ARM7. Written in assembly because no compiler profile matches its register allocation. */
// clang-format off
asm void SND_CommandInit(void) {
    stmfd sp!, {r4, r5, r6, r7, r8, r9, r10, r11, lr}
    sub sp, sp, #4
    bl InitPXI
    ldr r3, =data_02146180
    ldr r0, =data_02145ea8
    mov r4, #0
    str r3, [r0]
    mov r1, r3
    mov r0, #0x18
L_020192a8:
    add r4, r4, #1
    mla r2, r4, r0, r1
    cmp r4, #0xff
    str r2, [r3], #0x18
    blt L_020192a8
    ldr r7, =data_02147180
    mov r10, #0
    ldr r5, =data_02145eb0
    ldr r4, =data_02145eb4
    ldr lr, =data_02145ec4
    ldr r12, =data_02145ebc
    ldr r3, =data_02145ec0
    ldr r1, =data_02145eac
    ldr r9, =data_02147968
    ldr r6, =data_02145eb8
    ldr r2, =data_02145ec8
    mov r8, #1
    ldr r0, =data_02145f00
    ldr r11, =gSndSharedWork
    str r9, [r6]
    str r10, [r7, #0x7e8]
    str r10, [r5]
    str r10, [r4]
    str r10, [lr]
    str r10, [r12]
    str r10, [r3]
    str r8, [r2]
    str r10, [r1]
    str r0, [r11]
    bl SNDi_InitSharedWork
    mov r0, r8
    bl SND_AllocCommand
    cmp r0, #0
    addeq sp, sp, #4
    ldmeqfd sp!, {r4, r5, r6, r7, r8, r9, r10, r11, lr}
    bxeq lr
    mov r2, #0x1d
    mov r1, r11
    str r2, [r0, #4]
    ldr r1, [r1]
    str r1, [r0, #8]
    bl SND_PushCommand
    mov r0, r8
    bl SND_FlushCommand
    add sp, sp, #4
    ldmfd sp!, {r4, r5, r6, r7, r8, r9, r10, r11, lr}
    bx lr
}
