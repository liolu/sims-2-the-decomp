/* compiler: 1.2/sp2p3 -O4,p -lang c99 -inline on,noauto */
/* NNSi_G3dGetTexPatAnmFV from https://github.com/Yokimitsuro/khdays-decomp libs/nns/g3d/calls/NNSi_G3dGetTexPatAnmFV.c
 * (license: CC0-1.0), reused by tools/donor_match.py */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long u32;
typedef short s16;
typedef signed long s32;
typedef s16 fx16;
typedef s32 fx32;
typedef struct NNSG3dResDictTreeNode_ {
    u8 refBit;
    u8 idxLeft;
    u8 idxRight;
    u8 idxEntry;
} NNSG3dResDictTreeNode;
typedef struct NNSG3dResDict_ {
    u8 revision;
    u8 numEntry;
    u16 sizeDictBlk;
    u16 dummy_;
    u16 ofsEntry;
    NNSG3dResDictTreeNode node[1];
} NNSG3dResDict;
typedef struct NNSG3dResAnmHeader_ {
    u8 category0;
    u8 revision;
    u16 category1;
} NNSG3dResAnmHeader;
typedef struct NNSG3dResDictTexPatAnmData_ {
    u16 numFV;
    u16 flag;
    fx16 ratioDataFrame;
    u16 offset;
} NNSG3dResDictTexPatAnmData;
typedef struct NNSG3dResTexPatAnm_ {
    NNSG3dResAnmHeader anmHeader;
    u16 numFrame;
    u8 numTex;
    u8 numPltt;
    u16 ofsTexName;
    u16 ofsPlttName;
    NNSG3dResDict dict;
} NNSG3dResTexPatAnm;
typedef struct NNSG3dResTexPatAnmFV_ {
    u16 idxFrame;
    u8 idTex;
    u8 idPltt;
} NNSG3dResTexPatAnmFV;
extern const NNSG3dResDictTexPatAnmData *NNSi_G3dGetTexPatAnmDataByIdx(const NNSG3dResTexPatAnm *pPatAnm, u32 idx);
extern const NNSG3dResDictTexPatAnmData *NNSi_G3dGetTexPatAnmDataByIdx(const NNSG3dResTexPatAnm *pPatAnm, u32 idx);

/* Returns the key frame (texture and palette) of material matIndex that applies at frame frame of animation
 * patAnm. */
const NNSG3dResTexPatAnmFV *NNSi_G3dGetTexPatAnmFV(const NNSG3dResTexPatAnm *patAnm, u32 matIndex, u32 frame) {
    {
        const NNSG3dResDictTexPatAnmData *pAnmData = NNSi_G3dGetTexPatAnmDataByIdx(patAnm, matIndex);
        {

            const NNSG3dResTexPatAnmFV *keyFrames = (const NNSG3dResTexPatAnmFV *) ((u8 *) patAnm + pAnmData->offset);

            const u32 guessIndex = (u32) ((fx32) pAnmData->ratioDataFrame * frame >> 12);

            {
                u32 keyIndex = guessIndex;

                while (keyIndex > 0 && keyFrames[keyIndex].idxFrame >= frame) {
                    keyIndex--;
                }

                while (keyIndex + 1 < pAnmData->numFV && keyFrames[keyIndex + 1].idxFrame <= frame) {
                    keyIndex++;
                }

                return &keyFrames[keyIndex];
            }
        }
    }
}
