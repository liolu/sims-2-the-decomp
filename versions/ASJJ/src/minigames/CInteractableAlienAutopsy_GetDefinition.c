/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

extern void *gState;
void Text_SetThirdNumber(s32 n);
void ObjectDef_GetObject(s32 v);

/* Counts the mummified aliens (object 0x131) in the 6 pockets, puts this number in name parameter @3, then returns
 * the ObjectDef entry. */
void CInteractableAlienAutopsy_GetDefinition(CInteractableAlienAutopsy *self) {
    s32 mummyCount;
    s32 i;
    s32 count;
    GameState *g;

    mummyCount = 0;
    g          = gState;
    count      = g->pocketCount;
    for (i = 0; i < count; i++) {
        if (((u16 *) g->pockets)[i] == 0x131) {
            mummyCount++;
        }
    }
    Text_SetThirdNumber(mummyCount);
    ObjectDef_GetObject(self->actor->id);
}
