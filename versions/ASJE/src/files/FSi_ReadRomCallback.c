/* compiler: 1.2/sp2p3 */
/* ArcadePool_Draw from projets/pokemon-dash/src/auto/ArcadePool_Draw.c (same code in another game of this workspace), reused
 * by tools/donor_match.py */
typedef long s32;
extern void CARDi_ReadRom(s32, s32, s32, s32, void *, s32, s32);
extern s32 data_02147e20;
extern void FSi_OnRomReadDone(void);

/* Library function (cartridge files): starts an asynchronous cartridge read. */
s32 FSi_ReadRomCallback(s32 archive, s32 dest, s32 source, s32 length) {
    CARDi_ReadRom(data_02147e20, source, dest, length, (void *) FSi_OnRomReadDone, archive, 1);
    return 6;
}
