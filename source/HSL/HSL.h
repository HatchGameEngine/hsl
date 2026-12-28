#ifndef HSL_HSL_H
#define HSL_HSL_H

#include <HSL/API.h>

#include <string>

namespace hsl {

void Init();
void Dispose();

void SetScriptManagerLockFunction(hsl_LockFunction function);
void SetScriptManagerUnlockFunction(hsl_UnlockFunction function);

#ifdef HSL_LIBRARY
class ScriptManager;

hsl_ErrorResponse HandleVMRuntimeError(ScriptManager* manager, hsl_Result error, std::string text);
#endif

void SetShowGarbageCollectionOutput(bool showGarbageCollectionOutput);
bool ShouldShowGarbageCollectionOutput();
const char* GetScriptsDirectory();
void SetScriptsDirectory(const char* directory);
const char* GetVersionText();

}

#endif /* HSL_HSL_H */
