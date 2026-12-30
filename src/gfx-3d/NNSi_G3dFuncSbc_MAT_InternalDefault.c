/* compiler: 1.2/sp2p3 -O4,p -lang c99 -inline on,noauto */
/* func_02076a44 from https://github.com/chasmlol/nintendogs-decomp src/arm9/func_02076a44.c (license: none), reused by
 * tools/donor_match.py */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed short s16;
typedef signed int s32;
extern u8 data_02143214[];
extern u8 NNS_G3dGlb[];
extern u8 data_0212b2f8[];
extern void NNS_G3dGeBufferOP_N(s32 a, u32 *b, s32 c);

/* Default material handler: builds or reuses the material result, applies animations and callbacks, and sends the
 * material commands. */
void NNSi_G3dFuncSbc_MAT_InternalDefault(u8 *renderState, s32 option, s32 matData, u32 matIndex) {
    u8 *matResult;
    u32 mask;
    s32 timing;
    s32 bVar8;
    u32 commands[7];
    u32 fl;
    u32 v3;
    s32 cache;
    s32 iVar5;
    u32 *texParams;
    u8 *b4;
    u32 off;
    u32 stride;
    u32 qq;

    *(u8 *) (renderState + 0xad)  = (u8) matIndex;
    *(u32 *) (renderState + 8)    = *(u32 *) (renderState + 8) | 8;
    *(u8 **) (renderState + 0xb0) = renderState + 0xf4;
    timing                        = (*(s32 *) (renderState + 0x1c) != 0) ? *(u8 *) (renderState + 0x90) : 0;
    if (timing == 1) {
        *(u32 *) (renderState + 8) = *(u32 *) (renderState + 8) & 0xffffffbf;
        ((void (*)(u8 *))(*(s32 *) (renderState + 0x1c)))(renderState);
        timing = (*(s32 *) (renderState + 0x1c) != 0) ? *(u8 *) (renderState + 0x90) : 0;
        mask   = *(u32 *) (renderState + 8) & 0x40;
    } else {
        mask = 0;
    }
    if (mask == 0) {
        cache = *(s32 *) (*(s32 *) (renderState + 4) + 0x38);
        if (cache == 0) {
            goto main_path;
        }
        if ((*(u32 *) (renderState + 8) & 0x80) != 0) {
            goto main_path;
        }
        matResult = (u8 *) (matIndex * 0x38 + cache);
        goto store_puVar6;
    main_path:
        if ((option == 0x20 || option == 0x40) &&
            ((1u << (matIndex & 0x1f)) & *(u32 *) (renderState + (matIndex >> 5) * 4 + 0xbc)) != 0) {
            if (cache != 0) {
                matResult = (u8 *) (matIndex * 0x38 + cache);
            } else {
                matResult = data_02143214 + matIndex * 0x38;
            }
        } else {
            if (cache != 0) {
                *(u32 *) (renderState + 0xbc + (matIndex >> 5) * 4) =
                    *(u32 *) (renderState + 0xbc + (matIndex >> 5) * 4) | (1u << (matIndex & 0x1f));
                matResult = (u8 *) (matIndex * 0x38 + *(s32 *) (*(s32 *) (renderState + 4) + 0x38));
            } else {
                if (option == 0x40) {
                    *(u32 *) (renderState + 0xbc + (matIndex >> 5) * 4) =
                        *(u32 *) (renderState + 0xbc + (matIndex >> 5) * 4) | (1u << (matIndex & 0x1f));
                    matResult = data_02143214 + matIndex * 0x38;
                } else {
                    matResult = renderState + 0xf4;
                }
            }
            *(u32 *) matResult = 0;
            iVar5              = *(s32 *) (renderState + 0xd8);
            b4                 = (u8 *) (iVar5 + 4);
            off                = *(u16 *) (iVar5 + 10);
            stride             = *(u16 *) (b4 + off);
            qq                 = *(u32 *) (b4 + off + stride * matIndex + 4);
            if (*(u16 *) (iVar5 + qq + 30) & 0x20) {
                *(u32 *) matResult = *(u32 *) matResult | 0x20;
            }
            mask                   = ((u32 *) data_0212b2f8)[(*(u16 *) (matData + 0x1e) >> 6) & 7];
            ((u32 *) matResult)[1] = *(u32 *) (NNS_G3dGlb + 0x94) & ~mask | *(u32 *) (matData + 4) & mask;
            mask                   = ((u32 *) data_0212b2f8)[(*(u16 *) (matData + 0x1e) >> 9) & 7];
            ((u32 *) matResult)[2] = *(u32 *) (NNS_G3dGlb + 0x98) & ~mask | *(u32 *) (matData + 8) & mask;
            ((u32 *) matResult)[3] = *(u32 *) (NNS_G3dGlb + 0x9c) & ~*(u32 *) (matData + 0x10) |
                                     *(u32 *) (matData + 0xc) & *(u32 *) (matData + 0x10);
            ((u32 *) matResult)[4] = *(u32 *) (matData + 0x14);
            ((u32 *) matResult)[5] = *(u16 *) (matData + 0x1c);
            if ((*(u16 *) (matData + 0x1e) & 1) != 0) {
                texParams = (u32 *) (matData + 0x2c);
                if ((*(u16 *) (matData + 0x1e) & 2) == 0) {
                    ((u32 *) matResult)[6] = texParams[0];
                    ((u32 *) matResult)[7] = texParams[1];
                    texParams              = texParams + 2;
                } else {
                    *(u32 *) matResult = *(u32 *) matResult | 1;
                }
                if ((*(u16 *) (matData + 0x1e) & 4) == 0) {
                    *(s16 *) (matResult + 0x20) = *(s16 *) texParams;
                    *(s16 *) (matResult + 0x22) = *(s16 *) ((u8 *) texParams + 2);
                    texParams                   = texParams + 1;
                } else {
                    *(u32 *) matResult = *(u32 *) matResult | 2;
                }
                if ((*(u16 *) (matData + 0x1e) & 8) == 0) {
                    ((u32 *) matResult)[9]  = texParams[0];
                    ((u32 *) matResult)[10] = texParams[1];
                } else {
                    *(u32 *) matResult = *(u32 *) matResult | 4;
                }
                *(u32 *) matResult = *(u32 *) matResult | 8;
            }
            cache = *(s32 *) (renderState + 4);
            if (*(s32 *) (cache + 8) != 0 &&
                ((1u << (matIndex & 0x1f)) & *(u32 *) (cache + (matIndex >> 5) * 4 + 0x3c)) != 0) {
                ((void (*)(u8 *, s32, u32))(*(s32 *) (cache + 0xc)))(matResult, *(s32 *) (cache + 8), matIndex);
            }
            if ((*(u32 *) matResult & 0x18) != 0) {
                *(u16 *) (matResult + 0x2c) = *(u16 *) (matData + 0x20);
                *(u16 *) (matResult + 0x2e) = *(u16 *) (matData + 0x22);
                ((u32 *) matResult)[0xc]    = *(u32 *) (matData + 0x24);
                ((u32 *) matResult)[0xd]    = *(u32 *) (matData + 0x28);
            }
        }
    store_puVar6:
        *(u8 **) (renderState + 0xb0) = matResult;
    }
    if (timing == 2) {
        *(u32 *) (renderState + 8) = *(u32 *) (renderState + 8) & 0xffffffbf;
        ((void (*)(u8 *))(*(s32 *) (renderState + 0x1c)))(renderState);
        timing = (*(s32 *) (renderState + 0x1c) != 0) ? *(u8 *) (renderState + 0x90) : 0;
        mask   = *(u32 *) (renderState + 8) & 0x40;
    } else {
        mask = 0;
    }
    if (mask == 0) {
        matResult = *(u8 **) (renderState + 0xb0);
        v3        = ((u32 *) matResult)[3];
        if ((v3 & 0x1f0000) != 0) {
            if ((*(u32 *) matResult & 0x20) != 0) {
                ((u32 *) matResult)[3] = v3 & ~0x1f0000;
            }
            *(u32 *) (renderState + 8) = *(u32 *) (renderState + 8) & 0xfffffffd;
            if ((*(u32 *) (renderState + 8) & 0x100) == 0) {
                commands[0] = 0x293130;
                commands[1] = ((u32 *) matResult)[1];
                commands[2] = ((u32 *) matResult)[2];
                commands[3] = ((u32 *) matResult)[3];
                commands[4] = 0x2b2a;
                commands[5] = ((u32 *) matResult)[4];
                commands[6] = ((u32 *) matResult)[5];
                NNS_G3dGeBufferOP_N((s32) commands[0], commands + 1, 6);
                if ((*(u32 *) matResult & 0x18) != 0) {
                    ((void (*)(u8 *))(*(s32 *) (renderState + 0xf0)))(matResult);
                }
            }
        } else {
            *(u32 *) (renderState + 8) = *(u32 *) (renderState + 8) | 2;
        }
    }
    if (timing != 3) {
        return;
    }
    *(u32 *) (renderState + 8) = *(u32 *) (renderState + 8) & 0xffffffbf;
    ((void (*)(u8 *))(*(s32 *) (renderState + 0x1c)))(renderState);
}
