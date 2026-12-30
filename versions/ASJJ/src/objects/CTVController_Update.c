/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

extern void TexImage_Ctor(void *, s32);
extern void TexImage_LoadRawWithPalette(void *, u32, s32, s32, s32);
extern void ModelRes_SetImage(u8 *, void *);
extern void TexImage_Dtor(void *);

extern u8 gTvFrameDurations[];
extern u8 gTvFrames[];
extern u8 gTvChannels[];

/* Cycles the pictures of the current channel (+0x31): 32 x 32 files from table gTvFrames, durations from
 * gTvChannels, frame counts from gTvFrameDurations. */
void CTVController_Update(u8 *self) {
    s32 texImage[9];
    u8 *tv = self;

    if (((CTVController *) tv)->isOn == 0) {
        return;
    }
    if (((CTVController *) tv)->frameTimer <= 0) {
        return;
    }
    ((CTVController *) tv)->frameTimer = ((CTVController *) tv)->frameTimer - 1;
    if (((CTVController *) tv)->frameTimer > 0) {
        return;
    }
    ((CTVController *) tv)->frameIndex = ((CTVController *) tv)->frameIndex + 1;
    if (((CTVController *) tv)->frameIndex >= gTvFrameDurations[((CTVController *) tv)->channel]) {
        ((CTVController *) tv)->frameIndex = 0;
    }
    TexImage_Ctor(texImage, 0xffff);
    TexImage_LoadRawWithPalette(
        texImage,
        *(u16 *) (*(u8 **) (gTvFrames + ((CTVController *) tv)->channel * 4) + ((CTVController *) tv)->frameIndex * 2), 0x20,
        0x20, 4);
    ModelRes_SetImage(((u8 *) ((CTVController *) tv)->actor) + 0x1a4, texImage);
    ((CTVController *) tv)->frameTimer = gTvChannels[((CTVController *) tv)->channel];
    TexImage_Dtor(texImage);
}
