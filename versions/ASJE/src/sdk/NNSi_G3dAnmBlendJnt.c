/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef void (*FnCb)(s32 *a, u8 *b, u32 c);

extern void MIi_CpuClearFast(s32 a, s32 *b, s32 c);
extern void blendScaleVec_(s32 *a, s32 *b, s32 c, s32 d);
extern s32 FX_Div(s32 a, s32 b);
extern void VEC_CrossProduct(s32 *a, s32 *b, s32 *c);
extern void VEC_Normalize(s32 *a, s32 *b);

/* Blends the joint animations anmObj for the bone jointId according to their weights and writes scale, rotation
 * and translation into result; returns 0 without animation. */
s32 NNSi_G3dAnmBlendJnt(s32 *result, u8 *anmObj, s32 jointId) {
    s32 uVar2;
    u8 *nd;
    s32 idx;
    s32 iVar6;
    s32 tt;
    u8 *nx;
    s32 vl;
    s32 F[23];
    u8 *iVar4;
    s32 iVar3;
    u16 uVar1;
    u8 *iVar5;
    s32 nxt;
    u8 *off2;

    nxt = *(s32 *) (anmObj + 0x10);
    idx = jointId;
    if (nxt == 0) {
        uVar1 = *(u16 *) (anmObj + idx * 2 + 0x1a);
        if ((uVar1 & 0x300) != 0x100) {
            return 0;
        }
        ((FnCb) (*(u32 *) (anmObj + 0xc)))(result, anmObj, uVar1 & 0xff);
        return 1;
    }
    iVar6 = 0;
    iVar3 = 0;
    iVar5 = anmObj;
    iVar4 = anmObj;
    do {
        tt = ((u16 *) (iVar4 + 0x1a))[idx] & 0x300;
        if (tt == 0x100) {
            iVar6 = iVar6 + *(s32 *) (iVar4 + 4);
            iVar5 = iVar4;
            iVar3 = iVar3 + 1;
        }
        iVar4 = *(u8 **) (iVar4 + 0x10);
    } while (iVar4 != 0);
    if (iVar6 == 0) {
        return 0;
    }
    if (iVar3 == 1) {
        uVar1 = *(u16 *) (iVar5 + idx * 2 + 0x1a);
        ((FnCb) (*(u32 *) (iVar5 + 0xc)))(result, iVar5, uVar1 & 0xff);
        return 1;
    }
    F[0] = 0;
    MIi_CpuClearFast(*(volatile s32 *) &F[0], result, 0x58);
    *result = -1;
    nd      = anmObj;
    do {
        uVar1 = ((u16 *) (nd + 0x1a))[idx];
        if (((uVar1 & 0x300) == 0x100) && (0 < *(s32 *) (nd + 4))) {
            ((FnCb) (*(u32 *) (nd + 0xc)))((s32 *) &F[1], nd, uVar1 & 0xff);
            if (iVar6 == 0x1000) {
                vl = *(s32 *) (nd + 4);
            } else {
                vl = FX_Div(*(s32 *) (nd + 4), iVar6);
            }
            blendScaleVec_(result + 1, &F[2], vl, F[1] & 1);
            blendScaleVec_(result + 4, &F[5], vl, F[1] & 8);
            blendScaleVec_(result + 7, &F[8], vl, F[1] & 0x10);
            if ((F[1] & 4) == 0) {
                result[0x13] += (s32) (((s64) vl * F[20]) >> 12);
                result[0x14] += (s32) (((s64) vl * F[21]) >> 12);
                result[0x15] += (s32) (((s64) vl * F[22]) >> 12);
            }
            if ((F[1] & 2) == 0) {
                result[10] += (vl * F[11]) >> 12;
                result[11] += (vl * F[12]) >> 12;
                result[12] += (vl * F[13]) >> 12;
                result[13] += (vl * F[14]) >> 12;
                result[14] += (vl * F[15]) >> 12;
                result[15] += (vl * F[16]) >> 12;
            } else {
                result[10] += vl;
                result[14] += vl;
            }
            *result = *result & F[1];
        }
        nd = *(u8 **) (nd + 0x10);
    } while (nd != 0);
    VEC_CrossProduct(result + 10, result + 13, result + 16);
    VEC_Normalize(result + 10, result + 10);
    VEC_Normalize(result + 16, result + 16);
    VEC_CrossProduct(result + 16, result + 10, result + 13);
    return 1;
}
