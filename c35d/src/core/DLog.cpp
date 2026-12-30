
#include "pch.hpp"

#include "DLog.h"

namespace C35::Log
{

using STP = std::chrono::time_point<std::chrono::system_clock>;

struct Msg
{
	Severity sev;
	std::string msg;
	STP stamp;
};

std::ostream& operator<<(std::ostream& out, const STP& tp)
{
	std::string s = std::format("{:%Y-%m-%d %H:%M:%S}", std::chrono::floor<std::chrono::seconds>(tp) ); 
	out << s;
	return out;
}

std::ostream& operator<<(std::ostream& out, C35::Log::Severity sev)
{
	switch (sev)
	{
		case sError:   out << " Error   "; break;
		case sWarning: out << " Warning "; break;
		case sDebug:   out << " Debug   "; break;			
		case sInfo:    out << " Info    "; break;
		default:       out << " Unknown "; break;
	}
	return out;
}

std::vector<Msg> dlog;

std::unique_ptr<std::ostream> out;
Severity level;

void Message(Severity sev, std::string msg)
{
	STP stamp = std::chrono::system_clock::now();
	dlog.push_back({sev, msg, stamp});

	if (out && (sev <= level))
	{
		*out << stamp << sev << msg << std::endl << std::flush;
	}

#ifndef NDEBUG
	if (sev==sError)
		throw dlog.back();
#endif

}

std::vector<std::string> Tail(Severity s, int n, bool new_on_top)
{
	if (n <= 0) return {};

	std::vector<std::string> out;

	auto i = dlog.rbegin();
	auto e = dlog.rend();

	while (i != e)
	{
		if (i->sev <= s) {
			out.push_back(i->msg);
			--n;
			if (!n) break;
		}
		++i;
	}

	if (!new_on_top)
		std::reverse(out.begin(), out.end());

	return out;
}

void setFile(std::string fn, Severity s)
{
	out = std::make_unique<std::ofstream>(fn);
	level = s;
}

}



