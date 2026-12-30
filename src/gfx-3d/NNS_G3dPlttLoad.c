/* compiler: 1.2/sp2p3 -O4,p -lang c99 -inline on,noauto */
/* func_0206a730 from https://github.com/GoldieLeGenie/DQIV-DECOMP libs/NitroSystem/src/g3d/g3d_binres.c (license: none),
 * reused by tools/donor_match.py */
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef int s32;
typedef s32 BOOL;
typedef struct UnkResDict {
    u8 unk_00;
    u8 unk_01;
    u16 unk_02;
    u16 unk_04;
    u16 unk_06;
} UnkResDict;
typedef struct UnkResTexInfo {
    u32 unk_00;
    u16 unk_04;
    u16 unk_06;
    u16 unk_08;
    u16 unk_0a;
    u32 unk_0c;
} UnkResTexInfo;
typedef struct UnkResTex4x4Info {
    u32 unk_00;
    u16 unk_04;
    u16 unk_06;
    u16 unk_08;
    u16 unk_0a;
    u32 unk_0c;
    u32 unk_10;
} UnkResTex4x4Info;
typedef struct UnkResPlttInfo {
    u32 unk_00;
    u16 unk_04;
    u16 unk_06;
    u16 unk_08;
    u16 unk_0a;
    u32 unk_0c;
} UnkResPlttInfo;
typedef struct UnkResTex {
    u32 unk_00;
    u32 unk_04;
    UnkResTexInfo unk_08;
    UnkResTex4x4Info unk_18;
    UnkResPlttInfo unk_2c;
    UnkResDict unk_3c;
} UnkResTex;
extern void GX_BeginLoadTexPltt(void);
extern void GX_LoadTexPltt(const void *src, u32 dest, u32 size);
extern void GX_EndLoadTexPltt(void);

/* Copies the palette of texture resource resTex to VRAM and marks it loaded; wrapTransfer non-zero opens and
 * closes the transfer. */
void NNS_G3dPlttLoad(UnkResTex *resTex, BOOL wrapTransfer) {
    if (wrapTransfer) {
        GX_BeginLoadTexPltt();
    }
    GX_LoadTexPltt((u8 *) resTex + resTex->unk_2c.unk_0c, (((resTex->unk_2c.unk_00) & 0xffff) << 3),
                   resTex->unk_2c.unk_04 << 3);
    resTex->unk_2c.unk_06 |= 1;
    if (wrapTransfer) {
        GX_EndLoadTexPltt();
    }
}
