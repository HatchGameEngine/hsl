#include <HSL/ScriptManager.h>
#include <HSL/TypeImpl/InstanceImpl.h>
#include <HSL/TypeImpl/TypeImpl.h>

namespace hsl {

InstanceImpl::InstanceImpl(ScriptManager* manager) {
	Manager = manager;
}

Obj* InstanceImpl::New(size_t size, ObjType type) {
	ObjInstance* instance = (ObjInstance*)Manager->AllocateObject(size, type);
	instance->Fields = new Table(ScriptHash::EncryptData, 16);
	instance->Destructor = Dispose;
	return (Obj*)instance;
}

void InstanceImpl::Dispose(Obj* object) {
	ObjInstance* instance = (ObjInstance*)object;

	// An instance does not own its values, so it's not allowed to free them.
	delete instance->Fields;
}

}
