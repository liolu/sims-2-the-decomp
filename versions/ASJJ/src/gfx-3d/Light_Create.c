/* compiler: 1.2/sp2p3 */
#include "m2c.h"
typedef struct {
    s32 v;
} W;
s32 Mem_New(s32, s32, s32);
s32 Light_Ctor(s32, s32, s32, W, s32);

/* Creates a room light: position a0, color color, outer radius outerRadius and inner radius innerRadius (26 at
 * most). */
s32 Light_Create(s32 a0, s32 color, s32 outerRadius, W innerRadius, s32 a4) {
    s32 light;
    light = Mem_New(0x28, 3, 4);
    if (light == 0) {
        return light;
    }
    return Light_Ctor(light, color, outerRadius, innerRadius, a4);
}
