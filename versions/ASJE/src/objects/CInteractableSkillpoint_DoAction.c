/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

typedef struct {
    u8 pad[0x148];
    u8 id;
} Sim;
typedef struct {
    u8 pad0[4];
    Sim *sim;
    u8 pad8[8];
    u8 flags[1];
} O;

extern s32 gScreen;
extern GameWorld *gWorld;
extern GameState *gState;
void CControllerManager_SendMessage(void *a, s32 b, void *c, s32 d);
static inline void SetBit(u32 *bits, s32 n) {
    u32 mask     = 1 << (n & 31);
    bits[n >> 5] = (bits[n >> 5] & ~mask) | mask;
}

/* Picks up a skill point: sends message 0x21 to the player and ticks the object id (0x47 to 0x4B) in the State +4
 * bits so it is not offered again. */
s32 CInteractableSkillpoint_DoAction(O *self, s32 actionIndex) {

    if (self->flags[actionIndex] == 1) {
        if (gScreen == 0) {
            gScreen = 1;
        } else {
            gScreen = 0;
        }
        CControllerManager_SendMessage(((u8 *) gWorld->player) + 0x128, 0x21, self->sim, 2);
        SetBit((u32 *) ((u8 *) gState + 4), self->sim->id);
        if (gScreen == 0) {
            gScreen = 1;
        } else {
            gScreen = 0;
        }
        return 6;
    } else {
        return 0;
    }
}
