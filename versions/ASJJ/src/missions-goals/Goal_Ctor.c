#include "game.h"
#include "m2c.h"

/* Constructor of the mission state: mission 0, counter +0x23 zero and date of the last goal (+0x28) set to the
 * empty value 0x80000000. */
void Goal_Ctor(GoalData *goals) {
    goals->lastGoalTime = 0x80000000;
    goals->mission      = 0;
    goals->unk_23       = 0;
}
