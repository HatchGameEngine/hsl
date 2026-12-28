#ifndef HSL_HSL_H
#define HSL_HSL_H

#include <HSL/Types.h>

#include <string>

namespace hsl {

void Init();
void Dispose();

void SetScriptManagerLockFunction(LockFunction function);
void SetScriptManagerUnlockFunction(UnlockFunction function);

void SetShowGarbageCollectionOutput(bool showGarbageCollectionOutput);
bool ShouldShowGarbageCollectionOutput();
const char* GetScriptsDirectory();
void SetScriptsDirectory(const char* directory);
const char* GetVersionText();

}

#endif /* HSL_HSL_H */
