#include <Utilities/Memory.h>

namespace hsl {

MemoryFunctions Memory::Functions = {malloc, calloc, realloc, free};

// This needs to be called before anything is allocated
void Memory::SetFunctions(MemoryFunctions functions) {
	Memory::Functions = functions;
}

}
