/* compiler: 1.2/sp2p3  */
/* func_0200f390 from children-of-mana/src/auto/func_0200f390.c (same code in another game of this workspace), reused by
 * tools/donor_match.py */
typedef long s32;
typedef s32 M2C_UNK;
extern M2C_UNK ClassTypeInfo_BaseDtor();
extern M2C_UNK VmiClassTypeInfo_vtable;

/* Destructor of the multiple or virtual inheritance type description (VmiClassTypeInfo_vtable), without freeing
 * the memory. */
M2C_UNK **VmiClassTypeInfo_Dtor(M2C_UNK **self) {
    *self = &VmiClassTypeInfo_vtable;
    ClassTypeInfo_BaseDtor();
    return self;
}
