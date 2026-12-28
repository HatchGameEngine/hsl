#include <HSL/Bytecode.h>
#include <HSL/ScriptManager.h>
#include <HSL/Version.h>
#include <Utilities/Log.h>

#ifdef USE_CLOCK
#include <Utilities/Clock.h>
#endif

#ifdef VM_DEBUG
#include <HSL/VMThreadDebugger.h>
#endif

std::string ScriptsDirectory;

bool PrintGarbageCollectionOutput = false;

namespace hsl {

void Init() {
	Log::Init();
#ifdef USE_CLOCK
	Clock::Init();
#endif

	Bytecode::MakeOpcodeInfo();

#ifdef HSL_COMPILER
	Compiler::Init();
#endif

	ScriptManager::Init();

#ifdef VM_DEBUG
	VMThreadDebugger::Initialize();
#endif
}

void Dispose() {
	ScriptManager::Dispose();
#ifdef HSL_COMPILER
	Compiler::Dispose();
#endif
#ifdef VM_DEBUG
	VMThreadDebugger::Dispose();
#endif

	Bytecode::FreeOpcodeInfo();

	Log::Close();
}

void SetShowGarbageCollectionOutput(bool showGarbageCollectionOutput) {
	PrintGarbageCollectionOutput = showGarbageCollectionOutput;
}
bool ShouldShowGarbageCollectionOutput() {
	return PrintGarbageCollectionOutput;
}

const char* GetScriptsDirectory() {
	if (ScriptsDirectory.size() > 0) {
		return ScriptsDirectory.c_str();
	}

	return nullptr;
}

void SetScriptsDirectory(const char* path) {
	if (path == nullptr) {
		ScriptsDirectory = "";
		return;
	}

	ScriptsDirectory = std::string(path);
}

void SetScriptManagerLockFunction(LockFunction function) {
	ScriptManager::GlobalLockFunction = function;
}

void SetScriptManagerUnlockFunction(UnlockFunction function) {
	ScriptManager::GlobalUnlockFunction = function;
}

const char* GetVersionText() {
#ifdef GIT_COMMIT_HASH
	return "HSL " HSL_VERSION " (commit " GIT_COMMIT_HASH ")";
#else
	return "HSL " HSL_VERSION;
#endif
}

}
