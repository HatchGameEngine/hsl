#include <HSL/ScriptManager.h>
#include <HSL/TypeImpl/TypeImpl.h>

namespace hsl {

void TypeImpl::RegisterClass(ObjClass* klass) {
#ifdef HSL_VM
	Manager->ImplClasses->Put(klass->Hash, klass);
#endif
}

void TypeImpl::RegisterClass() {
#ifdef HSL_VM
	Manager->ImplClasses->Put(Class->Hash, Class);
#endif
}

void TypeImpl::ExposeClass() {
#ifdef HSL_VM
	Manager->Globals->Put(Class->Name, OBJECT_VAL(Class));
#endif
}

}
