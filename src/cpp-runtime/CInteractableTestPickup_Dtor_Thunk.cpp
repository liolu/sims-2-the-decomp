/* compiler: 1.2/sp2p3 */
/* thunkobj: CInteractableTestPickup_Dtor_Thunk -> CInteractableTestPickup_Dtor */
/* CInteractableTestPickup_Dtor_Thunk: this-adjusting thunk (this -= 32) of the override CInteractableTestPickup_Dtor in the
   vtable of the second base, emitted by mwcc with the vtable (TU of the key function). The override itself is matched in its
   own file: it stays external here. Build step: thunkgen.thunkobj (keep the thunk, rename it). */
extern "C" void CInteractableTestPickup_Dtor(void);

struct ThunkB0_CInteractableTestPickup_Dtor_Thunk {
    virtual void Base0Key();
    char pad[28];
};
struct ThunkB1_CInteractableTestPickup_Dtor_Thunk {
    virtual void Target();
};
struct Thunk_CInteractableTestPickup_Dtor_Thunk : ThunkB0_CInteractableTestPickup_Dtor_Thunk,
                                                  ThunkB1_CInteractableTestPickup_Dtor_Thunk {
    virtual void Key();
    void Target();
};

void Thunk_CInteractableTestPickup_Dtor_Thunk::Key() {}
