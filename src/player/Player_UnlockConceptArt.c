/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u16 id;
    u16 bit;
    void *arg;
} UnlockEntry;

typedef struct {
    u8 pad_00[0xc];
    u16 unlocks;
} Profile;

typedef struct {
    Profile *current;
    u8 pad_04[0x98];
    s32 index;
} SaveState;

typedef struct {
    u8 pad_00[0x47a4];
    u32 unlocks;
} Game;

typedef struct {
    u8 pad_00[0xe38];
    s32 message;
    s32 param;
    u8 done;
} Screen;

extern UnlockEntry gConceptArtUnlocks[12];
extern SaveState gLoadSave;
extern Game *gState;
extern Screen *gGame;

void *Text_GetString(void *);
void Text_SetFourthString(void);

static inline u32 GetUnlocks(void) {
    u32 *p   = &gState->unlocks;
    u32 mask = *p;

    if (gLoadSave.index != -1) {
        mask |= gLoadSave.current->unlocks;
    }
    return mask;
}

static inline int IsBitSet(u32 mask, u32 bit) {
    return (mask & (1 << bit)) != 0;
}

static inline void Unlock(u32 bit) {
    u32 *p = &gState->unlocks;

    *p |= 1 << bit;
}

/* Unlocks the concept art linked to NPC npcId (12 entries in gConceptArtUnlocks, bits at State+0x47A4) when they
 * become a friend, and shows text 0x995. */
void Player_UnlockConceptArt(u32 a0, u32 npcId) {
    int i;
    Screen *popup;

    for (i = 0; i < 12; i++) {
        if (npcId == gConceptArtUnlocks[i].id) {
            break;
        }
    }
    if (i >= 12) {
        return;
    }
    if (IsBitSet(GetUnlocks(), (u32) gConceptArtUnlocks[i].bit)) {
        return;
    }
    Unlock(gConceptArtUnlocks[i].bit);
    Text_GetString(gConceptArtUnlocks[i].arg);
    Text_SetFourthString();
    popup          = gGame;
    popup->message = 0x995;
    popup->param   = -1;
    popup->done    = 0;
}
