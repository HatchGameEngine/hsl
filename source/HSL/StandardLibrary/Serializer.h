#ifndef HSL_STANDARDLIBRARY_SERIALIZER_H
#define HSL_STANDARDLIBRARY_SERIALIZER_H

#if defined(HSL_VM) && defined(HSL_STDLIB_SERIALIZER)
#include <HSL/Types.h>
#include <HSL/VMThread.h>

namespace hsl {

namespace stdlib {
VMValue Serializer_WriteToStream(int argCount, VMValue* args, VMThread* thread);
VMValue Serializer_ReadFromStream(int argCount, VMValue* args, VMThread* thread);
};

}
#endif

#endif /* HSL_STANDARDLIBRARY_SERIALIZER_H */
