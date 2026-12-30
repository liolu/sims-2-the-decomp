/* compiler: 2.0/sp1p5  */
/* func_02097934 from battle-of-giants-dinosaurs/src/auto/func_02097934.c (same code in another game of this workspace), reused
 * by tools/donor_match.py */
typedef long s32;
typedef s32 M2C_UNK;
extern M2C_UNK StdTypeInfo_vtable;

/* Complete destructor of std::type_info: puts the StdTypeInfo_vtable virtual table back into self, without freeing
 * the memory. */
void StdTypeInfo_Dtor(M2C_UNK **self) {
    *self = &StdTypeInfo_vtable;
}
