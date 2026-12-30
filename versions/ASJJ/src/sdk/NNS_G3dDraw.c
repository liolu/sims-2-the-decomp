/* compiler: 1.2/sp2p3 -O4,p -lang c99 -inline on,noauto */
/* func_020f0690 from projets/sims-2-the/src/donor/func_020f0690.c (same code in another game of this workspace), reused by
 * tools/donor_match.py */
typedef unsigned char u8;
typedef unsigned int u32;
typedef volatile u32 vu32;
extern u8 gG3dRenderState[];
extern void MIi_CpuClear32(u32 a, u32 *b, u32 c);
extern void G3d_UpdateHintVecItcm(u32 *p, u32 n);
extern void G3dDrawInternal_(u32 *a, u32 *b);

/* Draws the 3D render object renderObj: updates its animation lists if flag 0x10 is set, then executes the model
 * commands. */
void NNS_G3dDraw(u32 *renderObj) {
    vu32 z0;
    vu32 z1;
    vu32 z2;
    u32 auStack_194[99];
    if ((renderObj[0] & 0x10) == 0x10) {
        z0 = 0;
        MIi_CpuClear32(z0, renderObj + 15, 8);
        z1 = 0;
        MIi_CpuClear32(z1, renderObj + 17, 8);
        z2 = 0;
        MIi_CpuClear32(z2, renderObj + 19, 8);
        if (renderObj[2] != 0) {
            G3d_UpdateHintVecItcm(renderObj + 15, renderObj[2]);
        }
        if (renderObj[4] != 0) {
            G3d_UpdateHintVecItcm(renderObj + 17, renderObj[4]);
        }
        if (renderObj[6] != 0) {
            G3d_UpdateHintVecItcm(renderObj + 19, renderObj[6]);
        }
        renderObj[0] = renderObj[0] & 0xffffffef;
    }
    if (*(u32 **) gG3dRenderState != ((void *) 0)) {
        G3dDrawInternal_(*(u32 **) gG3dRenderState, renderObj);
        return;
    }
    *(u32 **) gG3dRenderState = auStack_194;
    G3dDrawInternal_(auStack_194, renderObj);
    *(u32 **) gG3dRenderState = ((void *) 0);
}
