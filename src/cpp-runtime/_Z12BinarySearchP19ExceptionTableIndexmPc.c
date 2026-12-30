/* compiler: 1.2/sp2p3 -O4,p -lang c99 -inline on,noauto */
/* Hotel_WriteSave from https://github.com/tangosdev/sm64ds-decomp src/unnamed/arm9/0207/Hotel_WriteSave.c (license: MIT),
 * reused by tools/donor_match.py */
struct E {
    unsigned int f0;
    unsigned int f4;
    int f8;
};

/* MSL C++ exception runtime: binary search of the exception table index for a code address. */
struct E *_Z12BinarySearchP19ExceptionTableIndexmPc(struct E *base, int count, unsigned int key) {
    int lo = 0, hi = count - 1;
    while (lo <= hi) {
        int mid        = (lo + hi) >> 1;
        struct E *e    = &base[mid];
        unsigned int v = e->f0;
        if (key < v) {
            hi = mid - 1;
        } else if (key > v + (e->f4 & ~1u)) {
            lo = mid + 1;
        } else {
            return e;
        }
    }
    return 0;
}
