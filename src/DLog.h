
#pragma once

#include "common.h"

namespace C35
{

namespace Log {

	enum Severity { sError, sWarning, sDebug, sInfo };

	extern void Message(Severity, std::string);

	extern std::vector<std::string> Tail(Severity, int);

	extern void setFile(std::string);
}

}
