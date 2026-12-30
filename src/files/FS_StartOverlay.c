/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef void (*InitFunc)(void);
typedef struct {
    u32 id;
    u8 *ram_address;
    u32 ram_size;
    u32 bss_size;
    InitFunc *sinit_init;
    InitFunc *sinit_init_end;
    u32 file_id;
    u8 pad[3];
    u8 flag;
} Ovl;

typedef struct {
    u8 d[20];
} Digest;

u32 FSi_GetOverlayBinarySize(Ovl *);
s32 FSi_CompareDigest(Digest *digest, u8 *addr, u32 size);
void MI_CpuFill8(u8 *addr, s32 v, u32 size);
void OS_Terminate(void);
void MIi_UncompressBackward(u8 *);
void DC_FlushRange(u8 *, u32);
extern Digest data_02139204[];
extern Digest data_02139204_end[];

/* Library function (cartridge files): checks and decompresses a loaded overlay, then runs its static constructors. */
void FS_StartOverlay(Ovl *p) {
    u32 size = FSi_GetOverlayBinarySize(p);
    if (*(volatile u16 *) 0x027ffc40 == 2) {
        s32 ret = 0;
        if (p->flag & 2) {
            if (p->id < (u32) (data_02139204_end - data_02139204)) {
                ret = FSi_CompareDigest(&data_02139204[p->id], p->ram_address, size);
            }
        }
        if (ret == 0) {
            MI_CpuFill8(p->ram_address, 0, size);
            OS_Terminate();
            return;
        }
    }
    if (p->flag & 1) {
        MIi_UncompressBackward(p->ram_address + size);
    }
    DC_FlushRange(p->ram_address, p->ram_size);
    {
        InitFunc *q = p->sinit_init;
        InitFunc *e = p->sinit_init_end;
        for (; q < e; q++) {
            if (*q) {
                (*q)();
            }
        }
    }
}
