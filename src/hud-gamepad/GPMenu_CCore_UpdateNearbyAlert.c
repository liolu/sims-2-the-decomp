/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK CActorSprite_PlayAnimScript(void *, s32, M2C_UNK);
typedef struct {
    s32 v;
} W;
M2C_UNK World_ListTargetsByAngle(void *, s32, W, M2C_UNK *);
M2C_UNK Sound_Play(s32);
extern void *gWorld;
extern s32 gScreen;

/* Outside the Interact tab, blinks the marker +0x5C (animation 0x8BB, sound 0x169) when a target is within 10
 * units of the player. */
void GPMenu_CCore_UpdateNearbyAlert(GPMenu_CCore *self) {
    u8 targetList[0x20C];
    W *range;
    GameWorld *g;
    s32 isNearby;
    void *marker;
    void *hiddenMarker;
    void *shownMarker;

    range = (W *) targetList;
    if (gScreen == 0) {
        gScreen = 1;
    } else {
        gScreen = 0;
    }
    g                                = gWorld;
    ((volatile s32 *) targetList)[0] = 0xA000;
    World_ListTargetsByAngle(g, (s32) g->player, *range, (M2C_UNK *) (targetList + 4));
    if (gScreen == 0) {
        gScreen = 1;
    } else {
        gScreen = 0;
    }
    if (targetList[0x204] != 0) {
        isNearby = 1;
    } else {
        isNearby = 0;
    }
    if (isNearby != 0) {
        marker = self->tabMarkers;
        if ((M2C_FIELD(marker, s32 *, 4) & 1) != 1) {
            CActorSprite_PlayAnimScript(marker, 0x8BB, 0);
            shownMarker                      = self->tabMarkers;
            M2C_FIELD(shownMarker, s32 *, 4) = (s32) (M2C_FIELD(shownMarker, s32 *, 4) | 1);
            Sound_Play(0x169);
        }
    }
    if (isNearby == 0) {
        hiddenMarker                      = self->tabMarkers;
        M2C_FIELD(hiddenMarker, s32 *, 4) = (s32) (M2C_FIELD(hiddenMarker, s32 *, 4) & ~1);
    }
}
