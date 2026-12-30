/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

extern void ControllerParams_CopyCtor(void *, void *);
extern void Vec3_CopyCtor(void *, void *);
extern void Fx_CopyCtor(void *, void *);
extern void Actor_PushController(void *, s32, void *, void *);
extern void ControllerParams_Dtor(void *);

typedef struct {
    u16 a, b;
} P2;

/* Message 0xD: copies the parameters useParams (0x58 bytes), puts the position of the nearby actor (+0x28) in them
 * and starts controller 20 CUseObjectController. */
s32 CBasePlayerController_StartUseObject(void *self, void *useParams) {
    u8 paramsBuffer[0x70];
    CBasePlayerController *thisBytes;
    u8 *srcBytes;
    u8 *params;
    u8 *nearbyPos;
    CActor *nearby;
    u16 h;
    u16 h2;
    s32 posX;
    s32 posY;
    s32 posZ;

    ((u8 *) thisBytes) = (u8 *) self;
    srcBytes           = (u8 *) useParams;
    params             = paramsBuffer + 0x14;
    ControllerParams_CopyCtor(params, srcBytes);
    Vec3_CopyCtor(paramsBuffer + 0x24, srcBytes + 0x10);
    Fx_CopyCtor(params + 0x1c, srcBytes + 0x1c);
    Fx_CopyCtor(params + 0x20, srcBytes + 0x20);
    *(u8 *) (params + 0x24)        = srcBytes[0x24];
    *(u8 *) (params + 0x25)        = srcBytes[0x25];
    *(u8 *) (params + 0x26)        = srcBytes[0x26];
    *(u8 *) (params + 0x27)        = srcBytes[0x27];
    *(u8 *) (params + 0x28)        = srcBytes[0x28];
    *(u8 *) (params + 0x29)        = srcBytes[0x29];
    *(u8 *) (params + 0x2a)        = *(s8 *) (srcBytes + 0x2a);
    *(s32 *) (params + 0x2c)       = *(s32 *) (srcBytes + 0x2c);
    *(s32 *) (params + 0x30)       = *(s32 *) (srcBytes + 0x30);
    *(u8 *) (params + 0x34)        = srcBytes[0x34];
    *(u8 *) (params + 0x35)        = *(s8 *) (srcBytes + 0x35);
    *(u16 *) (params + 0x36)       = *(u16 *) (srcBytes + 0x36);
    *(u16 *) (params + 0x38)       = *(u16 *) (srcBytes + 0x38);
    *(u16 *) (params + 0x3a)       = *(u16 *) (srcBytes + 0x3a);
    *(u16 *) (params + 0x3c)       = *(u16 *) (srcBytes + 0x3c);
    *(u16 *) (params + 0x3e)       = *(u16 *) (srcBytes + 0x3e);
    *(u16 *) (params + 0x40)       = *(u16 *) (srcBytes + 0x40);
    *(s32 *) (params + 0x44)       = *(s32 *) (srcBytes + 0x44);
    *(P2 *) (params + 0x48)        = *(P2 *) (srcBytes + 0x48);
    *(u16 *) (params + 0x4c)       = *(u16 *) (srcBytes + 0x4c);
    *(u16 *) (params + 0x4e)       = *(u16 *) (srcBytes + 0x4e);
    *(u16 *) (params + 0x50)       = *(u16 *) (srcBytes + 0x50);
    *(u16 *) (params + 0x52)       = *(u16 *) (srcBytes + 0x52);
    *(u16 *) (params + 0x54)       = *(u16 *) (srcBytes + 0x54);
    *(u8 *) (params + 0x56)        = srcBytes[0x56];
    *(u8 *) (params + 0x57)        = srcBytes[0x57];
    nearby                         = thisBytes->nearbyActor;
    nearbyPos                      = (u8 *) &nearby->pos.x;
    posX                           = nearby->pos.x;
    *(s32 *) (paramsBuffer + 0x8)  = posX;
    *(s32 *) (paramsBuffer + 0x24) = posX;
    posY                           = *(s32 *) (nearbyPos + 4);
    *(s32 *) (paramsBuffer + 0xc)  = posY;
    *(s32 *) (paramsBuffer + 0x28) = posY;
    posZ                           = *(s32 *) (nearbyPos + 8);
    *(s32 *) (paramsBuffer + 0x10) = posZ;
    *(s32 *) (paramsBuffer + 0x2c) = posZ;
    *(s32 *) (paramsBuffer + 0x0)  = 0;
    *(s32 *) (paramsBuffer + 0x4)  = 0;
    *(s32 *) (paramsBuffer + 0x30) = 0;
    Actor_PushController(thisBytes->actor, 0x14, paramsBuffer + 0x14, thisBytes);
    ControllerParams_Dtor(paramsBuffer + 0x14);
    return 2;
}
