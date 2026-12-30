/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

extern void ControllerParams_CopyCtor(void *, void *);
extern void Vec3_CopyCtor(void *, void *);
extern void Fx_CopyCtor(void *, void *);
extern void Actor_PushController(void *, s32, void *, void *);
extern void ControllerParams_Dtor(void *);

/* Copies the parameters useParams of a usable object, puts the target object position in them and pushes a
 * CUseObjectController (type 0x14). */
s32 CGuisseppiController_StartUseObject(void *self, void *useParams) {
    u8 frame[0x70];
    CGuisseppiController *o;
    u8 *src;
    u8 *params;
    u8 *objectPos;
    CActor *object;
    CActor *ownerActor;
    u16 objectId;
    u16 h2;
    s32 t1;
    s32 t2;
    s32 t3;

    ((u8 *) o) = (u8 *) self;
    src        = (u8 *) useParams;
    params     = frame + 0x14;
    ControllerParams_CopyCtor(params, src);
    Vec3_CopyCtor(frame + 0x24, src + 0x10);
    Fx_CopyCtor(params + 0x1c, src + 0x1c);
    Fx_CopyCtor(params + 0x20, src + 0x20);
    *(u8 *) (params + 0x24)  = src[0x24];
    *(u8 *) (params + 0x25)  = src[0x25];
    *(u8 *) (params + 0x26)  = src[0x26];
    *(u8 *) (params + 0x27)  = src[0x27];
    *(u8 *) (params + 0x28)  = src[0x28];
    *(u8 *) (params + 0x29)  = src[0x29];
    *(u8 *) (params + 0x2a)  = *(s8 *) (src + 0x2a);
    *(s32 *) (params + 0x2c) = *(s32 *) (src + 0x2c);
    *(s32 *) (params + 0x30) = *(s32 *) (src + 0x30);
    *(u8 *) (params + 0x34)  = src[0x34];
    *(u8 *) (params + 0x35)  = *(s8 *) (src + 0x35);
    *(u16 *) (params + 0x36) = *(u16 *) (src + 0x36);
    *(u16 *) (params + 0x38) = *(u16 *) (src + 0x38);
    *(u16 *) (params + 0x3a) = *(u16 *) (src + 0x3a);
    *(u16 *) (params + 0x3c) = *(u16 *) (src + 0x3c);
    *(u16 *) (params + 0x3e) = *(u16 *) (src + 0x3e);
    *(u16 *) (params + 0x40) = *(u16 *) (src + 0x40);
    *(s32 *) (params + 0x44) = *(s32 *) (src + 0x44);
    objectId                 = *(u16 *) (src + 0x48);
    h2                       = *(u16 *) (src + 0x4a);
    *(u16 *) (params + 0x48) = objectId;
    *(u16 *) (params + 0x4a) = h2;
    *(u16 *) (params + 0x4c) = *(u16 *) (src + 0x4c);
    *(u16 *) (params + 0x4e) = *(u16 *) (src + 0x4e);
    *(u16 *) (params + 0x50) = *(u16 *) (src + 0x50);
    *(u16 *) (params + 0x52) = *(u16 *) (src + 0x52);
    *(u16 *) (params + 0x54) = *(u16 *) (src + 0x54);
    *(u8 *) (params + 0x56)  = src[0x56];
    *(u8 *) (params + 0x57)  = src[0x57];
    object                   = o->targetObject;
    t1                       = object->pos.x;
    objectPos                = (u8 *) &object->pos.x;
    *(s32 *) (frame + 0x8)   = t1;
    *(s32 *) (frame + 0x24)  = t1;
    t2                       = *(s32 *) (objectPos + 4);
    *(s32 *) (frame + 0xc)   = t2;
    *(s32 *) (frame + 0x28)  = t2;
    t3                       = *(s32 *) (objectPos + 8);
    *(s32 *) (frame + 0x10)  = t3;
    *(s32 *) (frame + 0x2c)  = t3;
    *(s32 *) (frame + 0x0)   = 0;
    *(s32 *) (frame + 0x4)   = 0;
    *(s32 *) (frame + 0x30)  = 0;
    *(u16 *) (frame + 0x4e)  = 0;
    *(u16 *) (frame + 0x4c)  = 0xc8;
    objectId                 = o->targetObject->id;
    if (objectId >= 0xd1 && objectId <= 0xe8) {
        ownerActor = o->actor;
        if (ownerActor->id == 0xe) {
            frame[0x38] = 1;
        }
    }
    Actor_PushController(o->actor, 0x14, frame + 0x14, o);
    o->isBusy = 1;
    ControllerParams_Dtor(frame + 0x14);
    return 0;
}
