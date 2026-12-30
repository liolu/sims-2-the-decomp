/* compiler: 1.2/sp2p3 -O4,p -lang c99 -inline on,noauto */
/* func_020f33ac from projets/sims-2-the/src/donor/func_020f33ac.c (same code in another game of this workspace), reused by
 * tools/donor_match.py */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef volatile u16 vu16;
extern u32 data_021385a4;
extern void MIi_CpuClear16(int a, void *b, u32 c);
extern u32 NNS_G3dGetResDictIdxByName(int a, int *b);
typedef struct {
    u8 pad0[12];
    u8 sub;
    u8 cnt;
    u8 pad1[4];
    u16 off;
} P2;

/* Attaches a texture pattern animation NSBTP to an animation object: links by name the materials of the model to
 * their tracks. */
void NNSi_G3dAnmObjInitNsBtp(int anmObj, P2 *anmRes, int model) {
    vu16 local;
    u32 uVar5;
    u32 uVar4;
    int iVar4;
    int iVar3;
    int iVar2;
    u32 uVar1;

    iVar3                   = *(int *) (model + 8);
    *(u32 *) (anmObj + 0xc) = data_021385a4;
    *(u8 *) (anmObj + 0x19) = *(u8 *) (model + 0x18);
    *(int *) (anmObj + 8)   = (int) anmRes;
    iVar4                   = model + iVar3;
    local                   = 0;
    MIi_CpuClear16(local, (void *) (anmObj + 0x1a), (u32) * (u8 *) (anmObj + 0x19) << 1);
    uVar5 = 0;
    if (uVar5 < anmRes->cnt) {
        int iVar5 = (int) &anmRes->sub;
        uVar4     = uVar5;
        iVar4     = iVar4 + 4;
        do {
            iVar2 = iVar5 + anmRes->off;
            {
                u32 uVar6 = iVar2 + *(u16 *) (iVar2 + 2);
                uVar1     = NNS_G3dGetResDictIdxByName(iVar4, (int *) (uVar6 + uVar4));
            }
            if ((s32) uVar1 >= 0) {
                *(u16 *) (anmObj + uVar1 * 2 + 0x1a) = uVar5 | 0x100;
            }
            uVar5 = uVar5 + 1;
            uVar4 = uVar4 + 0x10;
        } while (uVar5 < anmRes->cnt);
    }
}
