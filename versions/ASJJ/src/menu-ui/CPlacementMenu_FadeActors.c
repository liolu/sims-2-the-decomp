/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

extern void *CListManager_GetHead(void *);
extern s32 gScreen;
extern u8 gActorLists[];
extern GameWorld *gWorld;

/* Gradually makes the player and the type 2 actors transparent while the menu opens, following the progress at
 * +0x68. */
void CPlacementMenu_FadeActors(CPlacementMenu *self) {
    volatile s32 tmp[4];
    s32 alpha;
    s32 x;
    enum {
        KK = 0x20000
    } k;
    u8 *node;

    k      = KK;
    tmp[0] = k;
    tmp[2] = k;
    alpha  = self->moveProgress;
    tmp[1] = alpha;
    x      = (s32) (((long long) (0x1000 - alpha) * k + 0x800) >> 12);
    alpha  = x >> 12;
    if (gScreen == 0) {
        gScreen = 1;
    } else {
        gScreen = 0;
    }
    node = (u8 *) CListManager_GetHead(gActorLists + gScreen * 0x34);
    if (node != 0) {
        do {
            u8 *actor = *(u8 **) node;
            if (*(u16 *) (actor + 0xC) == 2) {
                actor[0x210] = (u8) alpha;
            }
            node = *(u8 **) (node + 4);
        } while (node != 0);
    }
    (((u8 *) gWorld->player))[0x210] = (u8) alpha;
    if (gScreen == 0) {
        gScreen = 1;
    } else {
        gScreen = 0;
    }
}
