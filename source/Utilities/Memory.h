#ifndef UTILITIES_MEMORY_H
#define UTILITIES_MEMORY_H

#include <cstdlib>

namespace hsl {

struct MemoryFunctions {
	void* (*Malloc)(size_t size);
	void* (*Calloc)(size_t count, size_t size);
	void* (*Realloc)(void* pointer, size_t size);
	void (*Free)(void* pointer);
};

class Memory {
public:
	static MemoryFunctions Functions;

	static void SetFunctions(MemoryFunctions functions);
};

}

#define MEMORY_ALLOC(size) hsl::Memory::Functions.Malloc((size))
#define MEMORY_CALLOC(num, size) hsl::Memory::Functions.Calloc((num), (size))
#define MEMORY_REALLOC(pointer, size) hsl::Memory::Functions.Realloc((pointer), (size))
#define MEMORY_FREE(pointer) hsl::Memory::Functions.Free((pointer))

#endif /* UTILITIES_MEMORY_H */
