#ifndef HSL_SCRIPTMANAGER_H
#define HSL_SCRIPTMANAGER_H

#include <HSL/Bytecode.h>
#include <HSL/GarbageCollector.h>
#include <HSL/Exceptions/ScriptException.h>
#include <HSL/HashMap.h>
#include <HSL/Types.h>
#include <HSL/VMThread.h>
#include <Includes/Types.h>

#ifdef HSL_COMPILER
#include <HSL/Compiler.h>
#endif

#ifdef HSL_LIBRARY
#include <HSL/API.h>
#endif

#ifdef USE_SDL
#include <SDL2/SDL.h>
#endif

namespace hsl {

#define OBJECTS_DIR_NAME "Objects/"

#define MAX_VM_THREADS 8

#define VM_CHECK_ARGCOUNT(expects) \
	if (!thread->CheckArgCount(argCount, expects)) { \
		return NULL_VAL; \
	}
#define VM_CHECK_AT_LEAST_ARGCOUNT(expects) \
	if (!thread->CheckAtLeastArgCount(argCount, expects)) { \
		return NULL_VAL; \
	}

#define VM_GET_ARG(argIndex, argFunction) (thread->argFunction(args, argIndex))
#define VM_GET_ARG_OPT(argIndex, argFunction, argDefault) \
	(argIndex < argCount ? VM_GET_ARG(argIndex, argFunction) : argDefault)

class ArrayImpl;
class FunctionImpl;
class InstanceImpl;
class MapImpl;
class NativeFunctionImpl;
class StreamImpl;
class StringImpl;

class ScriptManager {
private:
#ifdef HSL_LIBRARY
	hsl_ClassExistenceHandler ClassExistenceHandler = nullptr;
	hsl_ImportScriptHandler ImportScriptHandler = nullptr;
	hsl_ImportClassHandler ImportClassHandler = nullptr;
	hsl_WithIteratorHandler WithIteratorHandler = nullptr;
#endif

#if defined(HSL_VM) && defined(VM_DEBUG)
	HashMap<SourceFile*>* SourceFiles = nullptr;

	void LoadSourceCodeLines(SourceFile* sourceFile, char* text);
#endif

	void InitThread(VMThread* thread);

protected:
	void Clear();

	// These few can be overridden by the program that is using the library
	virtual void OnDestroyObject(Obj* object);
#ifdef HSL_VM
	virtual bool ShouldLogGarbageCollection();
	virtual void LogGarbageCollection(size_t startSize);
	virtual Uint32 GetFilenameHash(const char* filename);
#ifdef VM_DEBUG
	virtual Uint32 GetBranchLimit();
	virtual char* ReadSourceFile(const char* sourceFilename);
#endif
#endif

public:
	static LockFunction GlobalLockFunction;
	static UnlockFunction GlobalUnlockFunction;
#ifdef HSL_VM
	static bool LoadAllClasses;
#ifdef VM_DEBUG
	bool BreakpointsEnabled = false;
#endif
#ifdef HSL_LIBRARY
	hsl_RuntimeErrorHandler RuntimeErrorHandler = nullptr;
	bool HasWithIteratorHandler = false;
	char* LastCompileError = nullptr;
#endif
	HashMap<VMValue>* Globals = nullptr;
	VMThread Threads[MAX_VM_THREADS];
	Uint32 ThreadCount = 0;
	GarbageCollector* GC = nullptr;
	std::vector<ObjModule*> ModuleList;
	std::vector<ObjModule*> TempModuleList;
	HashMap<BytecodeContainer>* Sources = nullptr;
	HashMap<ObjClass*>* Classes = nullptr;
	HashMap<ObjModule*>* Modules = nullptr;
	HashMap<char*>* Tokens = nullptr;
	std::vector<ObjNamespace*> AllNamespaces;
#endif

#ifdef USE_SDL
	SDL_mutex* GlobalLock = nullptr;
#endif

	Obj* RootObject = nullptr;
	HashMap<VMValue>* Constants = nullptr;

	ankerl::unordered_dense::map<std::string_view, ObjString*>* Strings = nullptr;

	ArrayImpl* ImplArray = nullptr;
	FunctionImpl* ImplFunction = nullptr;
	InstanceImpl* ImplInstance = nullptr;
	MapImpl* ImplMap = nullptr;
	NativeFunctionImpl* ImplNativeFunction = nullptr;
	StreamImpl* ImplStream = nullptr;
	StringImpl* ImplString = nullptr;
	HashMap<ObjClass*>* ImplClasses = nullptr;

	ScriptManager();
	virtual ~ScriptManager();

	void DestroyObject(Obj* object);
	void FreeFunction(Obj* object);
	void FreeModule(Obj* object);
	void FreeClass(Obj* object);
	void FreeEnumeration(Obj* object);
	void FreeNamespace(Obj* object);
	void FreeBoundMethod(Obj* object);
#ifdef HSL_VM
	void RemoveTemporaryModules();
	void RequestGarbageCollection(bool doLog);
	void ForceGarbageCollection(bool doLog);
	void ResetStack();
	virtual void MarkRoots(GarbageCollector* gc);
	virtual void MarkEntity(GarbageCollector* gc, Obj* object);
	virtual void Print(const char* text);
#ifdef HSL_LIBRARY
	virtual hsl_ErrorResponse HandleRuntimeError(VMThread* thread, hsl_Result error, const char* text);
#endif
#ifdef VM_DEBUG
	virtual void OnBreakpointEnter(VMThread* thread);
	virtual void OnBreakpointExit(VMThread* thread);
#endif
	virtual void OnImportFailure(VMThread* thread, const char* scriptName);
	virtual bool IterateWith(VMThread* thread, int state, VMValue receiver, WithIter* it, VMValue* newReceiver);
#endif
	static void Init();
	static void Dispose();
	bool Lock() {
#if defined(USE_SDL)
		return SDL_LockMutex(GlobalLock) == 0;
#else
		if (!GlobalLockFunction || !GlobalUnlockFunction) {
			return true;
		}

		return GlobalLockFunction(this);
#endif
	}
	bool Unlock() {
#if defined(USE_SDL)
		return SDL_UnlockMutex(GlobalLock) == 0;
#else
		if (!GlobalLockFunction || !GlobalUnlockFunction) {
			return true;
		}

		return GlobalUnlockFunction(this);
#endif
	}
#ifdef HSL_VM
	VMThread* NewThread();
	void DisposeThread(VMThread* thread);
	void DefineMethod(VMThread* thread, ObjFunction* function, Uint32 hash);
	void DefineNative(ObjClass* klass, const char* name, NativeFn function);
	void GlobalLinkInteger(ObjClass* klass, const char* name, int* value);
	void GlobalLinkDecimal(ObjClass* klass, const char* name, float* value);
	void GlobalConstInteger(ObjClass* klass, const char* name, int value);
	void GlobalConstDecimal(ObjClass* klass, const char* name, float value);
	virtual ObjClass* GetClassParent(Obj* object, ObjClass* klass);
	bool GetClassMethod(ObjClass* klass, Uint32 hash, VMValue* callable);
	bool GetClassMethod(Obj* object, ObjClass* klass, Uint32 hash, VMValue* callable);
	bool ClassHasMethod(ObjClass* klass, Uint32 hash);
#endif
	virtual void LinkStandardLibrary();
#ifdef HSL_VM
	Bytecode* ReadBytecode(BytecodeContainer bytecodeContainer);
	Bytecode* ReadBytecode(Uint8* data, size_t size);
	ObjModule* LoadBytecode(Bytecode* bytecode, const char* filename, Uint32 filenameHash);
	ObjModule* LoadBytecode(Bytecode* bytecode, const char* filename);
	ObjModule* LoadBytecode(BytecodeContainer bytecodeContainer, const char* filename);
	ObjModule* LoadBytecode(Uint8* data, size_t size, const char* filename);
	bool RunBytecode(VMThread* thread, Bytecode* bytecode, const char* filename, Uint32 filenameHash);
	bool RunBytecode(VMThread* thread, BytecodeContainer bytecodeContainer, const char* filename);
#ifdef VM_DEBUG
	void AddModuleBreakpoints(VMThread* thread, ObjModule* module);
#endif
	bool CallFunction(const char* functionName);
	VMValue FindFunction(const char* functionName);
	virtual bool ScriptExists(const char* name);
	virtual bool ClassExists(const char* className);
	virtual bool ClassExists(Uint32 hash);
	bool IsClassLoaded(const char* className);
	bool IsStandardLibraryClass(const char* className);
	virtual bool LoadScript(VMThread* thread, const char* filename);
#ifdef HSL_COMPILER
	bool LoadScriptFromText(VMThread* thread, char* code, const char* filename);
	ObjModule* CompileScript(VMThread* thread, char* code, const char* filename);
	ObjModule* CompileAndLoad(VMThread* thread, const char* code, const char* filename, CompilerSettings settings);
	ObjModule* CompileAndLoad(VMThread* thread, Compiler* compiler, const char* code, const char* filename);
#endif
	bool IsScriptLoaded(const char* filename);
	ObjModule* GetScriptModule(const char* filename);
	ObjFunction* GetFunctionAtScriptLine(ObjModule* module, int lineNum);
#ifdef HSL_LIBRARY
	void SetClassExistenceHandler(hsl_ClassExistenceHandler handler);
	void SetImportScriptHandler(hsl_ImportScriptHandler handler);
	void SetImportClassHandler(hsl_ImportClassHandler handler);
	void SetWithIteratorHandler(hsl_WithIteratorHandler handler);
	bool CallWithIteratorHandler(int state, VMValue receiver, int* index, VMValue* newReceiver);
#endif
	virtual bool LoadObjectClass(VMThread* thread, const char* objectName);
	ObjClass* GetObjectClass(const char* className);
#ifdef VM_DEBUG
	char* GetSourceCodeLine(const char* sourceFilename, int line);
	void AddSourceFile(const char* sourceFilename, char* text);
	void RemoveSourceFile(const char* sourceFilename);
#endif
#endif
#ifdef HSL_VM
	int GetInteger(VMValue* args, int index, VMThread* thread);
	float GetDecimal(VMValue* args, int index, VMThread* thread);
	char* GetString(VMValue* args, int index, VMThread* thread);
	ObjString* GetVMString(VMValue* args, int index, VMThread* thread);
	ObjArray* GetArray(VMValue* args, int index, VMThread* thread);
	ObjMap* GetMap(VMValue* args, int index, VMThread* thread);
	ObjInstance* GetInstance(VMValue* args, int index, VMThread* thread);
	ObjFunction* GetFunction(VMValue* args, int index, VMThread* thread);
#endif

#ifdef HSL_VM
	static VMValue VM_GetClass(int argCount, VMValue* args, VMThread* thread);
	static VMValue VM_HasField(int argCount, VMValue* args, VMThread* thread);
	static VMValue VM_GetField(int argCount, VMValue* args, VMThread* thread);
	static VMValue VM_SetField(int argCount, VMValue* args, VMThread* thread);
#endif

	Obj* AllocateObject(size_t size, ObjType type);
	ObjString* GetInternedString(std::string_view view);
	ObjString* CreateInternedString(std::string_view view);
	ObjString* AllocateString(char* chars, size_t length);
	ObjString* TakeString(char* chars, size_t length);
	ObjString* TakeString(char* chars);
	ObjString* CopyString(const char* chars, size_t length);
	ObjString* CopyString(const char* chars);
	ObjString* CopyString(std::string string);
	ObjString* CopyString(ObjString* string);
	ObjFunction* NewFunction();
	ObjNative* NewNative(NativeFn function);
	ObjAPINative* NewAPINative(APINativeFn function);
	ObjUpvalue* NewUpvalue(VMValue* slot);
	ObjClosure* NewClosure(ObjFunction* function);
	ObjClass* NewClass(Uint32 hash);
	ObjClass* NewClass(const char* className);
	ObjInstance* NewInstance(ObjClass* klass);
	ObjBoundMethod* NewBoundMethod(Obj* method, VMValue* args, Uint8 argCount);
	ObjArray* NewArray();
	ObjMap* NewMap();
	ObjNamespace* NewNamespace(Uint32 hash);
	ObjNamespace* NewNamespace(const char* nsName);
	ObjEnum* NewEnum(Uint32 hash);
	ObjModule* NewModule();
	Obj* NewNativeInstance(size_t size);

	static bool GetArity(VMValue callee, int& minArity, int& maxArity);

	std::string GetClassName(Uint32 hash);

	VMValue CastValueAsString(VMValue v);
	VMValue ConcatenateValues(VMValue va, VMValue vb);
};

}

#endif /* HSL_SCRIPTMANAGER_H */
