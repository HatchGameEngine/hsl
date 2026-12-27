#ifndef HSL_TYPEIMPL_NATIVEFUNCTIONIMPL_H
#define HSL_TYPEIMPL_NATIVEFUNCTIONIMPL_H

#include <HSL/Types.h>
#include <HSL/TypeImpl/TypeImpl.h>

namespace hsl {

class ScriptManager;

class NativeFunctionImpl : public TypeImpl {
public:
	NativeFunctionImpl(ScriptManager* manager);

	static Obj* Constructor(VMThread* thread);
	Obj* New(NativeFn function);

#ifdef HSL_VM
	static VMValue VM_Bind(int argCount, VMValue* args, VMThread* thread);
	static VMValue VM_BindArguments(int argCount, VMValue* args, VMThread* thread);
#endif
};

}

#endif /* HSL_TYPEIMPL_NATIVEFUNCTIONIMPL_H */
