/* compiler: 1.2/sp2p3 */
typedef unsigned char u8;
typedef unsigned short u16;
typedef int s32;
typedef struct {
    u8 p0[4];
    u8 sub[0x68];
    s32 f6c;
    u8 p1[4];
    s32 f74;
    u8 p2[0x34];
    u16 b0 : 1;
    u16 b1 : 1;
    u16 b2 : 1;
    u16 b3 : 1;
    u16 b4 : 1;
    u16 b5 : 1;
    u16 b6 : 1;
    u16 rest : 9;
    u16 pad;
    u16 f_b0;
    u8 p3[0xc];
    u8 c_be;
    u8 c_bf;
} O;
extern void ModelAnimSlot_Release(void *);
extern void NNS_G3dRenderObjRemoveAnmObj(void *, s32);

/* Stops and frees the main animation if playing, resets the current index to 0xFFFF and empties the pending
 * animation queue. */
void ModelAnim_Stop(O *anim) {
    s32 slotObject;
    if (anim->b2 != 0) {
        if (anim->b6 == 1) {
            slotObject = anim->f74;
            if (slotObject != 0) {
                NNS_G3dRenderObjRemoveAnmObj(anim->sub, slotObject);
                ModelAnimSlot_Release(&anim->f74);
            }
        } else {
            slotObject = anim->f6c;
            if (slotObject != 0) {
                NNS_G3dRenderObjRemoveAnmObj(anim->sub, slotObject);
                ModelAnimSlot_Release(&anim->f6c);
            }
        }
        anim->f_b0 = 0xFFFF;
        anim->b2   = 0;
        anim->b0   = 1;
    }
    anim->c_be = 0;
    anim->c_bf = 0;
}
