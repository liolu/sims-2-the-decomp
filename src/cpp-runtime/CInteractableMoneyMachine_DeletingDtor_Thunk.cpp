/* compiler: 1.2/sp2p3 */
/* thunkobj: CInteractableMoneyMachine_DeletingDtor_Thunk -> CInteractableMoneyMachine_DeletingDtor */
/* CInteractableMoneyMachine_DeletingDtor_Thunk: this-adjusting thunk (this -= 32) of the override
   CInteractableMoneyMachine_DeletingDtor in the vtable of the second base, emitted by mwcc with the vtable (TU of the key
   function). The override itself is matched in its own file: it stays external here. Build step: thunkgen.thunkobj (keep the
   thunk, rename it). */
extern "C" void CInteractableMoneyMachine_DeletingDtor(void);

struct ThunkB0_CInteractableMoneyMachine_DeletingDtor_Thunk {
    virtual void Base0Key();
    char pad[28];
};
struct ThunkB1_CInteractableMoneyMachine_DeletingDtor_Thunk {
    virtual void Target();
};
struct Thunk_CInteractableMoneyMachine_DeletingDtor_Thunk : ThunkB0_CInteractableMoneyMachine_DeletingDtor_Thunk,
                                                            ThunkB1_CInteractableMoneyMachine_DeletingDtor_Thunk {
    virtual void Key();
    void Target();
};

void Thunk_CInteractableMoneyMachine_DeletingDtor_Thunk::Key() {}
