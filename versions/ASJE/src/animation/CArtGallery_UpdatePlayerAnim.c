/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

extern GameWorld *gWorld;
extern u8 gArtGallery;

void Actor_PlayAnim(void *o, s32 a, s32 b, s32 c, s32 d);

/* Makes the hero paint on the 3D screen while the stylus draws: state machine at gArtGallery+0x34 using animations
 * 0x31, 0x32, 0x33 and 0x36. */
void CArtGallery_UpdatePlayerAnim(void) {
    CActor *hero;

    hero = gWorld->player;
    switch (*(s32 *) ((u8 *) &gArtGallery + 0x34)) {
        case 0:
            if (((u8 *) &gArtGallery)[0x39] == 0) {
                return;
            }
            *(s32 *) ((u8 *) &gArtGallery + 0x34) = 1;
            Actor_PlayAnim(hero, 0x32, 0, 1, 0);
            break;
        case 1:
            if (((u32) (hero->unk_1F8 << 31)) >> 31 != 1) {
                return;
            }
            *(s32 *) ((u8 *) &gArtGallery + 0x34) = 2;
            ((u8 *) &gArtGallery)[0x38]           = 0;
            Actor_PlayAnim(hero, 0x33, 0, 1, 0);
            break;
        case 2:
            if (((u8 *) &gArtGallery)[0x39] != 0) {
                ((u8 *) &gArtGallery)[0x38] = 1;
            }
            if (((u32) (hero->unk_1F8 << 31)) >> 31 != 1) {
                return;
            }
            if (((u8 *) &gArtGallery)[0x38] != 0) {
                ((u8 *) &gArtGallery)[0x38] = 0;
                Actor_PlayAnim(hero, 0x33, 0, 1, 0);
            } else {
                *(s32 *) ((u8 *) &gArtGallery + 0x34) = 5;
                Actor_PlayAnim(hero, 0x36, 0, 1, 0);
            }
            break;
        case 5:
            if (((u8 *) &gArtGallery)[0x39] != 0) {
                *(s32 *) ((u8 *) &gArtGallery + 0x34) = 2;
                Actor_PlayAnim(hero, 0x33, 0, 1, 0);
                break;
            }
            if (((u32) (hero->unk_1F8 << 31)) >> 31 != 1) {
                return;
            }
            *(s32 *) ((u8 *) &gArtGallery + 0x34) = 0;
            Actor_PlayAnim(hero, 0x31, 1, 1, 0);
            break;
    }
}
