/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

extern u8 data_02117e04;
extern u8 data_02117de4;
extern u8 data_0212fcc8;
extern u8 *volatile gWorld;

void *CObjBgCollision_GetShape(void *, s32);
s32 Sound_Stop(s32);
s32 Sound_PlayAt(s32, void *);
s32 World_GetZoneCount(void *, s32);
s32 World_GetZone(void *, s32, s32);
s32 Zone_Contains(s32, s32);

/* Plays the sounds carried by the animation shapes (+0x15): 1 and 0x1E footsteps according to the ground, 2 stop,
 * else table data_0212fcc8. */
void CModelAnimActor_PlayAnimSounds(CModelAnimActor *self) {
    s32 i;
    u8 *shape;
    s32 noSound;
    s32 sp8;
    s32 one;
    s32 sp0c;
    s32 sp10;
    s32 noHandle;
    s32 soundId;
    s32 onZone;
    s32 zoneCount;
    s32 k;
    s32 footIndex;
    s32 zoneType;
    s32 eventType;
    s32 surfaceSound;
    s32 roomId;

    i = 0;
    if ((s32) self->shapeCount <= 0) {
        return;
    }
    noSound  = 0x2A0;
    sp0c     = 0;
    sp8      = 0;
    sp10     = 0;
    one      = 1;
    zoneType = 0x10;
    noHandle = -1;
    do {
        shape = (u8 *) CObjBgCollision_GetShape((u8 *) self + 0x24, i);
        if (shape[0x15] != 0) {
            soundId = noSound;
            switch (shape[0x15]) {
                case 1:
                case 0x1E:
                    Sound_Stop(self->soundHandle);
                    onZone    = sp8;
                    zoneCount = World_GetZoneCount(gWorld, zoneType);
                    if (zoneCount > 0) {
                        k = sp0c;
                        if (zoneCount > 0) {
                            do {
                                if (Zone_Contains(World_GetZone(gWorld, zoneType, k & 0xFF),
                                                  *(s32 *) (gWorld + 0xF8) + 0x78) != 0) {
                                    onZone = one;
                                    break;
                                }
                                k++;
                            } while (k < zoneCount);
                        }
                    }
                    eventType    = shape[0x15];
                    roomId       = *(s32 *) (gWorld + 0xF4);
                    surfaceSound = *(u8 *) (&data_02117e04 + roomId * 2 + onZone);
                    footIndex    = (eventType != 1) ? one : sp10;
                    soundId      = *(u16 *) (&data_02117de4 + surfaceSound * 4 + footIndex * 2);
                    break;
                case 2:
                    Sound_Stop(self->soundHandle);
                    self->soundHandle = noHandle;
                    break;
                default:
                    soundId = *(u16 *) (&data_0212fcc8 + shape[0x15] * 2);
                    break;
            }
            if (soundId != 0x2A0) {
                self->soundHandle = Sound_PlayAt(soundId, (u8 *) &self->pos.x);
            }
        }
    } while (++i < (s32) self->shapeCount);
}
