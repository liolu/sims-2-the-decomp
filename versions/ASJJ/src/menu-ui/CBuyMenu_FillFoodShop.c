/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

typedef struct {
    s32 v;
} W;
typedef struct {
    s32 a;
    s32 b;
} V;

extern u8 data_ov002_0214bc08[];
extern u8 data_ov002_0214bc0a[];
extern u8 data_ov002_0214bc0c[];
extern u8 data_ov002_0214bc0e[];
extern u8 data_ov002_0214bc10[];
extern u8 data_ov002_0214bc12[];
extern u8 data_ov002_0214bc14[];
extern u8 data_ov002_0214bc16[];
extern u8 data_ov002_0214bc18[];
extern u8 data_ov002_0214bc1a[];
extern u8 data_ov002_0214bc1c[];

s32 ObjectDef_GetEntry(s32);
void CActorSprite_Create(u8 *, s32, s32, W, s32, s32);

/* Fills the 6 fixed dishes according to vendor +0x260: 0x30 Saloon Chick, 0x29 Safari Chick, 0x2F Futo Maki, 0x2E
 * Cannonball Coleman; items 0x16D to 0x17F. */
void CBuyMenu_FillFoodShop(CBuyMenu *self) {
    V pos1;
    V pos2;
    V pos3;
    V pos4;
    V pos5;
    V pos6;
    s32 tableOffset;

    self->shopKind = 1;
    switch (self->vendorId) {
        case 0x30:
            self->itemId0 = 0x16D;
            self->itemId1 = 0x16E;
            self->itemId2 = 0x16F;
            self->itemId3 = 0x170;
            self->itemId4 = 0x171;
            self->itemId5 = 0x172;
            break;
        case 0x29:
            self->itemId0 = 0x171;
            self->itemId1 = 0x172;
            self->itemId2 = 0x179;
            self->itemId3 = 0x17A;
            self->itemId4 = 0x17B;
            self->itemId5 = 0x17C;
            break;
        case 0x2F:
            self->itemId0 = 0x173;
            self->itemId1 = 0x174;
            self->itemId2 = 0x175;
            self->itemId3 = 0x177;
            self->itemId4 = 0x176;
            self->itemId5 = 0x178;
            break;
        case 0x2E:
            self->itemId0 = 0x171;
            self->itemId1 = 0x172;
            self->itemId2 = 0x179;
            self->itemId3 = 0x17D;
            self->itemId4 = 0x17E;
            self->itemId5 = 0x17F;
            break;
    }
    tableOffset = self->shopKind * 0x18;
    pos1.b      = *(s16 *) (data_ov002_0214bc0a + tableOffset) << 12;
    pos1.a      = *(s16 *) (data_ov002_0214bc08 + tableOffset) << 12;
    CActorSprite_Create((u8 *) self + 0x24, 1, ObjectDef_GetEntry(self->itemId0), *(W *) &pos1, pos1.b, 0);
    tableOffset = self->shopKind * 0x18;
    pos2.b      = *(s16 *) (data_ov002_0214bc0e + tableOffset) << 12;
    pos2.a      = *(s16 *) (data_ov002_0214bc0c + tableOffset) << 12;
    CActorSprite_Create((u8 *) self + 0x28, 2, ObjectDef_GetEntry(self->itemId1), *(W *) &pos2, pos2.b, 0);
    tableOffset = self->shopKind * 0x18;
    pos3.b      = *(s16 *) (data_ov002_0214bc12 + tableOffset) << 12;
    pos3.a      = *(s16 *) (data_ov002_0214bc10 + tableOffset) << 12;
    CActorSprite_Create((u8 *) self + 0x2C, 3, ObjectDef_GetEntry(self->itemId2), *(W *) &pos3, pos3.b, 0);
    tableOffset = self->shopKind * 0x18;
    pos4.b      = *(s16 *) (data_ov002_0214bc16 + tableOffset) << 12;
    pos4.a      = *(s16 *) (data_ov002_0214bc14 + tableOffset) << 12;
    CActorSprite_Create((u8 *) self + 0x30, 4, ObjectDef_GetEntry(self->itemId3), *(W *) &pos4, pos4.b, 0);
    tableOffset = self->shopKind * 0x18;
    pos5.b      = *(s16 *) (data_ov002_0214bc1a + tableOffset) << 12;
    pos5.a      = *(s16 *) (data_ov002_0214bc18 + tableOffset) << 12;
    CActorSprite_Create((u8 *) self + 0x34, 5, ObjectDef_GetEntry(self->itemId4), *(W *) &pos5, pos5.b, 0);
    tableOffset = self->shopKind * 0x18;
    pos6.b      = *(s16 *) (&data_ov002_0214bc1c[2] + tableOffset) << 12;
    pos6.a      = *(s16 *) (data_ov002_0214bc1c + tableOffset) << 12;
    CActorSprite_Create((u8 *) self + 0x38, 6, ObjectDef_GetEntry(self->itemId5), *(W *) &pos6, pos6.b, 0);
    self->itemCount = 6;
}
