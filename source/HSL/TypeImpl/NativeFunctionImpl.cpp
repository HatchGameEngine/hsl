#include <HSL/ScriptManager.h>
#include <HSL/TypeImpl/NativeFunctionImpl.h>
#include <HSL/TypeImpl/TypeImpl.h>

namespace hsl {

/***
* \class NativeFunction
* \desc A function implemented natively, rather than in HSL.
*/
NativeFunctionImpl::NativeFunctionImpl(ScriptManager* manager) {
	Manager = manager;
	Class = nullptr;

	// Creating the class already needs this because classes have native methods
	Manager->ImplNativeFunction = this;

	Class = Manager->NewClass("NativeFunction");
	Class->NewFn = Constructor;

#ifdef HSL_VM
	Manager->DefineNative(Class, "Bind", VM_Bind);
	Manager->DefineNative(Class, "BindArguments", VM_BindArguments);
#endif

	TypeImpl::RegisterClass(manager, Class);

#ifdef HSL_STDLIB
	TypeImpl::ExposeClass(manager, Class);
#endif
}

Obj* NativeFunctionImpl::Constructor(VMThread* thread) {
	throw ScriptException("Cannot directly construct NativeFunction!");
	return nullptr;
}

Obj* NativeFunctionImpl::New(NativeFn function) {
	ObjNative* native = (ObjNative*)Manager->AllocateObject(sizeof(ObjNative), OBJ_NATIVE_FUNCTION);
	native->Object.Class = Class;
	native->Function = function;
	return (Obj*)native;
}

#ifdef HSL_VM
/***
 * \method Bind
 * \desc Binds a receiver, and optionally arguments, to the native function.
 * \param receiver (value): The receiver to bind.
 * \paramOpt ... (varargs): The arguments to bind.
 * \return <ref BoundMethod> Returns a bound method.
 * \ns NativeFunction
 */
VMValue NativeFunctionImpl::VM_Bind(int argCount, VMValue* args, VMThread* thread) {
	if (argCount < 1) {
		thread->CheckAtLeastArgCount(argCount, 1);
		return NULL_VAL;
	}
	else if (argCount > 255) {
		thread->ThrowRuntimeError("Cannot bind more than 255 arguments.");
		return NULL_VAL;
	}

	ObjNative* native = thread->GetNativeFunction(args, 0);
	ObjBoundMethod* bound = thread->Manager->NewBoundMethod((Obj*)native, args + 1, argCount - 1);
	bound->HasReceiver = true;
	return OBJECT_VAL(bound);
}

/***
 * \method BindArguments
 * \desc Binds arguments to the native function.
 * \param ... (varargs): The arguments to bind.
 * \return <ref BoundMethod> Returns a bound method.
 * \ns NativeFunction
 */
VMValue NativeFunctionImpl::VM_BindArguments(int argCount, VMValue* args, VMThread* thread) {
	if (argCount < 1) {
		thread->CheckAtLeastArgCount(argCount, 1);
		return NULL_VAL;
	}
	else if (argCount > 255) {
		thread->ThrowRuntimeError("Cannot bind more than 255 arguments.");
		return NULL_VAL;
	}

	ObjNative* native = thread->GetNativeFunction(args, 0);
	return OBJECT_VAL(thread->Manager->NewBoundMethod((Obj*)native, args + 1, argCount - 1));
}
#endif

}
