#ifndef HSL_API_H
#define HSL_API_H

#include <HSL/API/libhsl.h>
#include <HSL/Types.h>

namespace hsl {
	class Compiler;
	class MemoryStream;
}

hsl_ValueType ValueTypeToAPIValueType(hsl::ValueType type);
hsl_ObjType ObjTypeToAPIObjType(hsl::ObjType type);

Uint32 hsl_get_hash_internal(const char* name);

#endif /* HSL_API_H */
