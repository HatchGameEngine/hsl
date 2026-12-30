#ifndef HSL_STANDARDLIBRARY_FILE_H
#define HSL_STANDARDLIBRARY_FILE_H

#if defined(HSL_VM) && defined(HSL_STDLIB_FILE)
#include <HSL/Types.h>
#include <HSL/VMThread.h>

namespace hsl {

namespace stdlib {
VMValue File_Exists(int argCount, VMValue* args, VMThread* thread);
VMValue File_ReadAllText(int argCount, VMValue* args, VMThread* thread);
VMValue File_WriteAllText(int argCount, VMValue* args, VMThread* thread);
};

}
#endif

#endif /* HSL_STANDARDLIBRARY_FILE_H */
