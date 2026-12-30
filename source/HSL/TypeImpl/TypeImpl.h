#ifndef HSL_TYPEIMPL_TYPEIMPL_H
#define HSL_TYPEIMPL_TYPEIMPL_H

#include <HSL/Types.h>
#include <Includes/Types.h>

namespace hsl {

#define TYPEIMPL_DEF_NATIVE(methodName) \
	Manager->DefineNative(Class, #methodName, VM##_##methodName)
#define TYPEIMPL_DEF_NATIVE_WITH_ALIAS(methodName, alias) \
	Manager->DefineNative(Class, #methodName, VM##_##methodName); \
	Manager->DefineNative(Class, #alias, VM##_##methodName)
#define TYPEIMPL_DEF_ITERATORS(methodName) \
	Manager->DefineNative(Class, "iterate", VM_Iterate); \
	Manager->DefineNative(Class, "iteratorValue", VM_IteratorValue)

class ScriptManager;

class TypeImpl {
protected:
	void RegisterClass();
	void RegisterClass(ObjClass* klass);
	void ExposeClass();

public:
	ScriptManager* Manager;
	ObjClass* Class;
};

}

#endif /* HSL_TYPEIMPL_TYPEIMPL_H */
