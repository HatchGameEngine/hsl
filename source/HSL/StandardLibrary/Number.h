#ifndef HSL_STANDARDLIBRARY_NUMBER_H
#define HSL_STANDARDLIBRARY_NUMBER_H

#if defined(HSL_VM) && defined(HSL_STDLIB_NUMBER)
#include <HSL/Types.h>
#include <HSL/VMThread.h>

namespace hsl {

namespace stdlib {
VMValue Number_ToString(int argCount, VMValue* args, VMThread* thread);
VMValue Number_AsInteger(int argCount, VMValue* args, VMThread* thread);
VMValue Number_AsDecimal(int argCount, VMValue* args, VMThread* thread);
};

}
#endif

#endif /* HSL_STANDARDLIBRARY_NUMBER_H */
