#include <Includes/Endian.h>
#include <HSL/ScriptManager.h>
#include <HSL/TypeImpl/InstanceImpl.h>
#include <HSL/TypeImpl/StreamImpl.h>
#include <HSL/TypeImpl/TypeImpl.h>
#include <HSL/Types.h>
#include <IO/Stream.h>

namespace hsl {

/***
* \class Stream
* \desc An abstraction of a continuous sequence of data.
*/

#define DEF_NATIVE TYPEIMPL_DEF_NATIVE

StreamImpl::StreamImpl(ScriptManager* manager) {
	Manager = manager;
	Class = Manager->NewClass(CLASS_STREAM);
	Class->NewFn = Constructor;

#ifdef HSL_VM
	DEF_NATIVE(Close);
	DEF_NATIVE(Seek);
	DEF_NATIVE(SeekEnd);
	DEF_NATIVE(Skip);
	DEF_NATIVE(Position);
	DEF_NATIVE(Length);
	DEF_NATIVE(ReadByte);
	DEF_NATIVE(ReadUInt16);
	DEF_NATIVE(ReadUInt16BE);
	DEF_NATIVE(ReadUInt32);
	DEF_NATIVE(ReadUInt32BE);
	DEF_NATIVE(ReadUInt64);
	DEF_NATIVE(ReadInt16);
	DEF_NATIVE(ReadInt16BE);
	DEF_NATIVE(ReadInt32);
	DEF_NATIVE(ReadInt32BE);
	DEF_NATIVE(ReadInt64);
	DEF_NATIVE(ReadFloat);
	DEF_NATIVE(ReadString);
	DEF_NATIVE(ReadLine);
	DEF_NATIVE(WriteByte);
	DEF_NATIVE(WriteUInt16);
	DEF_NATIVE(WriteUInt16BE);
	DEF_NATIVE(WriteUInt32);
	DEF_NATIVE(WriteUInt32BE);
	DEF_NATIVE(WriteUInt64);
	DEF_NATIVE(WriteInt16);
	DEF_NATIVE(WriteInt16BE);
	DEF_NATIVE(WriteInt32);
	DEF_NATIVE(WriteInt32BE);
	DEF_NATIVE(WriteInt64);
	DEF_NATIVE(WriteFloat);
	DEF_NATIVE(WriteString);
#endif

	RegisterClass();

#ifdef HSL_STDLIB
	ExposeClass();
#endif
}

Obj* StreamImpl::Constructor(VMThread* thread) {
	throw ScriptException("Cannot directly construct Stream!");
}

ObjStream* StreamImpl::New(StreamInterface* interface, void* data, bool writable) {
	if (interface == nullptr || data == nullptr) {
		return nullptr;
	}

	ObjStream* stream = (ObjStream*)Manager->NewNativeInstance(sizeof(ObjStream));
	stream->Object.Class = Class;
	stream->InstanceObj.Destructor = Dispose;
	memcpy(&stream->Interface, interface, sizeof(StreamInterface));
	stream->Data = data;
	stream->Writable = writable;
	stream->Closed = false;
	return stream;
}

void StreamImpl::Dispose(Obj* object) {
	ObjStream* stream = (ObjStream*)object;

	if (!stream->Closed) {
		stream->Interface.Close(stream->Data);
	}

	InstanceImpl::Dispose(object);
}

#ifdef HSL_VM
#define CHECK_READ_STREAM() \
	if (stream->Closed) { \
		throw ScriptException("Cannot read closed stream!"); \
	}
#define CHECK_WRITE_STREAM() \
	if (stream->Closed) { \
		throw ScriptException("Cannot write to closed stream!"); \
	} \
	if (!stream->Writable) { \
		throw ScriptException("Cannot write to read-only stream!"); \
	}

#define READ_TYPE_MACRO(type) \
	type data = {}; \
	stream->Interface.ReadBytes(stream->Data, &data, sizeof(data))
#define WRITE_TYPE_MACRO(data, to) \
	data = to(data); \
	stream->Interface.WriteBytes(stream->Data, &data, sizeof(data))

/***
 * \method Close
 * \desc Closes a stream.
 * \param stream (stream): The stream to close.
 * \ns Stream
 */
VMValue StreamImpl::VM_Close(int argCount, VMValue* args, VMThread* thread) {
	VM_CHECK_ARGCOUNT(1);
	ObjStream* stream = thread->GetStream(args, 0);
	if (stream->Closed) {
		throw ScriptException("Cannot close a stream that was already closed!");
	}
	stream->Interface.Close(stream->Data);
	stream->Closed = true;
	return NULL_VAL;
}
/***
 * \method Seek
 * \desc Seeks a stream, relative to the start of the stream.
 * \param stream (stream): The stream to seek.
 * \param offset (integer): Offset to seek to.
 * \ns Stream
 */
VMValue StreamImpl::VM_Seek(int argCount, VMValue* args, VMThread* thread) {
	VM_CHECK_ARGCOUNT(2);
	ObjStream* stream = thread->GetStream(args, 0);
	Sint64 offset = thread->GetInteger(args, 1);
	if (stream->Closed) {
		throw ScriptException("Cannot seek closed stream!");
	}
	stream->Interface.Seek(stream->Data, offset);
	return NULL_VAL;
}
/***
 * \method SeekEnd
 * \desc Seeks a stream, relative to the end.
 * \param stream (stream): The stream to seek.
 * \param offset (integer): Offset to seek to.
 * \ns Stream
 */
VMValue StreamImpl::VM_SeekEnd(int argCount, VMValue* args, VMThread* thread) {
	VM_CHECK_ARGCOUNT(2);
	ObjStream* stream = thread->GetStream(args, 0);
	Sint64 offset = thread->GetInteger(args, 1);
	if (stream->Closed) {
		throw ScriptException("Cannot seek closed stream!");
	}
	stream->Interface.SeekEnd(stream->Data, offset);
	return NULL_VAL;
}
/***
 * \method Skip
 * \desc Seeks a stream, relative to the current position.
 * \param stream (stream): The stream to skip.
 * \param offset (integer): How many bytes to skip.
 * \ns Stream
 */
VMValue StreamImpl::VM_Skip(int argCount, VMValue* args, VMThread* thread) {
	VM_CHECK_ARGCOUNT(2);
	ObjStream* stream = thread->GetStream(args, 0);
	Sint64 offset = thread->GetInteger(args, 1);
	if (stream->Closed) {
		throw ScriptException("Cannot skip closed stream!");
	}
	stream->Interface.Skip(stream->Data, offset);
	return NULL_VAL;
}
/***
 * \method Position
 * \desc Returns the current position of the stream.
 * \param stream (stream): The stream.
 * \return integer The current position of the stream.
 * \ns Stream
 */
VMValue StreamImpl::VM_Position(int argCount, VMValue* args, VMThread* thread) {
	VM_CHECK_ARGCOUNT(1);
	ObjStream* stream = thread->GetStream(args, 0);
	if (stream->Closed) {
		throw ScriptException("Cannot get position of closed stream!");
	}
	return INTEGER_VAL((int)stream->Interface.Position(stream->Data));
}
/***
 * \method Length
 * \desc Returns the length of the stream.
 * \param stream (stream): The stream.
 * \return integer The length of the stream.
 * \ns Stream
 */
VMValue StreamImpl::VM_Length(int argCount, VMValue* args, VMThread* thread) {
	VM_CHECK_ARGCOUNT(1);
	ObjStream* stream = thread->GetStream(args, 0);
	if (stream->Closed) {
		throw ScriptException("Cannot get length of closed stream!");
	}
	return INTEGER_VAL((int)stream->Interface.Length(stream->Data));
}
/***
 * \method ReadByte
 * \desc Reads an unsigned 8-bit number from the stream.
 * \param stream (stream): The stream.
 * \return integer Returns an unsigned 8-bit number as an integer value.
 * \ns Stream
 */
VMValue StreamImpl::VM_ReadByte(int argCount, VMValue* args, VMThread* thread) {
	VM_CHECK_ARGCOUNT(1);
	ObjStream* stream = thread->GetStream(args, 0);
	CHECK_READ_STREAM();
	READ_TYPE_MACRO(Uint8);
	return INTEGER_VAL((int)data);
}
/***
 * \method ReadUInt16
 * \desc Reads an unsigned 16-bit number from the stream.
 * \param stream (stream): The stream.
 * \return integer Returns an unsigned 16-bit number as an integer value.
 * \ns Stream
 */
VMValue StreamImpl::VM_ReadUInt16(int argCount, VMValue* args, VMThread* thread) {
	VM_CHECK_ARGCOUNT(1);
	ObjStream* stream = thread->GetStream(args, 0);
	CHECK_READ_STREAM();
	READ_TYPE_MACRO(Uint16);
	return INTEGER_VAL((int)FROM_LE16(data));
}
/***
 * \method ReadUInt16BE
 * \desc Reads an unsigned big-endian 16-bit number from the stream.
 * \param stream (stream): The stream.
 * \return integer Returns an unsigned big-endian 16-bit number as an integer value.
 * \ns Stream
 */
VMValue StreamImpl::VM_ReadUInt16BE(int argCount, VMValue* args, VMThread* thread) {
	VM_CHECK_ARGCOUNT(1);
	ObjStream* stream = thread->GetStream(args, 0);
	CHECK_READ_STREAM();
	READ_TYPE_MACRO(Uint16);
	return INTEGER_VAL((int)FROM_BE16(data));
}
/***
 * \method ReadUInt32
 * \desc Reads an unsigned 32-bit number from the stream.
 * \param stream (stream): The stream.
 * \return integer Returns an unsigned 32-bit number as an integer value.
 * \ns Stream
 */
VMValue StreamImpl::VM_ReadUInt32(int argCount, VMValue* args, VMThread* thread) {
	VM_CHECK_ARGCOUNT(1);
	ObjStream* stream = thread->GetStream(args, 0);
	CHECK_READ_STREAM();
	READ_TYPE_MACRO(Uint32);
	return INTEGER_VAL((int)FROM_LE32(data));
}
/***
 * \method ReadUInt32BE
 * \desc Reads an unsigned big-endian 32-bit number from the stream.
 * \param stream (stream): The stream.
 * \return integer Returns an unsigned big-endian 32-bit number as an integer value.
 * \ns Stream
 */
VMValue StreamImpl::VM_ReadUInt32BE(int argCount, VMValue* args, VMThread* thread) {
	VM_CHECK_ARGCOUNT(1);
	ObjStream* stream = thread->GetStream(args, 0);
	CHECK_READ_STREAM();
	READ_TYPE_MACRO(Uint32);
	return INTEGER_VAL((int)FROM_BE32(data));
}
/***
 * \method ReadUInt64
 * \desc Reads an unsigned 64-bit number from the stream.
 * \param stream (stream): The stream.
 * \return integer Returns an unsigned 64-bit number as an integer value.
 * \ns Stream
 */
VMValue StreamImpl::VM_ReadUInt64(int argCount, VMValue* args, VMThread* thread) {
	VM_CHECK_ARGCOUNT(1);
	ObjStream* stream = thread->GetStream(args, 0);
	CHECK_READ_STREAM();
	READ_TYPE_MACRO(Uint64);
	return INTEGER_VAL((int)FROM_LE64(data));
}
/***
 * \method ReadInt16
 * \desc Reads a signed 16-bit number from the stream.
 * \param stream (stream): The stream.
 * \return integer Returns a signed 16-bit number as an integer value.
 * \ns Stream
 */
VMValue StreamImpl::VM_ReadInt16(int argCount, VMValue* args, VMThread* thread) {
	VM_CHECK_ARGCOUNT(1);
	ObjStream* stream = thread->GetStream(args, 0);
	CHECK_READ_STREAM();
	READ_TYPE_MACRO(Sint16);
	return INTEGER_VAL((int)FROM_LE16(data));
}
/***
 * \method ReadInt16BE
 * \desc Reads a signed big-endian 16-bit number from the stream.
 * \param stream (stream): The stream.
 * \return integer Returns a signed big-endian 16-bit number as an integer value.
 * \ns Stream
 */
VMValue StreamImpl::VM_ReadInt16BE(int argCount, VMValue* args, VMThread* thread) {
	VM_CHECK_ARGCOUNT(1);
	ObjStream* stream = thread->GetStream(args, 0);
	CHECK_READ_STREAM();
	READ_TYPE_MACRO(Sint16);
	return INTEGER_VAL((int)FROM_BE16(data));
}
/***
 * \method ReadInt32
 * \desc Reads a signed 32-bit number from the stream.
 * \param stream (stream): The stream.
 * \return integer Returns a signed 32-bit number as an integer value.
 * \ns Stream
 */
VMValue StreamImpl::VM_ReadInt32(int argCount, VMValue* args, VMThread* thread) {
	VM_CHECK_ARGCOUNT(1);
	ObjStream* stream = thread->GetStream(args, 0);
	CHECK_READ_STREAM();
	READ_TYPE_MACRO(Sint32);
	return INTEGER_VAL((int)FROM_LE32(data));
}
/***
 * \method ReadInt32BE
 * \desc Reads a signed big-endian 32-bit number from the stream.
 * \param stream (stream): The stream.
 * \return integer Returns a signed big-endian 32-bit number as an integer value.
 * \ns Stream
 */
VMValue StreamImpl::VM_ReadInt32BE(int argCount, VMValue* args, VMThread* thread) {
	VM_CHECK_ARGCOUNT(1);
	ObjStream* stream = thread->GetStream(args, 0);
	READ_TYPE_MACRO(Sint32);
	return INTEGER_VAL((int)FROM_BE32(data));
}
/***
 * \method ReadInt64
 * \desc Reads a signed 64-bit number from the stream.
 * \param stream (stream): The stream.
 * \return integer Returns a signed 64-bit Integer value.
 * \ns Stream
 */
VMValue StreamImpl::VM_ReadInt64(int argCount, VMValue* args, VMThread* thread) {
	VM_CHECK_ARGCOUNT(1);
	ObjStream* stream = thread->GetStream(args, 0);
	CHECK_READ_STREAM();
	READ_TYPE_MACRO(Sint64);
	return INTEGER_VAL((int)FROM_LE64(data));
}
/***
 * \method ReadFloat
 * \desc Reads a floating point number from the stream.
 * \param stream (stream): The stream.
 * \return decimal Returns a decimal value.
 * \ns Stream
 */
VMValue StreamImpl::VM_ReadFloat(int argCount, VMValue* args, VMThread* thread) {
	VM_CHECK_ARGCOUNT(1);
	ObjStream* stream = thread->GetStream(args, 0);
	CHECK_READ_STREAM();
	READ_TYPE_MACRO(float);
	return DECIMAL_VAL(FROM_LE32F(data));
}
/***
 * \method ReadString
 * \desc Reads a null-terminated string from the stream.
 * \param stream (stream): The stream.
 * \return string Returns a string value.
 * \ns Stream
 */
VMValue StreamImpl::VM_ReadString(int argCount, VMValue* args, VMThread* thread) {
	VM_CHECK_ARGCOUNT(1);
	ObjStream* stream = thread->GetStream(args, 0);
	CHECK_READ_STREAM();
	VMValue obj = NULL_VAL;
	if (thread->Manager->Lock()) {
		StreamInterface& interface = stream->Interface;
		void* streamPtr = stream->Data;

		size_t start = interface.Position(streamPtr);
		Uint8 byte = 0;
		do {
			interface.ReadBytes(streamPtr, &byte, sizeof(Uint8));
		} while (byte);

		size_t size = interface.Position(streamPtr) - start;
		char* line = (char*)MEMORY_ALLOC(size + 1);
		if (size > 0) {
			interface.Skip(streamPtr, -size);
			interface.ReadBytes(streamPtr, line, size);
		}
		line[size] = 0;

		obj = OBJECT_VAL(thread->Manager->TakeString(line));
		thread->Manager->Unlock();
	}
	return obj;
}
/***
 * \method ReadLine
 * \desc Reads a line from the stream.
 * \param stream (stream): The stream.
 * \return string Returns a string value.
 * \ns Stream
 */
VMValue StreamImpl::VM_ReadLine(int argCount, VMValue* args, VMThread* thread) {
	VM_CHECK_ARGCOUNT(1);
	ObjStream* stream = thread->GetStream(args, 0);
	CHECK_READ_STREAM();
	VMValue obj = NULL_VAL;
	if (thread->Manager->Lock()) {
		StreamInterface& interface = stream->Interface;
		void* streamPtr = stream->Data;

		Uint8 byte = 0;
		size_t start = interface.Position(streamPtr);
		do {
			interface.ReadBytes(streamPtr, &byte, sizeof(Uint8));
		} while (byte != '\n' && byte);

		size_t size = interface.Position(streamPtr) - start;
		char* line = (char*)MEMORY_ALLOC(size + 1);
		if (size > 0) {
			interface.Skip(streamPtr, -size);
			interface.ReadBytes(streamPtr, line, size);
		}
		line[size] = 0;

		obj = OBJECT_VAL(thread->Manager->TakeString(line));
		thread->Manager->Unlock();
	}
	return obj;
}
/***
 * \method WriteByte
 * \desc Writes an unsigned 8-bit number to the stream.
 * \param stream (stream): The stream.
 * \param value (integer): The value to write.
 * \ns Stream
 */
VMValue StreamImpl::VM_WriteByte(int argCount, VMValue* args, VMThread* thread) {
	VM_CHECK_ARGCOUNT(2);
	ObjStream* stream = thread->GetStream(args, 0);
	Uint8 data = thread->GetInteger(args, 1);
	CHECK_WRITE_STREAM();
	WRITE_TYPE_MACRO(data,);
	return NULL_VAL;
}
/***
 * \method WriteUInt16
 * \desc Writes an unsigned 16-bit number to the stream.
 * \param stream (stream): The stream.
 * \param value (integer): The value to write.
 * \ns Stream
 */
VMValue StreamImpl::VM_WriteUInt16(int argCount, VMValue* args, VMThread* thread) {
	VM_CHECK_ARGCOUNT(2);
	ObjStream* stream = thread->GetStream(args, 0);
	Uint16 data = thread->GetInteger(args, 1);
	CHECK_WRITE_STREAM();
	WRITE_TYPE_MACRO(data, TO_LE16);
	return NULL_VAL;
}
/***
 * \method WriteUInt16BE
 * \desc Writes an unsigned big-endian 16-bit number to the stream.
 * \param stream (stream): The stream.
 * \param value (integer): The value to write.
 * \ns Stream
 */
VMValue StreamImpl::VM_WriteUInt16BE(int argCount, VMValue* args, VMThread* thread) {
	VM_CHECK_ARGCOUNT(2);
	ObjStream* stream = thread->GetStream(args, 0);
	Uint16 data = thread->GetInteger(args, 1);
	CHECK_WRITE_STREAM();
	WRITE_TYPE_MACRO(data, TO_BE16);
	return NULL_VAL;
}
/***
 * \method WriteUInt32
 * \desc Writes an unsigned 32-bit number to the stream.
 * \param stream (stream): The stream.
 * \param value (integer): The value to write.
 * \ns Stream
 */
VMValue StreamImpl::VM_WriteUInt32(int argCount, VMValue* args, VMThread* thread) {
	VM_CHECK_ARGCOUNT(2);
	ObjStream* stream = thread->GetStream(args, 0);
	Uint32 data = thread->GetInteger(args, 1);
	CHECK_WRITE_STREAM();
	WRITE_TYPE_MACRO(data, TO_LE32);
	return NULL_VAL;
}
/***
 * \method WriteUInt32BE
 * \desc Writes an unsigned big-endian 32-bit number to the stream.
 * \param stream (stream): The stream.
 * \param value (integer): The value to write.
 * \ns Stream
 */
VMValue StreamImpl::VM_WriteUInt32BE(int argCount, VMValue* args, VMThread* thread) {
	VM_CHECK_ARGCOUNT(2);
	ObjStream* stream = thread->GetStream(args, 0);
	Uint32 data = thread->GetInteger(args, 1);
	CHECK_WRITE_STREAM();
	WRITE_TYPE_MACRO(data, TO_BE32);
	return NULL_VAL;
}
/***
 * \method WriteUInt64
 * \desc Writes an unsigned 64-bit number to the stream.
 * \param stream (stream): The stream.
 * \param value (integer): The value to write.
 * \ns Stream
 */
VMValue StreamImpl::VM_WriteUInt64(int argCount, VMValue* args, VMThread* thread) {
	VM_CHECK_ARGCOUNT(2);
	ObjStream* stream = thread->GetStream(args, 0);
	Uint64 data = thread->GetInteger(args, 1);
	CHECK_WRITE_STREAM();
	WRITE_TYPE_MACRO(data, TO_LE64);
	return NULL_VAL;
}
/***
 * \method WriteInt16
 * \desc Writes a signed 16-bit number to the stream.
 * \param stream (stream): The stream.
 * \param value (integer): The value to write.
 * \ns Stream
 */
VMValue StreamImpl::VM_WriteInt16(int argCount, VMValue* args, VMThread* thread) {
	VM_CHECK_ARGCOUNT(2);
	ObjStream* stream = thread->GetStream(args, 0);
	Sint16 data = thread->GetInteger(args, 1);
	CHECK_WRITE_STREAM();
	WRITE_TYPE_MACRO(data, TO_LE16);
	return NULL_VAL;
}
/***
 * \method WriteInt16BE
 * \desc Writes a signed big-endian 16-bit number to the stream.
 * \param stream (stream): The stream.
 * \param value (integer): The value to write.
 * \ns Stream
 */
VMValue StreamImpl::VM_WriteInt16BE(int argCount, VMValue* args, VMThread* thread) {
	VM_CHECK_ARGCOUNT(2);
	ObjStream* stream = thread->GetStream(args, 0);
	Sint16 data = thread->GetInteger(args, 1);
	CHECK_WRITE_STREAM();
	WRITE_TYPE_MACRO(data, TO_BE16);
	return NULL_VAL;
}
/***
 * \method WriteInt32
 * \desc Writes a signed 32-bit number to the stream.
 * \param stream (stream): The stream.
 * \param value (integer): The value to write.
 * \ns Stream
 */
VMValue StreamImpl::VM_WriteInt32(int argCount, VMValue* args, VMThread* thread) {
	VM_CHECK_ARGCOUNT(2);
	ObjStream* stream = thread->GetStream(args, 0);
	Sint32 data = thread->GetInteger(args, 1);
	CHECK_WRITE_STREAM();
	WRITE_TYPE_MACRO(data, TO_LE32);
	return NULL_VAL;
}
/***
 * \method WriteInt32BE
 * \desc Writes a signed big-endian 32-bit number to the stream.
 * \param stream (stream): The stream.
 * \param value (integer): The value to write.
 * \ns Stream
 */
VMValue StreamImpl::VM_WriteInt32BE(int argCount, VMValue* args, VMThread* thread) {
	VM_CHECK_ARGCOUNT(2);
	ObjStream* stream = thread->GetStream(args, 0);
	Sint32 data = thread->GetInteger(args, 1);
	CHECK_WRITE_STREAM();
	WRITE_TYPE_MACRO(data, TO_BE32);
	return NULL_VAL;
}
/***
 * \method WriteInt64
 * \desc Writes a signed 64-bit number to the stream.
 * \param stream (stream): The stream.
 * \param value (integer): The value to write.
 * \ns Stream
 */
VMValue StreamImpl::VM_WriteInt64(int argCount, VMValue* args, VMThread* thread) {
	VM_CHECK_ARGCOUNT(2);
	ObjStream* stream = thread->GetStream(args, 0);
	Sint64 data = thread->GetInteger(args, 1);
	CHECK_WRITE_STREAM();
	WRITE_TYPE_MACRO(data, TO_LE64);
	return NULL_VAL;
}
/***
 * \method WriteFloat
 * \desc Writes a floating point number to the stream.
 * \param stream (stream): The stream.
 * \param value (decimal): The value to write.
 * \ns Stream
 */
VMValue StreamImpl::VM_WriteFloat(int argCount, VMValue* args, VMThread* thread) {
	VM_CHECK_ARGCOUNT(2);
	ObjStream* stream = thread->GetStream(args, 0);
	float data = thread->GetDecimal(args, 1);
	CHECK_WRITE_STREAM();
	WRITE_TYPE_MACRO(data, TO_LE32F);
	return NULL_VAL;
}
/***
 * \method WriteString
 * \desc Writes a null-terminated string to the stream.
 * \param stream (stream): The stream.
 * \param string (string): The string to write.
 * \ns Stream
 */
VMValue StreamImpl::VM_WriteString(int argCount, VMValue* args, VMThread* thread) {
	VM_CHECK_ARGCOUNT(2);
	ObjStream* stream = thread->GetStream(args, 0);
	char* string = thread->GetString(args, 1);
	CHECK_WRITE_STREAM();
	stream->Interface.WriteBytes(stream->Data, (void*)string, strlen(string) + 1);
	return NULL_VAL;
}
#undef CHECK_WRITE_STREAM
#undef CHECK_READ_STREAM
#undef READ_TYPE_MACRO
#undef WRITE_TYPE_MACRO
#endif

}
