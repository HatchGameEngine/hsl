#ifndef EXCEPTIONS_SCRIPTEXCEPTION_H
#define EXCEPTIONS_SCRIPTEXCEPTION_H

#include <stdexcept>
#include <string>

namespace hsl {

class ScriptException : public std::runtime_error {
public:
	ScriptException(const std::string& message) : std::runtime_error(message) {}
};

}

#endif /* HSL_EXCEPTIONS_SCRIPTEXCEPTION_H */
