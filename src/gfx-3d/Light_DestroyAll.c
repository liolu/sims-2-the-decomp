/* compiler: 1.2/sp2p3  */
#include "m2c.h"

void *CListManager_GetHead(M2C_UNK *);
M2C_UNK Mem_Delete(s32);
M2C_UNK Light_Dtor(s32);
extern M2C_UNK gRoomLights;

/* Destroys all the point lights of the room (list gRoomLights). */
void Light_DestroyAll(void) {
    s32 light;
    void *node;

    node = CListManager_GetHead(&gRoomLights);
    if (node == NULL) {
        return;
    }
    if (node == NULL) {
        return;
    }
    do {
        light = M2C_FIELD(node, volatile s32 *, 0);
        node  = M2C_FIELD(node, void **, 4);
        if (light != 0) {
            Light_Dtor(light);
            Mem_Delete(light);
        }
    } while (node != NULL);
}
