/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"
struct VA {
    virtual void f0();
    virtual void f1();
};

extern "C" M2C_UNK CCreateASim_SaveLook(void *);
extern "C" M2C_UNK Camera_OnStateChange(void);
extern "C" M2C_UNK ActorList_DestroyAll(s32);
extern "C" s32 Game_GetPendingMenuId(void *, s32);
extern "C" M2C_UNK Render3D_SetVramMode(void *, s32, s32);
extern "C" M2C_UNK Music_StopAll(void);
extern "C" s32 gScreen;
extern "C" u8 gActorLists[];
extern "C" u8 gCamera[];
extern "C" void *gGame;
extern "C" void *gRenderer;

/* Closes Create-a-Sim: saves the look, destroys the set, the two Sims and the sprites, puts the camera back in
 * state 3 and stops the music. */
extern "C" void CCreateASim_Stop(void *self) {
    void *obj;
    s32 i;
    s32 zero;
    s32 pendingMenuId;

    CCreateASim_SaveLook(self);
    if (gScreen == 0) {
        gScreen = 1;
    } else {
        gScreen = 0;
    }
    *(s32 *) ((u8 *) gCamera + 0x268) = *(s32 *) ((u8 *) gCamera + 0x264);
    *(s32 *) ((u8 *) gCamera + 0x264) = 3;
    Camera_OnStateChange();
    obj = ((CCreateASim *) self)->setModel;
    if (obj != NULL) {
        if (obj != NULL) {
            ((VA *) obj)->f1();
        }
        ((CCreateASim *) self)->setModel = NULL;
    }
    i    = 0;
    zero = 0;
    do {
        obj = ((void **) &((CCreateASim *) self)->sims)[i];
        if (obj != NULL) {
            if (obj != NULL) {
                ((VA *) obj)->f1();
            }
            ((void **) &((CCreateASim *) self)->sims)[i] = (void *) zero;
        }
        i += 1;
    } while (i < 2);
    ActorList_DestroyAll((gScreen * 0x34) + (s32) (&gActorLists[0]));
    pendingMenuId = Game_GetPendingMenuId(gGame, gScreen);
    if (pendingMenuId == 0x18) {
        Render3D_SetVramMode(gRenderer, 4, 0);
    }
    if (gScreen == 0) {
        gScreen = 1;
    } else {
        gScreen = 0;
    }
    Music_StopAll();
}
