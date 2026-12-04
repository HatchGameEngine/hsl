#ifndef IO_MEMORYSTREAM_H
#define IO_MEMORYSTREAM_H

#include <IO/Stream.h>
#include <Includes/Types.h>

namespace hsl {

class MemoryStream : public Stream {
public:
	Uint8* pointer = NULL;
	Uint8* pointer_start = NULL;
	size_t size = 0;
	bool owns_memory = false;

	static MemoryStream* New(size_t size);
	static MemoryStream* New(void* data, size_t size);
	void Close();
	void Seek(Sint64 offset);
	void SeekEnd(Sint64 offset);
	void Skip(Sint64 offset);
	size_t Position();
	size_t Length();
	size_t ReadBytes(void* data, size_t n);
	Uint32 ReadCompressed(void* out);
	Uint32 ReadCompressed(void* out, size_t outSz);
	size_t WriteBytes(void* data, size_t n);
};

}

#endif /* IO_MEMORYSTREAM_H */
