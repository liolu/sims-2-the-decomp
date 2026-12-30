/* compiler: 1.2/sp2p3 */
#include "m2c.h"
struct VC0 {
    virtual void f0();
    virtual void f1();
    virtual M2C_UNK f2();
};
struct VC1 {
    virtual void f0();
    virtual void f1();
    virtual M2C_UNK f2();
};

extern "C" void *CListManager_GetHead(...);

/* During VBlank, calls each registered process; those with a non-zero +4 wait until a frame is ready (+0x34). */
extern "C" void IVBlankProcess_RunAll(void *self) {
    void *process;
    void *node;

    node = CListManager_GetHead();
    if (node != NULL) {
        do {
            process = M2C_FIELD(node, void **, 0);
            if (M2C_FIELD(process, u8 *, 4) != 0) {
                if (M2C_FIELD(self, u8 *, 0x34) != 0) {
                    ((VC0 *) (process))->f2();
                }
            } else {
                ((VC1 *) (process))->f2();
            }
            node = M2C_FIELD(node, void **, 4);
        } while (node != NULL);
    }
    M2C_FIELD(self, u8 *, 0x34) = 0U;
}
