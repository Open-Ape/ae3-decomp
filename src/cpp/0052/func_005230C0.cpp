// func_005230C0: WorldInfoParser::~WorldInfoParser(), the destructor of the class whose virtual table is at 0x006AFA60.
#include "common.h"

/* As in world_info.h, but the destructor is not inline, so that this file makes a copy of it. */
#pragma interface
struct B_0036C308 { virtual ~B_0036C308(); };
struct WorldInfoParser : B_0036C308 { virtual ~WorldInfoParser(); };
WorldInfoParser::~WorldInfoParser() {}
