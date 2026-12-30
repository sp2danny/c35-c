#pragma once
#include "Common.h"
#include "Repository.h"
namespace C35 {
struct Unit;

struct UnitAction
{
	enum { none, movedirect, move, attack, sentry, sleeping, working } action;
	Ref<Unit> unit;
	Pos target;
	Dir6 facing;
};

}
