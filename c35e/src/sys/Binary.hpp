
#pragma once

#include "pch.hpp"

template<typename T>
void ReadBinary(std::istream& istr, T& val)
{ istr.read((char*)&val, sizeof(val)); }

template<typename T>
void WriteBinary(std::ostream& ostr, const T& val)
{ ostr.write((char*)&val, sizeof(val)); }

