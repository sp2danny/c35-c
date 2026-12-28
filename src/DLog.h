
#pragma once

#include "pch.hpp"

#include "Common.h"

namespace C35
{

namespace Log {

	enum Severity { sError, sWarning, sDebug, sInfo };

	extern void Message(Severity, std::string);

	extern std::vector<std::string> Tail(Severity, int, bool = true);

	extern void setFile(std::string, Severity);
}

}
