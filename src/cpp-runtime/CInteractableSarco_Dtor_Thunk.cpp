/* compiler: 1.2/sp2p3 */
/* thunkobj: CInteractableSarco_Dtor_Thunk -> CInteractableSarco_Dtor */
/* CInteractableSarco_Dtor_Thunk: this-adjusting thunk (this -= 76) of the override CInteractableSarco_Dtor in the vtable of
   the second base, emitted by mwcc with the vtable (TU of the key function). The override itself is matched in its own file:
   it stays external here. Build step: thunkgen.thunkobj (keep the thunk, rename it). */
extern "C" void CInteractableSarco_Dtor(void);

struct ThunkB0_CInteractableSarco_Dtor_Thunk {
    virtual void Base0Key();
    char pad[72];
};
struct ThunkB1_CInteractableSarco_Dtor_Thunk {
    virtual void Target();
};
struct Thunk_CInteractableSarco_Dtor_Thunk : ThunkB0_CInteractableSarco_Dtor_Thunk, ThunkB1_CInteractableSarco_Dtor_Thunk {
    virtual void Key();
    void Target();
};

void Thunk_CInteractableSarco_Dtor_Thunk::Key() {}
