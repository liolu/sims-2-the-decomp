/* compiler: 1.2/sp2p3 -O4,p -lang c99 -inline on,noauto */
/* GPMenu_CTabInteract_Open from https://github.com/GoldieLeGenie/DQIV-DECOMP libs/NitroSystem/src/g3d/g3d_anmblend.c (license:
 * none), reused by tools/donor_match.py */
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef int s32;
typedef s32 BOOL;
typedef struct UnkResAnmHeader {
    u8 unk_00;
    u8 unk_01;
    u16 unk_02;
} UnkResAnmHeader;
struct UnkAnmObj;
typedef void (*UnkAnmFunc)(void *result, struct UnkAnmObj *anm, u32 dataIdx);
typedef struct UnkAnmObj {
    s32 unk_00;
    s32 unk_04;
    UnkResAnmHeader *unk_08;
    UnkAnmFunc unk_0c;
    struct UnkAnmObj *unk_10;
    void *unk_14;
    u8 unk_18;
    u8 unk_19;
    u16 unk_1a[1];
} UnkAnmObj;

/* Combines the visibility of node node from all the animations of list anmObj; returns true if any targets it. */
BOOL NNSi_G3dAnmBlendVis(u32 *result, UnkAnmObj *anmObj, int node) {
    BOOL found;

    *result = 0;
    found   = 0;
    do {
        if (anmObj->unk_1a[node] & 0x100) {
            u32 visible;

            anmObj->unk_0c(&visible, anmObj, anmObj->unk_1a[node] & 0xff);
            *result |= visible;
            found = 1;
        }
        anmObj = anmObj->unk_10;
    } while (anmObj != 0);
    return found;
}
