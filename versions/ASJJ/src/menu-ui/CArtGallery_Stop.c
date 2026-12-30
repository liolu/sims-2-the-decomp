/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

M2C_UNK ActorList_DestroyAll(s32);
M2C_UNK RomBin_Unload(s32);
M2C_UNK Sound_Stop(s32);

extern void *gArtGallery;
extern s32 gScreen;
extern u8 gActorLists;

/* Closes the painting screen: restores color 4, destroys the buttons, unloads the palette file 0x178C and stops
 * the brush sound. */
void CArtGallery_Stop(CArtGallery *self) {
    s32 soundHandle;
    *(s32 *) ((u8 *) gArtGallery + 0x600) = 4;
    ActorList_DestroyAll((s32) ((u8 *) &gActorLists + gScreen * 0x34));
    RomBin_Unload(0x178C);
    soundHandle = self->brushSound;
    if (-1 == soundHandle) {
        return;
    }
    Sound_Stop(soundHandle);
}
