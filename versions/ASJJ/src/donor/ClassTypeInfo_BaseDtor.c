/* compiler: 1.2/sp2p3  */
/* func_0200f390 from children-of-mana/src/auto/func_0200f390.c (same code in another game of this workspace), reused by
 * tools/donor_match.py */
typedef long s32;
typedef s32 M2C_UNK;
extern M2C_UNK StdTypeInfo_BaseDtor();
extern M2C_UNK ClassTypeInfo_vtable;

/* Base destructor of the class type description (ClassTypeInfo_vtable), called by the variants with inheritance. */
M2C_UNK **ClassTypeInfo_BaseDtor(M2C_UNK **self) {
    *self = &ClassTypeInfo_vtable;
    StdTypeInfo_BaseDtor();
    return self;
}
