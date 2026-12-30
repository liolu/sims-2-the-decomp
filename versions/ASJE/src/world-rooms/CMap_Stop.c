/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Word0213e584 {
    s32 value;
} Word0213e584;

extern u8 *gWorld;
extern u8 *gState;
extern Word0213e584 data_0213e444;
void CHudDisplay_HideNotification(void *);
void World_UnloadRoom(void *);
void Weather_Set(void *, s32, Word0213e584);
void Weather_Update(void *);
void Sound_StopAll(void);

/* Leaves the room: clears the message banner, destroys the world, removes the weather effect and stops all sounds. */
void CMap_Stop(u8 *self) {
    CHudDisplay_HideNotification(self + 0x24);
    World_UnloadRoom(gWorld);
    Weather_Set(gState + 0x4648, 1, data_0213e444);
    Weather_Update(gState + 0x4648);
    Sound_StopAll();
}
