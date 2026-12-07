/*
	$Header: /Client/LUA_Init.cpp 6     04-04-07 10:27a Jeddli $
*/
#include "StdAfx.h"
#include "Event/Quest_FUNC.h"
#include "Game_FUNC.h"
//-------------------------------------------------------------------------------------------------

#include "Game_FUNC_DEF.inc"
#include "Event/Quest_FUNC_DEF.inc"

// Global
void GF_Init(lua_State* L) {
#include "Game_FUNC_REG.inc"
}

// Quest
void QF_Init(lua_State* L) {
#include "Game_FUNC_REG.inc"
#include "Event/Quest_FUNC_REG.inc"

#include "Event/Quest_VARS.inc"
}

//-------------------------------------------------------------------------------------------------
