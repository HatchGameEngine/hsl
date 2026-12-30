#ifndef HSL_TYPEIMPL_STREAMIMPL_H
#define HSL_TYPEIMPL_STREAMIMPL_H

#include <HSL/Types.h>
#include <HSL/TypeImpl/TypeImpl.h>

namespace hsl {

class ScriptManager;

#define CLASS_STREAM "Stream"

#define IS_STREAM(value) IsNativeInstance(value, CLASS_STREAM)
#define AS_STREAM(value) ((ObjStream*)AS_OBJECT(value))

class StreamImpl : public TypeImpl {
public:
	StreamImpl(ScriptManager* manager);

	static Obj* Constructor(VMThread* thread);
	ObjStream* New(StreamInterface* interface, void* data, bool writable);
	static void Dispose(Obj* object);

#ifdef HSL_VM
	static VMValue VM_Close(int argCount, VMValue* args, VMThread* thread);
	static VMValue VM_Seek(int argCount, VMValue* args, VMThread* thread);
	static VMValue VM_SeekEnd(int argCount, VMValue* args, VMThread* thread);
	static VMValue VM_Skip(int argCount, VMValue* args, VMThread* thread);
	static VMValue VM_Position(int argCount, VMValue* args, VMThread* thread);
	static VMValue VM_Length(int argCount, VMValue* args, VMThread* thread);
	static VMValue VM_ReadByte(int argCount, VMValue* args, VMThread* thread);
	static VMValue VM_ReadUInt16(int argCount, VMValue* args, VMThread* thread);
	static VMValue VM_ReadUInt16BE(int argCount, VMValue* args, VMThread* thread);
	static VMValue VM_ReadUInt32(int argCount, VMValue* args, VMThread* thread);
	static VMValue VM_ReadUInt32BE(int argCount, VMValue* args, VMThread* thread);
	static VMValue VM_ReadUInt64(int argCount, VMValue* args, VMThread* thread);
	static VMValue VM_ReadInt16(int argCount, VMValue* args, VMThread* thread);
	static VMValue VM_ReadInt16BE(int argCount, VMValue* args, VMThread* thread);
	static VMValue VM_ReadInt32(int argCount, VMValue* args, VMThread* thread);
	static VMValue VM_ReadInt32BE(int argCount, VMValue* args, VMThread* thread);
	static VMValue VM_ReadInt64(int argCount, VMValue* args, VMThread* thread);
	static VMValue VM_ReadFloat(int argCount, VMValue* args, VMThread* thread);
	static VMValue VM_ReadString(int argCount, VMValue* args, VMThread* thread);
	static VMValue VM_ReadLine(int argCount, VMValue* args, VMThread* thread);
	static VMValue VM_WriteByte(int argCount, VMValue* args, VMThread* thread);
	static VMValue VM_WriteUInt16(int argCount, VMValue* args, VMThread* thread);
	static VMValue VM_WriteUInt16BE(int argCount, VMValue* args, VMThread* thread);
	static VMValue VM_WriteUInt32(int argCount, VMValue* args, VMThread* thread);
	static VMValue VM_WriteUInt32BE(int argCount, VMValue* args, VMThread* thread);
	static VMValue VM_WriteUInt64(int argCount, VMValue* args, VMThread* thread);
	static VMValue VM_WriteInt16(int argCount, VMValue* args, VMThread* thread);
	static VMValue VM_WriteInt16BE(int argCount, VMValue* args, VMThread* thread);
	static VMValue VM_WriteInt32(int argCount, VMValue* args, VMThread* thread);
	static VMValue VM_WriteInt32BE(int argCount, VMValue* args, VMThread* thread);
	static VMValue VM_WriteInt64(int argCount, VMValue* args, VMThread* thread);
	static VMValue VM_WriteFloat(int argCount, VMValue* args, VMThread* thread);
	static VMValue VM_WriteString(int argCount, VMValue* args, VMThread* thread);
#endif
};

}

#endif /* HSL_TYPEIMPL_STREAMIMPL_H */
