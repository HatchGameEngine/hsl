#ifndef MAIN_H
#define MAIN_H

#include <string>

namespace hsl {

#ifndef HSL_LIBRARY
int Main(int argc, char* args[]);
#endif

bool InStandaloneREPL();

void StandaloneExit(std::string error);

}

#endif /* MAIN_H */
