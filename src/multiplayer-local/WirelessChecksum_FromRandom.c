#include "m2c.h"

extern u8 gRandomLast;

/* Writes to checksum the low 16 bits of the last random number (gRandomLast), to check that the consoles stay in
 * sync. */
void WirelessChecksum_FromRandom(s16 *checksum) {
    *checksum = (s16) gRandomLast;
}
