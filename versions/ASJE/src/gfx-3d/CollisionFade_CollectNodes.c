/* compiler: 1.2/sp2p3 */
#include "classes.h"
typedef enum {
    ONE = 1
} OE;

extern u8 data_0213f838;
extern u8 data_02134ef8;
extern u8 data_02134ee8;

void sprintf();
s32 NNS_G3dGetResDictIdxByName(u8 *a, u8 *b);

/* Looks in the scenery model for nodes named Collision<N>_0, Collision<N>_1... and stores their indices per group
 * if store is non-zero; returns the number of groups. */
s32 CollisionFade_CollectNodes(u8 *fade, s32 store) {
    s32 nodeIndex;
    u32 i;
    s32 suffix;
    OE one;
    s32 groupOffset;
    s32 groupCount;
    u32 nodeCount;
    u8 *modelRes;
    u8 *q;
    u8 *q2;
    u8 *group;
    u8 *nodeDict;
    s32 oldCount;

    groupCount = 0;
    modelRes   = *(u8 **) (*(u8 **) fade + 0x5C);
    i          = 0;
    q          = modelRes + *(u16 *) (modelRes + 0xE);
    q2         = modelRes + *(s32 *) (q + 0xC);
    nodeCount  = q2[0x17];
    if (i < nodeCount) {
        one         = ONE;
        groupOffset = 0;
        do {
            sprintf(&data_0213f838, &data_02134ee8, i + 1);
            modelRes  = *(u8 **) (*(u8 **) fade + 0x5C);
            q         = modelRes + *(u16 *) (modelRes + 0xE);
            q2        = modelRes + *(s32 *) (q + 0xC);
            nodeDict  = q2 + 0x40;
            nodeIndex = NNS_G3dGetResDictIdxByName(nodeDict, &data_0213f838);
            if (nodeIndex != -1) {
                if (store != 0) {
                    group                 = (u8 *) ((CollisionFade *) fade)->groups + groupOffset;
                    oldCount              = group[1];
                    group[1]              = oldCount + 1;
                    (group + oldCount)[3] = nodeIndex;
                }
                suffix = one;
                do {
                    sprintf(&data_0213f838, &data_02134ef8, i + 1, suffix);
                    suffix += 1;
                    modelRes  = *(u8 **) (*(u8 **) fade + 0x5C);
                    q         = modelRes + *(u16 *) (modelRes + 0xE);
                    q2        = modelRes + *(s32 *) (q + 0xC);
                    nodeDict  = q2 + 0x40;
                    nodeIndex = NNS_G3dGetResDictIdxByName(nodeDict, &data_0213f838);
                    if ((nodeIndex != -1) && (store != 0)) {
                        group                 = (u8 *) ((CollisionFade *) fade)->groups + groupOffset;
                        oldCount              = group[1];
                        group[1]              = oldCount + 1;
                        (group + oldCount)[3] = nodeIndex;
                    }
                } while (nodeIndex != -1);
                groupOffset += 0x14;
                groupCount += 1;
            }
            i += 1;
        } while (i < nodeCount);
    }
    return groupCount;
}
