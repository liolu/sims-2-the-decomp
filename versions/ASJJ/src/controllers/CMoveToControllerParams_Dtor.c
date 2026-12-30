/* compiler: 1.2/sp2p3 */
/* func_02038c34 from projets/madagascar/src/auto/func_02038c34.c (same code in another game of this workspace), reused by
 * tools/donor_match.py */
typedef long s32;
typedef s32 M2C_UNK;
extern M2C_UNK ControllerParams_Dtor();

/* Destructor of the CMoveToController parameters: only calls the base destructor and returns the received address. */
s32 CMoveToControllerParams_Dtor(s32 arg0) {
    ControllerParams_Dtor();
    return arg0;
}
