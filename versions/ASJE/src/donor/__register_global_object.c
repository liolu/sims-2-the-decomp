/* compiler: 2.0/sp1p5  */
/* func_0203ba58 from battle-of-giants-dinosaurs/src/auto/func_0203ba58.c (same code in another game of this workspace), reused
 * by tools/donor_match.py */
typedef signed char s8;
typedef long s32;
extern void *data_021499e8;

/* MSL C++ runtime function: registers a global object so that its destructor runs at exit. */
void __register_global_object(s32 object, s32 destructor, void *chainNode) {
    (*(void **) ((s8 *) (chainNode) + (0))) = (void *) data_021499e8;
    (*(s32 *) ((s8 *) (chainNode) + (4)))   = destructor;
    (*(s32 *) ((s8 *) (chainNode) + (8)))   = object;
    data_021499e8                           = chainNode;
}
