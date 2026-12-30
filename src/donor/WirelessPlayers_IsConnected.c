/* compiler: 1.2/sp2p3 -O4,p -lang c99 -inline on,noauto */
/* func_020bec40 from https://github.com/banatic/acww-decomp src/main/func_020bec40.c (license: CC0-1.0), reused by
 * tools/donor_match.py */
struct UnkStruct_020bec40 {
    unsigned short pad_00[4];
    unsigned short unk_08;
};

/* Returns 1 if player number playerIndex is present in the connection mask at +8. */
int WirelessPlayers_IsConnected(struct UnkStruct_020bec40 *players, int playerIndex) {
    return (players->unk_08 & (1 << playerIndex)) ? 1 : 0;
}
