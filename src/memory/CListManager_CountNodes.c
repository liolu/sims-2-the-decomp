/* Reconstructed from USA ARM9 at 0x0205d6d0 (40 bytes).
 * Names and types are inferred from the binary.
 */
#include "classes.h"
#include "m2c.h"

/* Counts the elements by walking the list from the node node and returns their number. */
u16 CListManager_CountNodes(void *self, ListNode *node) {
    u16 count;

    count = 0;
    if (node == NULL) {
        return 0;
    }
    do {
        count += 1;
        node = node->next;
    } while (node != NULL);
    return count;
}
