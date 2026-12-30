/* compiler: 1.2/sp2p3 */
/* CHBlankHeatWave_UpdateTable from projets/club-house-games/src/auto/CHBlankHeatWave_UpdateTable.c (same code in another game
 * of this workspace), reused by tools/donor_match.py */
typedef signed char s8;
typedef long s32;

/* MSL library function: prepares the buffer of a stream. */
void __prep_buffer(void *file) {
    (*(s32 *) ((s8 *) (file) + (0x24))) = (s32) (*(s32 *) ((s8 *) (file) + (0x1C)));
    (*(s32 *) ((s8 *) (file) + (0x28))) = (s32) (*(s32 *) ((s8 *) (file) + (0x20)));
    (*(s32 *) ((s8 *) (file) + (0x28))) = (s32) ((*(s32 *) ((s8 *) (file) + (0x28))) -
                                                 ((*(s32 *) ((s8 *) (file) + (0x18))) & (*(s32 *) ((s8 *) (file) + (0x2C)))));
    (*(s32 *) ((s8 *) (file) + (0x34))) = (s32) (*(s32 *) ((s8 *) (file) + (0x18)));
}
