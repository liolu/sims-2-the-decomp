/* compiler: 1.2/sp2p3 */
#include "m2c.h"
struct VA {
    virtual void f0();
    virtual void f1();
};

struct E {
    u8 id;
    u8 unk_1;
    u8 unk_2;
    u8 unk_3;
};

struct Slot {
    E e[14];
    s32 n[7];
    s32 cnt;
};

struct Info {
    u8 unk_0[0x2c];
    s32 kind;
};

extern "C" {
extern u8 data_0212fde8[];
extern u8 data_021327ac[];
VA *Interactable_Create(s32, s32);
Info *__dynamic_cast(VA *, u8 *, u8 *, s32);

/* Restores the 6 guest rooms: removes the debris (objects 6 to 11) and replaces each dirty piece of furniture with
 * its clean version (id - 1); started by bit 0x100 of State. */
void Hotel_CleanAllRooms(Slot *hotel) {
    s32 i;
    s32 j;
    s32 objectId;
    s32 zero, zarg;

    VA *item;
    s32 category;
    s32 k2;
    E *base;
    E *src;
    Info *placeable;

    zero = 0;
    zarg = zero;
    for (i = zero; i < 6; i++) {
        j = zero;
        if (hotel->cnt > 0) {
            do {
                objectId = hotel->e[j].id;
                switch (objectId) {
                    case 0x6b:
                    case 0x6d:
                    case 0x6f:
                    case 0x71:
                    case 0x73:
                    case 0x75:
                    case 0x77:
                    case 0x79:
                    case 0x7b:
                    case 0x7d:
                    case 0x7f:
                    case 0xba:
                    case 0xbc:
                    case 0xbe:
                    case 0xc0:
                    case 0xc2:
                    case 0xc4:
                    case 0xc6:
                    case 0xc8:
                    case 0xca:
                    case 0xcc:
                    case 0xce:
                    case 0xd0:
                    case 0xd2:
                    case 0xd4:
                    case 0xd6:
                    case 0xd8:
                    case 0xda:
                    case 0xdc:
                    case 0xde:
                    case 0xe0:
                    case 0xe2:
                    case 0xe4:
                    case 0xe6:
                    case 0xe8:
                        hotel->e[j].id--;
                        break;
                    case 6:
                    case 7:
                    case 8:
                    case 9:
                    case 10:
                    case 11:
                        item      = Interactable_Create(objectId, zarg);
                        placeable = (Info *) item;
                        if (item != 0) {
                            placeable = __dynamic_cast(item, data_0212fde8, data_021327ac, -1);
                        }
                        category = placeable->kind;
                        if (item != 0) {
                            item->f1();
                        }
                        k2 = j;
                        if (j < hotel->cnt - 1) {
                            base = &hotel->e[j];
                            do {
                                k2++;
                                src   = &hotel->e[(u32) k2];
                                *base = *src;
                                base++;
                            } while (k2 < hotel->cnt - 1);
                        }
                        hotel->n[category]--;
                        j--;
                        hotel->cnt--;
                        break;
                    default:
                        break;
                }
                j++;
            } while (j < hotel->cnt);
        }
        hotel++;
    }
}
}
