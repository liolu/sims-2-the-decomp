/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

typedef struct Sounds02010a80 {
    s32 ids[2];
} Sounds02010a80;

extern Sounds02010a80 data_0212f748;
s32 Random_GetRange(s32, s32);
void Sound_PlayAt(s32, void *);

/* Plays the opening sound according to the door id: 0xD2 freezer (5), 0xD3 furnace (6), other sounds for 0x16,
 * 0x17 and 0x1D, else one of two at random. */
void CActorMapExit_PlayOpenSound(CActorMapExit *self) {
    s32 sound;
    u16 doorId = self->id;
    if (doorId == 5) {
        sound = 0xD2;
    } else if (doorId == 6) {
        sound = 0xD3;
    } else if (doorId == 0x17) {
        sound = 0x268;
    } else if (doorId == 0x1D) {
        sound = 0xCB;
    } else if (doorId == 0x16) {
        sound = 0x4D;
    } else {
        Sounds02010a80 choices = data_0212f748;
        sound                  = choices.ids[Random_GetRange(0, 1000) % 2];
    }
    Sound_PlayAt(sound, (u8 *) &self->pos.x);
}
