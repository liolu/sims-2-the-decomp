/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* Factory: allocates the object for a type id and returns its interface pointer. */

typedef struct List {
    void *vtbl;
    s32 unk_04;
    s32 count;
    s32 pos;
    u8 buf[4];
    s32 unk_14;
    s32 unk_18;
    u8 unk_1C;
} List;

typedef struct Item {
    void *vtbl;
    s32 id;
    s32 unk_08;
    u8 unk_0C;
    u8 unk_0D;
    u8 unk_0E;
} Item;

typedef struct Combo {
    List list;
    Item item;
    s32 unk_30;
} Combo;

void *Mem_New(s32 size, s32 heap, s32 align);
s16 *ObjectDef_GetObject(s32 id);
void *CInteractableDecorative_Ctor(void *obj, s32 owner, s32 id, s32 flag);
void *CInteractableSarco_Ctor(void *obj, s32 owner, s32 id);
void *CInteractableFridge_Ctor(void *obj, s32 owner, s32 id);
void *CInteractableBed_Ctor(void *obj, s32 owner, s32 id);
void *CInteractableCouch_Ctor(void *obj, s32 owner, s32 id);
void *CInteractableDanishDresser_Ctor(void *obj, s32 owner, s32 id);
void *CInteractableBubbler_Ctor(void *obj, s32 owner, s32 id);
void *CInteractableBunyip_Ctor(void *obj, s32 owner, s32 id);
void *CInteractableXamStereo_Ctor(void *obj, s32 owner, s32 id);
void *CInteractableDanceMachine_Ctor(void *obj, s32 owner, s32 id);
void *CInteractableModBed_Ctor(void *obj, s32 owner, s32 id);
void *CInteractableMoneyMachine_Ctor(void *obj, s32 owner, s32 id);
void *CInteractableSkyDive_Ctor(void *obj, s32 owner);
void *CInteractableTreadmill_Ctor(void *obj, s32 owner, s32 id);
void *CInteractableArcade_Ctor(void *obj, s32 owner, s32 id);
void *CInteractableSlotMachine_Ctor(void *obj, s32 owner, s32 id);
void *CInteractableShower_Ctor(void *obj, s32 owner, s32 id);
void *CInteractableToilet_Ctor(void *obj, s32 owner, s32 id);
void *CInteractableSink_Ctor(void *obj, s32 owner, s32 id);
void *CInteractableCellphone_Ctor(void *obj, s32 owner, s32 id);
void *CInteractableTrash_Ctor(void *obj, s32 owner, s32 id);
void *CPocketableGrowthPotion_Ctor(void *obj);
extern u8 CInteractableTestPickup_vtable[];
extern u8 data_0212fd8c[];
extern u8 CInteractableTakeable_vtable[];
extern u8 IInteractable_vtable[];
extern u8 IPocketable_vtable[];
extern u8 CPocketableWrigglingChest_vtable[];
extern u8 CPocketableLipstick_vtable[];
extern u8 CPocketableDoNothing_vtable[];
extern u8 CInteractableChair_vtable[];
extern u8 data_021336f8[];
extern u8 CPocketableFood_vtable[];

/* Builds the pocket part of an object from its id objectId (owner actor or 0): food 0x132-0x148, furniture
 * 0x53-0xF4, phone 0xFD... Returns the IPocketable base, at +0x20 or +0x4C in the object. */
void *Interactable_Create(u32 objectId, s32 actor) {
    void *created;
    u8 *listBytes;
    u8 *slot;
    s32 index;
    s32 actionId;

    created = NULL;
    switch (objectId) {
        case 0x3:
            created = Mem_New(0x30, 0, 4);
            if (created != NULL) {
                ((List *) created)->vtbl   = IInteractable_vtable;
                ((List *) created)->unk_04 = actor;
                ((List *) created)->count  = 0;
                ((List *) created)->pos    = 0;
                ((List *) created)->unk_14 = 0;
                ((List *) created)->unk_1C = 1;
                ((List *) created)->vtbl   = CInteractableTakeable_vtable;
                listBytes                  = created;
                index                      = ((List *) created)->count;
                if (index > ((List *) created)->pos) {
                    do {
                        slot     = listBytes + (index - 1);
                        actionId = slot[0x10];
                        slot     = listBytes + index;
                        index -= 1;
                        slot[0x10] = actionId;
                    } while (index > ((List *) created)->pos);
                }
                slot                             = listBytes + ((List *) listBytes)->pos;
                slot[0x10]                       = 1;
                ((List *) created)->pos          = ((List *) created)->pos + 1;
                ((List *) created)->count        = ((List *) created)->count + 1;
                ((Combo *) created)->item.vtbl   = IPocketable_vtable;
                ((Combo *) created)->item.id     = 3;
                ((Combo *) created)->item.unk_08 = ObjectDef_GetObject(3)[7];
                ((Combo *) created)->item.unk_0C = 1;
                ((Combo *) created)->item.unk_0D = 0;
                ((Combo *) created)->list.vtbl   = CInteractableTestPickup_vtable;
                ((Combo *) created)->item.vtbl   = data_0212fd8c;
            }
            if (created != NULL) {
                created = (u8 *) created + 0x20;
            }
            break;
        case 0x16:
            created = Mem_New(0x5C, 0, 4);
            if (created != NULL) {
                created = CInteractableDecorative_Ctor(created, actor, objectId, 1);
            }
            if (created != NULL) {
                created = (u8 *) created + 0x4C;
            }
            break;
        case 0x22:
            created = Mem_New(0x10, 0, 4);
            if (created != NULL) {
                ((Item *) created)->vtbl   = IPocketable_vtable;
                ((Item *) created)->id     = 0x22;
                ((Item *) created)->unk_08 = ObjectDef_GetObject(0x22)[7];
                ((Item *) created)->unk_0C = 0;
                ((Item *) created)->unk_0D = 0;
                ((Item *) created)->vtbl   = CPocketableWrigglingChest_vtable;
            }
            break;
        case 0x52:
            created = Mem_New(0x10, 0, 4);
            if (created != NULL) {
                ((Item *) created)->vtbl   = IPocketable_vtable;
                ((Item *) created)->id     = 0x52;
                ((Item *) created)->unk_08 = ObjectDef_GetObject(0x52)[7];
                ((Item *) created)->unk_0C = 0;
                ((Item *) created)->unk_0D = 0;
                ((Item *) created)->vtbl   = CPocketableLipstick_vtable;
            }
            break;
        case 0x132:
        case 0x133:
        case 0x135:
        case 0x136:
        case 0x137:
        case 0x138:
        case 0x139:
        case 0x13A:
        case 0x13B:
        case 0x13D:
        case 0x13E:
            created = Mem_New(0x14, 0, 4);
            if (created != NULL) {
                ((Item *) created)->vtbl   = IPocketable_vtable;
                ((Item *) created)->id     = objectId;
                ((Item *) created)->unk_08 = ObjectDef_GetObject(objectId)[7];
                ((Item *) created)->unk_0C = 1;
                ((Item *) created)->unk_0D = 0;
                ((Item *) created)->vtbl   = CPocketableFood_vtable;
                ((Item *) created)->unk_0E = 1;
            }
            break;
        case 0x134:
        case 0x13C:
        case 0x13F:
        case 0x140:
        case 0x141:
        case 0x142:
        case 0x143:
        case 0x144:
        case 0x145:
        case 0x146:
        case 0x147:
        case 0x148:
            created = Mem_New(0x14, 0, 4);
            if (created != NULL) {
                ((Item *) created)->vtbl   = IPocketable_vtable;
                ((Item *) created)->id     = objectId;
                ((Item *) created)->unk_08 = ObjectDef_GetObject(objectId)[7];
                ((Item *) created)->unk_0C = 1;
                ((Item *) created)->unk_0D = 0;
                ((Item *) created)->vtbl   = CPocketableFood_vtable;
                ((Item *) created)->unk_0E = 0;
            }
            break;
        case 0x12C:
        case 0x12D:
        case 0x12E:
        case 0x12F:
        case 0x130:
        case 0x131:
            created = Mem_New(0x10, 0, 4);
            if (created != NULL) {
                ((Item *) created)->vtbl   = IPocketable_vtable;
                ((Item *) created)->id     = objectId;
                ((Item *) created)->unk_08 = ObjectDef_GetObject(objectId)[7];
                ((Item *) created)->unk_0C = 0;
                ((Item *) created)->unk_0D = 0;
                ((Item *) created)->vtbl   = CPocketableDoNothing_vtable;
            }
            break;
        case 0x26:
        case 0x27:
        case 0x4C:
        case 0x4D:
        case 0x4E:
        case 0x4F:
        case 0x50:
            created = Mem_New(0x10, 0, 4);
            if (created != NULL) {
                ((Item *) created)->vtbl   = IPocketable_vtable;
                ((Item *) created)->id     = objectId;
                ((Item *) created)->unk_08 = ObjectDef_GetObject(objectId)[7];
                ((Item *) created)->unk_0C = 0;
                ((Item *) created)->unk_0D = 0;
                ((Item *) created)->vtbl   = CPocketableDoNothing_vtable;
            }
            break;
        case 0x24:
            created = Mem_New(0x5C, 0, 4);
            if (created != NULL) {
                created = CInteractableSarco_Ctor(created, actor, objectId);
            }
            if (created != NULL) {
                created = (u8 *) created + 0x4C;
            }
            break;
        case 0x51:
            created = Mem_New(0x10, 0, 4);
            if (created != NULL) {
                created = CPocketableGrowthPotion_Ctor(created);
            }
            break;
        case 0x53:
        case 0x54:
        case 0x55:
        case 0x56:
        case 0x57:
        case 0x58:
        case 0x59:
        case 0x5A:
        case 0x5B:
            created = Mem_New(0x5C, 0, 4);
            if (created != NULL) {
                created = CInteractableFridge_Ctor(created, actor, objectId);
            }
            if (created != NULL) {
                created = (u8 *) created + 0x4C;
            }
            break;
        case 0x6A:
        case 0x6B:
        case 0x6C:
        case 0x6D:
        case 0x6E:
        case 0x6F:
        case 0x70:
        case 0x71:
        case 0x72:
        case 0x73:
        case 0x74:
        case 0x75:
        case 0x76:
        case 0x77:
        case 0x78:
        case 0x79:
        case 0x7A:
        case 0x7B:
        case 0x7C:
        case 0x7D:
        case 0x7E:
        case 0x7F:
            created = Mem_New(0x64, 0, 4);
            if (created != NULL) {
                created = CInteractableBed_Ctor(created, actor, objectId);
            }
            if (created != NULL) {
                created = (u8 *) created + 0x4C;
            }
            break;
        case 0x80:
        case 0x81:
        case 0x82:
        case 0x83:
        case 0x84:
        case 0x85:
        case 0x86:
        case 0x87:
        case 0x88:
        case 0x89:
        case 0x8A:
        case 0x8B:
        case 0x8C:
        case 0x8D:
        case 0x8E:
        case 0x8F:
            created = Mem_New(0x5C, 0, 4);
            if (created != NULL) {
                created = CInteractableCouch_Ctor(created, actor, objectId);
            }
            if (created != NULL) {
                created = (u8 *) created + 0x4C;
            }
            break;
        case 0x96:
        case 0x97:
        case 0x98:
        case 0x99:
        case 0x9A:
        case 0x9B:
        case 0x9C:
        case 0x9D:
        case 0x9E:
        case 0x9F:
            created = Mem_New(0x5C, 0, 4);
            if (created != NULL) {
                created = CInteractableDanishDresser_Ctor(created, actor, objectId);
            }
            if (created != NULL) {
                created = (u8 *) created + 0x4C;
            }
            break;
        case 0x5C:
        case 0x5F:
        case 0x60:
        case 0x61:
        case 0x62:
        case 0x63:
        case 0x64:
        case 0x65:
        case 0x66:
        case 0x67:
        case 0x68:
            created = Mem_New(0x5C, 0, 4);
            if (created != NULL) {
                created = CInteractableDecorative_Ctor(created, actor, objectId, 0);
            }
            if (created != NULL) {
                created = (u8 *) created + 0x4C;
            }
            break;
        case 0xB1:
            created = Mem_New(0x5C, 0, 4);
            if (created != NULL) {
                created = CInteractableBubbler_Ctor(created, actor, objectId);
            }
            if (created != NULL) {
                created = (u8 *) created + 0x4C;
            }
            break;
        case 0x5D:
            created = Mem_New(0x5C, 0, 4);
            if (created != NULL) {
                created = CInteractableBunyip_Ctor(created, actor, objectId);
            }
            if (created != NULL) {
                created = (u8 *) created + 0x4C;
            }
            break;
        case 0x5E:
        case 0xA0:
        case 0xA2:
        case 0xA3:
            created = Mem_New(0x5C, 0, 4);
            if (created != NULL) {
                created = CInteractableDecorative_Ctor(created, actor, objectId, 1);
            }
            if (created != NULL) {
                created = (u8 *) created + 0x4C;
            }
            break;
        case 0x69:
            created = Mem_New(0x5C, 0, 4);
            if (created != NULL) {
                created = CInteractableXamStereo_Ctor(created, actor, objectId);
            }
            if (created != NULL) {
                created = (u8 *) created + 0x4C;
            }
            break;
        case 0xB2:
            created = Mem_New(0x5C, 0, 4);
            if (created != NULL) {
                created = CInteractableDanceMachine_Ctor(created, actor, objectId);
            }
            if (created != NULL) {
                created = (u8 *) created + 0x4C;
            }
            break;
        case 0xB3:
        case 0xB6:
            created = Mem_New(0x5C, 0, 4);
            if (created != NULL) {
                created = CInteractableModBed_Ctor(created, actor, objectId);
            }
            if (created != NULL) {
                created = (u8 *) created + 0x4C;
            }
            break;
        case 0xA1:
            created = Mem_New(0x30, 0, 4);
            if (created != NULL) {
                created = CInteractableMoneyMachine_Ctor(created, actor, objectId);
            }
            if (created != NULL) {
                created = (u8 *) created + 0x20;
            }
            break;
        case 0xB4:
            created = Mem_New(0x5C, 0, 4);
            if (created != NULL) {
                created = CInteractableSkyDive_Ctor(created, actor);
            }
            if (created != NULL) {
                created = (u8 *) created + 0x4C;
            }
            break;
        case 0xB7:
            created = Mem_New(0x5C, 0, 4);
            if (created != NULL) {
                created = CInteractableTreadmill_Ctor(created, actor, objectId);
            }
            if (created != NULL) {
                created = (u8 *) created + 0x4C;
            }
            break;
        case 0xA4:
        case 0xA5:
        case 0xA6:
        case 0xA7:
        case 0xA8:
        case 0xA9:
        case 0xAA:
        case 0xAB:
        case 0xAC:
        case 0xAD:
            created = Mem_New(0x5C, 0, 4);
            if (created != NULL) {
                created = CInteractableArcade_Ctor(created, actor, objectId);
            }
            if (created != NULL) {
                created = (u8 *) created + 0x4C;
            }
            break;
        case 0xB5:
            created = Mem_New(0x5C, 0, 4);
            if (created != NULL) {
                created = CInteractableSlotMachine_Ctor(created, actor, objectId);
            }
            if (created != NULL) {
                created = (u8 *) created + 0x4C;
            }
            break;
        case 0xB9:
        case 0xBA:
        case 0xBB:
        case 0xBC:
        case 0xBD:
        case 0xBE:
        case 0xBF:
        case 0xC0:
        case 0xC1:
        case 0xC2:
        case 0xC3:
        case 0xC4:
        case 0xC5:
        case 0xC6:
        case 0xC7:
        case 0xC8:
        case 0xC9:
        case 0xCA:
        case 0xCB:
        case 0xCC:
        case 0xCD:
        case 0xCE:
        case 0xCF:
        case 0xD0:
            created = Mem_New(0x5C, 0, 4);
            if (created != NULL) {
                created = CInteractableShower_Ctor(created, actor, objectId);
            }
            if (created != NULL) {
                created = (u8 *) created + 0x4C;
            }
            break;
        case 0xD1:
        case 0xD2:
        case 0xD3:
        case 0xD4:
        case 0xD5:
        case 0xD6:
        case 0xD7:
        case 0xD8:
        case 0xD9:
        case 0xDA:
        case 0xDB:
        case 0xDC:
        case 0xDD:
        case 0xDE:
        case 0xDF:
        case 0xE0:
        case 0xE1:
        case 0xE2:
        case 0xE3:
        case 0xE4:
        case 0xE5:
        case 0xE6:
        case 0xE7:
        case 0xE8:
            created = Mem_New(0x5C, 0, 4);
            if (created != NULL) {
                created = CInteractableToilet_Ctor(created, actor, objectId);
            }
            if (created != NULL) {
                created = (u8 *) created + 0x4C;
            }
            break;
        case 0xE9:
        case 0xEA:
        case 0xEB:
        case 0xEC:
        case 0xED:
        case 0xEE:
        case 0xEF:
        case 0xF0:
        case 0xF1:
        case 0xF2:
        case 0xF3:
        case 0xF4:
            created = Mem_New(0x5C, 0, 4);
            if (created != NULL) {
                created = CInteractableSink_Ctor(created, actor, objectId);
            }
            if (created != NULL) {
                created = (u8 *) created + 0x4C;
            }
            break;
        case 0x90:
        case 0x91:
        case 0x92:
        case 0x93:
        case 0x94:
            created = Mem_New(0x34, 0, 4);
            if (created != NULL) {
                ((List *) created)->vtbl         = IInteractable_vtable;
                ((List *) created)->unk_04       = actor;
                ((List *) created)->count        = 0;
                ((List *) created)->pos          = 0;
                ((List *) created)->unk_14       = 0;
                ((List *) created)->unk_1C       = 1;
                ((Combo *) created)->item.vtbl   = IPocketable_vtable;
                ((Combo *) created)->item.id     = objectId;
                ((Combo *) created)->item.unk_08 = ObjectDef_GetObject(objectId)[7];
                ((Combo *) created)->item.unk_0C = 0;
                ((Combo *) created)->item.unk_0D = 1;
                ((Combo *) created)->list.vtbl   = CInteractableChair_vtable;
                ((Combo *) created)->item.vtbl   = data_021336f8;
                ((Combo *) created)->unk_30      = 0;
                listBytes                        = created;
                index                            = ((List *) created)->count;
                actionId                         = ((List *) created)->pos;
                if (index > actionId) {
                    do {
                        slot     = listBytes + (index - 1);
                        actionId = slot[0x10];
                        slot     = listBytes + index;
                        index -= 1;
                        slot[0x10] = actionId;
                        actionId   = ((List *) created)->pos;
                    } while (index > actionId);
                }
                slot                      = listBytes + actionId;
                slot[0x10]                = 9;
                ((List *) created)->pos   = ((List *) created)->pos + 1;
                ((List *) created)->count = ((List *) created)->count + 1;
            }
            if (created != NULL) {
                created = (u8 *) created + 0x20;
            }
            break;
        case 0xFD:
            created = Mem_New(0x30, 0, 4);
            if (created != NULL) {
                created = CInteractableCellphone_Ctor(created, actor, objectId);
            }
            if (created != NULL) {
                created = (u8 *) created + 0x20;
            }
            break;
        case 0x6:
        case 0x7:
        case 0x8:
        case 0x9:
        case 0xA:
        case 0xB:
            created = Mem_New(0x5C, 0, 4);
            if (created != NULL) {
                created = CInteractableTrash_Ctor(created, actor, objectId);
            }
            if (created != NULL) {
                created = (u8 *) created + 0x4C;
            }
            break;
        default:
            break;
    }
    ((Item *) created)->id = objectId;
    return created;
}
