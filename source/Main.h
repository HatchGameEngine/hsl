#ifndef MAIN_H
#define MAIN_H

#include <HSL/API.h>

#include <string>

namespace hsl {

#ifndef HSL_LIBRARY
int Main(int argc, char* args[]);
#endif

bool InStandaloneREPL();

void StandaloneExit(std::string error);

#ifdef HSL_LIBRARY
class ScriptManager;

hsl_ErrorResponse HandleVMRuntimeError(ScriptManager* manager, hsl_Result error, std::string text);
#endif

}

#endif /* MAIN_H */
