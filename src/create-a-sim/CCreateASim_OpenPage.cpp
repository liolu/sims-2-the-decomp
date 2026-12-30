/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"
struct VA {
    virtual void f0();
    virtual void f1();
};

extern "C" void **Mem_New(s32, s32, s32);
extern "C" void **CCreateASim_Confirm_Ctor(void **, void *);
extern "C" void **CCreateASim_Face_Ctor(void **, void *);
extern "C" void **CCreateASim_Hair_Ctor(void **, void *);
extern "C" void **CCreateASim_Name_Ctor(void **, void *);
extern "C" void **CCreateASim_Tan_Ctor(void **, void *);
extern "C" void **CCreateASim_Threads_Ctor(void **, void *);

/* Replaces page +0x58 according to +0x74: 0 name, 1 and 6 hair, 2 face, 3 and 7 clothes, 4 confirmation, 5 tan.
 * Also prepares the zoom. */
extern "C" void CCreateASim_OpenPage(void *self) {
    void **oldPage;
    void **newPage;
    u16 temp_r0_2;
    u16 temp_r0_3;
    u16 temp_r1;

    oldPage = (void **) ((CCreateASim *) self)->activePage;
    if (oldPage != NULL) {
        if (oldPage != NULL) {
            ((VA *) oldPage)->f1();
        }
        ((CCreateASim *) self)->activePage = (void **) 0;
    }
    temp_r0_2 = ((CCreateASim *) self)->page;
    switch (temp_r0_2) {
        default:
            break;
        case 0:
            newPage = Mem_New(0xDC, 3, 4);
            if (newPage != NULL) {
                newPage = CCreateASim_Name_Ctor(newPage, self);
            }
            ((CCreateASim *) self)->activePage = newPage;
            break;
        case 1:
        case 6:
            newPage = Mem_New(0x4C, 3, 4);
            if (newPage != NULL) {
                newPage = CCreateASim_Hair_Ctor(newPage, self);
            }
            ((CCreateASim *) self)->activePage = newPage;
            break;
        case 2:
            newPage = Mem_New(0x14, 3, 4);
            if (newPage != NULL) {
                newPage = CCreateASim_Face_Ctor(newPage, self);
            }
            ((CCreateASim *) self)->activePage = newPage;
            break;
        case 3:
        case 7:
            newPage = Mem_New(0x24, 3, 4);
            if (newPage != NULL) {
                newPage = CCreateASim_Threads_Ctor(newPage, self);
            }
            ((CCreateASim *) self)->activePage = newPage;
            break;
        case 4:
            newPage = Mem_New(0x18, 3, 4);
            if (newPage != NULL) {
                newPage = CCreateASim_Confirm_Ctor(newPage, self);
            }
            ((CCreateASim *) self)->activePage = newPage;
            break;
        case 5:
            newPage = Mem_New(0x18, 3, 4);
            if (newPage != NULL) {
                newPage = CCreateASim_Tan_Ctor(newPage, self);
            }
            ((CCreateASim *) self)->activePage = newPage;
            break;
    }
    if ((((CCreateASim *) self)->zoomedIn != 0) &&
        ((temp_r1 = ((CCreateASim *) self)->page, (temp_r1 == 0)) || ((u32) (u16) (temp_r1 + 0xFFFD) <= 1U))) {
        ((CCreateASim *) self)->zoomRequest = 2;
    }
    if ((((CCreateASim *) self)->zoomedIn == 0) &&
        ((temp_r0_3 = ((CCreateASim *) self)->page, (temp_r0_3 == 1)) || (temp_r0_3 == 2) || (temp_r0_3 == 6))) {
        ((CCreateASim *) self)->zoomRequest = 1;
    }
    ((CCreateASim *) self)->pageChanged = 0;
}
