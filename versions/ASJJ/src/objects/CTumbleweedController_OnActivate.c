/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

void Actor_PlayAnim(void *a, s32 b, s32 c, s32 d);
void CRandomWalkControllerParams_Ctor(u8 *p);
void Actor_AddController(void *a, s32 b, u8 *c, u8 *d);
void ControllerParams_Dtor(u8 *p);

/* On activation, plays animation 3 of the tumbleweed and adds a random walk to it (controller 10). */
void CTumbleweedController_OnActivate(CTumbleweedController *self) {
    volatile s32 sp0;
    u8 walkParams[0x28];

    sp0 = 0;
    Actor_PlayAnim(self->actor, 3, 0, 1);
    CRandomWalkControllerParams_Ctor(walkParams);
    ((CRandomWalkControllerParams *) walkParams)->useCharacterAnims = 0;
    ((CRandomWalkControllerParams *) walkParams)->pauseBetweenWalks = 0;
    Actor_AddController(((CController *) ((u8 *) self))->actor, 10, walkParams, ((u8 *) self));
    ControllerParams_Dtor(walkParams);
}
