/* compiler: 1.2/sp2p3 */
#include "m2c.h"
extern u32 data_0213d5b8;
extern u32 data_0213d5bc;
extern u32 *data_0213d5c8;

/* Registers emitter emitter in a free slot of the global emitter array. */
void Particle_RegisterEmitter(u32 emitter) {
    u32 i;
    u32 *emitters;
    u32 capacity;
    u32 count;
    capacity = data_0213d5b8;
    count    = data_0213d5bc;
    if (count == capacity) {
        return;
    }
    data_0213d5bc = count + 1;
    i             = 0;
    if (i >= capacity) {
        return;
    }
    emitters = data_0213d5c8;
    do {
        if (emitters[i] == 0) {
            emitters[i] = emitter;
            return;
        }
        i++;
    } while (i < capacity);
}
