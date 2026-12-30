/* compiler: 1.2/sp2p3  */
#include "m2c.h"

extern void *gRoomLights;
extern u8 data_0213d78c;

/* Destructor of a point light: removes it from the global list gRoomLights. */
s32 Light_Dtor(s32 light) {
    M2C_FIELD(gRoomLights, M2C_UNK(**)(void **, s32), 0xC)(&gRoomLights, light);
    data_0213d78c -= 1;
    return light;
}
