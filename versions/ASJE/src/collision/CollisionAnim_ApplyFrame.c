/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Ent {
    u8 *data;
    u8 b4;
    u8 type;
    u8 b6;
    u8 b7;
} Ent;

typedef struct Obj {
    Ent *ents;
    u8 pad[6];
    u8 count;
} Obj;

typedef struct A {
    u8 pad[0x24];
    u8 sub[4];
} A;

void CObjBgCollision_UpdateShape(u8 *a, s32 i, u8 b6, s32 b5, u8 *p, s32 x);

/* Copies frame frame of the track into the collision shapes: stride 0x24 bytes for types 0, 3 and 5, 0x30 for the
 * rotated cube (4). */
void CollisionAnim_ApplyFrame(Obj *track, A *actor, s32 position, s32 frame) {
    s32 i;
    for (i = 0; i < track->count; i++) {
        u8 *p;
        s32 kind      = track->ents[i].b6;
        s32 shapeType = track->ents[i].type;
        Ent *e        = &track->ents[i];
        switch (e->type) {
            case 0:
                p = e->data + frame * 0x24;
                break;
            case 4:
                p = e->data + frame * 0x30;
                break;
            case 5:
                p = e->data + frame * 0x24;
                break;
            case 3:
                p = e->data + frame * 0x24;
                break;
            default:
                p = 0;
                break;
        }
        CObjBgCollision_UpdateShape(actor->sub, i, kind, shapeType, p, position);
    }
}
