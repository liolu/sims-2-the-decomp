#include "m2c.h"

M2C_UNK Collision_SweepBoxTree();

/* Entry point of the box sweep against a collision mesh; passes straight to Collision_SweepBoxTree. */
void Collision_SweepBox(void) {
    Collision_SweepBoxTree();
}
