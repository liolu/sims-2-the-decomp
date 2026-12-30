/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

extern GameState *gState;
void Text_SetThirdNumber(s32 n);
void ObjectDef_GetObject(s32 v);

/* Counts the mummified aliens (object 0x131) in the 6 pockets, puts this number in name parameter @3, then returns
 * the ObjectDef entry. */
void CInteractableAlienAutopsy_GetDefinition(CInteractableAlienAutopsy *self) {
    s32 mummyCount;
    s32 i;

    mummyCount = 0;

    for (i = 0; i < 6; i++) {
        if (((u16 *) gState->pockets)[i] == 0x131) {
            mummyCount++;
        }
    }
    Text_SetThirdNumber(mummyCount);
    ObjectDef_GetObject(self->actor->id);
}
