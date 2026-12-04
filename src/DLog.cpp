
#include "DLog.h"

#include <chrono>
#include <fstream>
#include <memory>
#include <utility>

namespace C35::Log
{

struct Msg
{
	Severity sev;
	std::string msg;
	std::chrono::time_point<std::chrono::system_clock> stamp;
};

std::vector<Msg> dlog;

std::unique_ptr<std::ostream> out;
Severity level;

void Message(Severity sev, std::string msg)
{
	std::chrono::time_point<std::chrono::system_clock> stamp = std::chrono::system_clock::now();
	dlog.emplace_back(sev, msg, stamp);

	if (out && sev <= level)
	{
		*out << msg << std::endl << std::flush;
	}
}

std::vector<std::string> Tail(Severity s, int n)
{
	std::vector<std::string> out;

	for (auto&& m : dlog)
	{
		if (m.sev <= s)
			out.push_back(m.msg);
	}
	if (std::ssize(out) > n)
		out.erase(out.begin()+n, out.end());

	return std::move(out);
}

void setFile(std::string fn, Severity s)
{
	out = std::make_unique<std::ofstream>(fn);
	level = s;
}

}



