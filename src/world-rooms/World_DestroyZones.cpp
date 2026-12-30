/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct VA {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
};

extern "C" void *CListManager_GetHead(void *arg0);
extern "C" void Zone_Dtor(void *arg0);
extern "C" void Mem_Delete(void *arg0);

/* Frees all the zones of the two World lists (+0 and +0x34) and clears flag +0x68; does nothing if it is already
 * zero. */
extern "C" void World_DestroyZones(VA *world) {
    u8 *p = (u8 *) world;
    void *trigZone;
    void **trigNode;
    void **node;
    void *zone;

    if (p[0x68] == 0) {
        return;
    }
    node = (void **) CListManager_GetHead(world);
    if (node != NULL) {
        do {
            zone = node[0];
            if (zone != NULL) {
                Zone_Dtor(zone);
                Mem_Delete(zone);
            }
            node = (void **) node[1];
        } while (node != NULL);
    }
    trigNode = (void **) CListManager_GetHead(p + 0x34);
    if (trigNode != NULL) {
        do {
            trigZone = trigNode[0];
            if (trigZone != NULL) {
                Zone_Dtor(trigZone);
                Mem_Delete(trigZone);
            }
            trigNode = (void **) trigNode[1];
        } while (trigNode != NULL);
    }
    world->f7();
    ((VA *) (p + 0x34))->f7();
    p[0x68] = 0;
}
