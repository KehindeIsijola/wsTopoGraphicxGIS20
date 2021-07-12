#pragma once

#include "pch.h"
#include "framework.h"
#include "MapPrintDoc.h"

#ifdef PRINTLOUT_IMPL
#define CLASS_DECL_TPMS __declspec(dllexport)
#else
#define CLASS_DECL_TPMS __declspec(dllimport)
#endif

	// initialise the DLL
	// matrix operations - pointer type
extern "C" AFX_EXT_API void WINAPI InitPrintLayoutDll();
