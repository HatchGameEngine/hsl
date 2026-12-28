#ifndef HSL_TYPEIMPL_TYPEIMPL_H
#define HSL_TYPEIMPL_TYPEIMPL_H

#include <HSL/Types.h>
#include <Includes/Types.h>

namespace hsl {

#define TYPEIMPL_DEF_NATIVE(methodName) Manager->DefineNative(Class, #methodName, VM##_##methodName)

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
