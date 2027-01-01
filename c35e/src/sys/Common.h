
#pragma once

#include "pch.hpp"

using namespace std::literals;

namespace C35
{

	struct RNG
	{
		int Get(int); // half open range
	private:
		std::mt19937 engine{std::random_device{}()};
	};

	inline const int SZ = 60;
	inline const int YSZ = 47;
	inline int WW;
	inline int HH;
	inline const int MRG = 60;

	//extern float offs_x, offs_y;

	typedef std::vector<std::string> StrVec;
	//typedef std::vector<int> IdList;

	// non owning pointer
	template<typename T>
	using NOP = T*;

	// non owning pointer to const
	template<typename T>
	using NOPC = T const*;

	C35::StrVec split(const std::string& s, char delim);

	struct Pos { int x, y; Pos() : x(0), y(0) {} Pos(int x, int y) : x(x), y(y) {} };

	inline bool operator == (Pos p1, Pos p2) { return (p1.x==p2.x) && (p1.y==p2.y); }
	inline bool operator != (Pos p1, Pos p2) { return (p1.x!=p2.x) || (p1.y!=p2.y); }

	enum Dir6 : int { d6_beg=0, d6_upright=d6_beg, d6_right, d6_downright, d6_downleft, d6_left, d6_upleft, d6_end };

	inline Dir6 other(Dir6 d) { return (Dir6) ( (d+3) % 6 );  }

	const short Degree[d6_end] { 60, 0, 300, 240, 180, 120 };

	inline Dir6 operator++(Dir6& d) { return d = (Dir6)((int)d + 1); }
	inline Dir6 operator--(Dir6& d) { return d = (Dir6)((int)d - 1);}

	inline Dir6 CW  (Dir6 d) { return (Dir6)(((int)d + 1) % 6); }
	inline Dir6 CCW (Dir6 d) { return (Dir6)(((int)d + 5) % 6); }

	struct Hexagon;
	struct HexCore;

	//struct Player;
	//struct Unit;
	//struct City;

	typedef unsigned char UC;

	typedef unsigned int uint;

}



