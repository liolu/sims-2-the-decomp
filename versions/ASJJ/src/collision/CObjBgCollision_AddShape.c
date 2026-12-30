/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

extern u8 CShape_vtable;
extern u8 CShapeSphere_vtable;
extern u8 CShapeCube_vtable;
extern u8 CShapeCylinder_vtable;
extern u32 gFxZero;

u8 *Mem_New(s32 a, s32 b, s32 c);
u8 *CShapeCubeRot_Ctor(u8 *o);

/* Creates a shape (shapeType: 0 sphere, 3 cylinder, 4 rotated cube, 5 cube) and stores it at index slotIndex; -1
 * replaces the main shape. */
u8 *CObjBgCollision_AddShape(CObjBgCollision *self, s32 shapeType, s32 slotIndex) {
    CShape *shape;

    switch (shapeType) {
        case 0:
            ((u8 *) shape) = Mem_New(0x1c, 3, 4);
            if (shape == 0) {
                break;
            }
            *(u32 *) (((u8 *) shape) + 0x0) = (u32) &CShape_vtable;
            shape->posX                     = 0;
            shape->posY                     = 0;
            shape->posZ                     = 0;
            shape->id                       = -1;
            shape->solid                    = 1;
            shape->type                     = -1;
            shape->kind                     = 0;
            shape->sound                    = 0;
            shape->unk_16                   = 0;
            *(u32 *) (((u8 *) shape) + 0x0) = (u32) &CShapeSphere_vtable;
            shape->unk_18                   = gFxZero;
            shape->type                     = 0;
            break;
        case 4:
            ((u8 *) shape) = Mem_New(0x30, 3, 4);
            if (shape == 0) {
                break;
            }
            ((u8 *) shape) = CShapeCubeRot_Ctor(((u8 *) shape));
            break;
        case 5:
            ((u8 *) shape) = Mem_New(0x24, 3, 4);
            if (shape == 0) {
                break;
            }
            *(u32 *) (((u8 *) shape) + 0x0) = (u32) &CShape_vtable;
            shape->posX                     = 0;
            shape->posY                     = 0;
            shape->posZ                     = 0;
            shape->id                       = -1;
            shape->solid                    = 1;
            shape->type                     = -1;
            shape->kind                     = 0;
            shape->sound                    = 0;
            shape->unk_16                   = 0;
            *(u32 *) (((u8 *) shape) + 0x0) = (u32) &CShapeCube_vtable;
            shape->unk_18                   = 0;
            shape->unk_1C                   = 0;
            shape->unk_20                   = 0;
            shape->type                     = 5;
            break;
        case 3:
            ((u8 *) shape) = Mem_New(0x20, 3, 4);
            if (shape == 0) {
                break;
            }
            *(u32 *) (((u8 *) shape) + 0x0) = (u32) &CShape_vtable;
            shape->posX                     = 0;
            shape->posY                     = 0;
            shape->posZ                     = 0;
            shape->id                       = -1;
            shape->solid                    = 1;
            shape->type                     = -1;
            shape->kind                     = 0;
            shape->sound                    = 0;
            shape->unk_16                   = 0;
            *(u32 *) (((u8 *) shape) + 0x0) = (u32) &CShapeCylinder_vtable;
            shape->type                     = 3;
            break;
        default:
            return 0;
    }
    if (slotIndex == -1) {
        *(u8 **) (((u8 *) self) + 0xc) = ((u8 *) shape);
        self->ownsMainShape            = 1;
    } else {
        *(u8 **) (*(u8 **) (((u8 *) self) + 8) + slotIndex * 4) = ((u8 *) shape);
        self->shapeCount += 1;
    }
    return ((u8 *) shape);
}
