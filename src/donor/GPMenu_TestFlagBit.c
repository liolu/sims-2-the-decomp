/* compiler: 1.2/sp2p3 -O4,p -lang c99 -inline on,noauto */
/* Returns 1 if bit number bit is set in the array of 32-bit words arr; used here for the State flags. */
int GPMenu_TestFlagBit(int *arr, int bit) {
    return (arr[bit >> 5] & (1 << (bit & 31))) ? 1 : 0;
}
