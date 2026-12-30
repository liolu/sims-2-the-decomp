/* compiler: 1.2/sp2p3 */
#include "m2c.h"
struct VA {
    virtual void f0();
    virtual void f1();
};

extern "C" M2C_UNK Room_GetModelCount(void *);
extern "C" M2C_UNK CollisionFade_Dtor(void *);
extern "C" M2C_UNK Mem_Delete(void *);
extern "C" M2C_UNK Resource_ReleaseRef(void *);
extern "C" M2C_UNK RoomScripts_Dtor(void *);
extern "C" M2C_UNK Room_GetScriptFile(void *);
extern "C" M2C_UNK RomBin_Unload(void);
extern "C" u8 CScene_vtable[];

/* Deleting destructor of CScene: releases the models, wall groups, resource and scripts of the room, then the
 * memory. */
extern "C" void *CScene_DeletingDtor(void *self) {
    void **slots = (void **) self;
    void *resource;
    void *fade;
    u32 index;
    u32 modelCount;
    void *nullValue;

    *(void **) self = (void *) CScene_vtable;
    index           = 0;
    modelCount      = (u32) Room_GetModelCount(*(void **) ((u8 *) self + 4));
    nullValue       = (void *) index;
    if (modelCount > index) {
        do {
            if (slots[2 + index] != NULL) {
                if (slots[2 + index] != NULL) {
                    ((VA *) slots[2 + index])->f1();
                }
                slots[2 + index] = nullValue;
            }
            fade = slots[8 + index];
            if (fade != NULL) {
                if (fade != NULL) {
                    CollisionFade_Dtor(fade);
                    Mem_Delete(fade);
                }
                slots[8 + index] = nullValue;
            }
            index      = (u16) (index + 1);
            modelCount = (u32) Room_GetModelCount(*(void **) ((u8 *) self + 4));
        } while (index < modelCount);
    }
    resource = *(void **) ((u8 *) self + 0x38);
    if (resource != NULL) {
        if (resource != NULL) {
            Resource_ReleaseRef(resource);
            Mem_Delete(resource);
        }
        *(void **) ((u8 *) self + 0x38) = NULL;
    }
    resource = *(void **) ((u8 *) self + 0x3C);
    if (resource != NULL) {
        if (resource != NULL) {
            RoomScripts_Dtor(resource);
            Mem_Delete(resource);
        }
        *(void **) ((u8 *) self + 0x3C) = NULL;
    }
    Room_GetScriptFile(*(void **) ((u8 *) self + 4));
    RomBin_Unload();
    *(s32 *) ((u8 *) self + 4) = 0x21;
    Mem_Delete(self);
    return self;
}
