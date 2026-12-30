/* compiler: 1.2/sp2p3 -O4,p -lang c99 -inline on,noauto */
/* func_020f2a6c from projets/sims-2-the/src/donor/func_020f2a6c.c (same code in another game of this workspace), reused by
 * tools/donor_match.py */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef volatile u16 vu16;
extern u32 data_021385a0;
extern void MIi_CpuClear16(u32 a, u8 *b, u32 c);
extern u32 NNS_G3dGetResDictIdxByName(u32 a, u32 b);

/* Attaches a texture coordinate animation NSBTA to an animation object: links by name the materials of the model
 * to their tracks. */
void NNSi_G3dAnmObjInitNsBta(u8 *anmObj, u8 *anmRes, u8 *model) {
    u32 uVar5;
    u32 uVar4;
    u32 iVar3;
    u8 *q;
    u8 *base;
    u32 uVar1;
    u8 *iVar2;
    vu16 zz;

    iVar3                   = *(u32 *) (model + 8);
    *(u32 *) (anmObj + 0xc) = data_021385a0;
    anmObj[0x19]            = model[0x18];
    zz                      = 0;
    q                       = model + iVar3;
    MIi_CpuClear16(zz, anmObj + 0x1a, (u32) anmObj[0x19] << 1);
    uVar5 = 0;
    if (uVar5 < anmRes[9]) {
        uVar4 = uVar5;
        q     = q + 4;
        base  = anmRes + 8;
        do {
            iVar2 = base + *(u16 *) (anmRes + 0xe);
            uVar1 = NNS_G3dGetResDictIdxByName((u32) q, (u32) (iVar2 + *(u16 *) (iVar2 + 2) + uVar4));
            if ((s32) uVar1 >= 0) {
                *(u16 *) (anmObj + uVar1 * 2 + 0x1a) = (u16) (uVar5 | 0x100);
            }
            uVar5 = uVar5 + 1;
            uVar4 = uVar4 + 16;
        } while (uVar5 < anmRes[9]);
    }
}
