/* compiler: 1.2/sp2p3 -O4,p -lang c99 -inline on,noauto */
/* func_02071254 from https://github.com/GoldieLeGenie/DQIV-DECOMP libs/NitroSystem/src/g3d/g3d_si3d.c (license: none), reused
 * by tools/donor_match.py */
typedef unsigned int u32;
typedef long long s64;
typedef int s32;
typedef s32 BOOL;
typedef long fx32;
typedef struct {
    fx32 x;
    fx32 y;
    fx32 z;
} UnkVecFx32;
typedef struct {
    fx32 m[3][3];
} UnkMtxFx33;
typedef struct {
    u32 flag;
    UnkVecFx32 scale;
    UnkVecFx32 scaleEx0;
    UnkVecFx32 scaleEx1;
    UnkMtxFx33 rot;
    UnkVecFx32 trans;
} UnkJntAnmResult;
extern void NNS_G3dGeBufferOP_N(u32 op, const void *args, u32 num);

/* Sends the matrix commands for joint result joint using the Softimage 3D scaling rule. */
void NNSi_G3dSendJointSRTSi3d(const UnkJntAnmResult *joint) {
    BOOL needTrans = 0;
    u32 exFlag     = joint->flag & 0x18;

    if (exFlag == 0) {
        NNS_G3dGeBufferOP_N(0x1b, &joint->scaleEx1, 3);
    }

    if (!(joint->flag & 4)) {
        if (exFlag != 0) {
            needTrans = 1;
        } else {
            UnkVecFx32 scaledTrans;
            scaledTrans.x = ((fx32) (((s64) (joint->trans.x) * (joint->scaleEx0.x)) >> 12));
            scaledTrans.y = ((fx32) (((s64) (joint->trans.y) * (joint->scaleEx0.y)) >> 12));
            scaledTrans.z = ((fx32) (((s64) (joint->trans.z) * (joint->scaleEx0.z)) >> 12));
            NNS_G3dGeBufferOP_N(0x1c, &scaledTrans, 3);
        }
    }

    if (!(joint->flag & 2)) {
        if (needTrans) {
            NNS_G3dGeBufferOP_N(0x19, &joint->rot, 12);
        } else {
            NNS_G3dGeBufferOP_N(0x1a, &joint->rot, 9);
        }
    } else {
        if (needTrans) {
            NNS_G3dGeBufferOP_N(0x1c, &joint->trans, 3);
        }
    }

    if (exFlag == 0) {
        NNS_G3dGeBufferOP_N(0x1b, &joint->scaleEx0, 3);
    }

    if (!(joint->flag & 1)) {
        NNS_G3dGeBufferOP_N(0x1b, &joint->scale, 3);
    }
}
