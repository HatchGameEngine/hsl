#include <HSL/ScriptManager.h>
#include <HSL/Serializer.h>
#include <HSL/StandardLibrary/Serializer.h>
#include <HSL/VMThread.h>
#include <Utilities/Memory.h>

#if defined(HSL_VM) && defined(HSL_STDLIB_SERIALIZER)
namespace hsl {
namespace stdlib {
/***
 * Serializer.WriteToStream
 * \desc Serializes a value into a stream.
 * \param stream (Stream): The stream.
 * \param value (value): The value to serialize.
 * \ns Serializer
 */
VMValue Serializer_WriteToStream(int argCount, VMValue* args, VMThread* thread) {
	VM_CHECK_ARGCOUNT(2);
	ObjStream* stream = VM_GET_ARG(0, GetStream);
	if (stream->Closed) {
		thread->ThrowRuntimeError("Cannot write to closed stream!");
		return NULL_VAL;
	}
	if (!stream->Writable) {
		thread->ThrowRuntimeError("Cannot write to read-only stream!");
		return NULL_VAL;
	}

	Serializer serializer(thread->Manager);

	size_t size = 0;
	Uint8* data = nullptr;

	try {
		data = serializer.Store(args[1], &size);
	} catch (std::runtime_error& err) {
		thread->ThrowRuntimeError("Could not serialize data: %s", err.what());
	}

	if (data) {
		stream->Interface.WriteBytes(stream->Data, data, size);

		MEMORY_FREE(data);
	}

	return NULL_VAL;
}
/***
 * Serializer.ReadFromStream
 * \desc Deserializes a value from a stream.
 * \param stream (Stream): The stream.
 * \return value The deserialized value.
 * \ns Serializer
 */
VMValue Serializer_ReadFromStream(int argCount, VMValue* args, VMThread* thread) {
	VM_CHECK_ARGCOUNT(1);
	ObjStream* stream = VM_GET_ARG(0, GetStream);
	if (stream->Closed) {
		thread->ThrowRuntimeError("Cannot read closed stream!");
		return NULL_VAL;
	}

	VMValue result = NULL_VAL;

	size_t length = stream->Interface.Length(stream->Data);
	size_t position = stream->Interface.Position(stream->Data);
	if (position >= length) {
		return NULL_VAL;
	}

	size_t size = length - position;
	Uint8* data = (Uint8*)MEMORY_ALLOC(size);
	if (data) {
		stream->Interface.ReadBytes(stream->Data, data, size);

		Serializer serializer(thread->Manager);

		try {
			result = serializer.Retrieve(data, size);
		} catch (std::runtime_error& err) {
			thread->ThrowRuntimeError("Could not deserialize data: %s", err.what());
		}

		MEMORY_FREE(data);
	}

	return result;
}
}
}
#endif
