/* compiler: 1.2/sp2p3 -O4,p -lang c99 -inline on,noauto */
#include "nds_regs.h"
/* G3X_InitTable from https://github.com/sturmds/advance-wars-dual-strike-decomp src/sdk/gx/g3x_init_table.c (license:
 * CC0-1.0), reused by tools/donor_match.py */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
extern void G3X_InitTable(void);
extern int data_02138814;
extern void MI_DmaFill32Async(int dmaNo, void *dest, u32 data, u32 size, void *callback, void *arg);
extern void MI_DmaFill32(int dmaNo, void *dest, u32 data, u32 size);
extern void MIi_CpuClear32(u32 data, void *dest, u32 size);

/* Clears the edge color table, the fog table and the shininess table. */
void G3X_InitTable(void) {
    int i;

    if (data_02138814 != -1) {
        MI_DmaFill32Async(data_02138814, (void *) ((volatile u16 *) REG_EDGE_COLOR), 0, 16, ((void *) 0), ((void *) 0));
        MI_DmaFill32(data_02138814, (void *) ((volatile u8 *) REG_FOG_TABLE), 0, 96);
    } else {
        volatile u32 edgeZero = 0;
        volatile u32 fogZero;

        MIi_CpuClear32(edgeZero, (void *) ((volatile u16 *) REG_EDGE_COLOR), 16);
        fogZero = 0;
        MIi_CpuClear32(fogZero, (void *) ((volatile u8 *) REG_FOG_TABLE), 96);
    }
    for (i = 0; i < 32; i++) {
        *((volatile u32 *) 0x040004d0) = 0;
    }
}
