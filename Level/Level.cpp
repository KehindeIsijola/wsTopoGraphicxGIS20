// Level.cpp : Defines the initialization routines for the DLL.
//

#include "stdafx.h"
#include "..\TpSymbols.h"
#include "..\tpms\tpms.h"
#include "..\TopoGraphicxGIS.h"
#include "resource.h"
#include "level.h"
#include "LevelFrame.h"
#include <afxdllx.h>
#include <cmath>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


static AFX_EXTENSION_MODULE LevelDLL = { NULL, NULL };

extern "C" int APIENTRY
DllMain(HINSTANCE hInstance, DWORD dwReason, LPVOID lpReserved)
{
	// Remove this if you use lpReserved
	UNREFERENCED_PARAMETER(lpReserved);

	if (dwReason == DLL_PROCESS_ATTACH)
	{
		TRACE0("LEVEL.DLL Initializing!\n");
		
		// Extension DLL one-time initialization
		if (!AfxInitExtensionModule(LevelDLL, hInstance))
			return 0;
	}
	else if (dwReason == DLL_PROCESS_DETACH)
	{
		TRACE0("LEVEL.DLL Terminating!\n");
		// Terminate the library before destructors are called
		AfxTermExtensionModule(LevelDLL);
	}
	return 1;   // ok
}

// exported dll initialization is run in context of running application
extern "C" void WINAPI InitLevelDll()
{
		// Insert this DLL into the resource chain
		new CDynLinkLibrary(LevelDLL);
// initialize dlls
	InitTpms();// tpms.dll
// register the document template provided to the app
	CTopoGraphicxGISApp* pApp = (CTopoGraphicxGISApp*)AfxGetApp();
	ASSERT(pApp != NULL);

	CMultiDocTemplate* pDocTemplate;
	pDocTemplate = new CMultiDocTemplate(IDR_LEVELTYPE,
		RUNTIME_CLASS(CLevelDoc),
		RUNTIME_CLASS(CLevelFrame),// for MDI child windows
		RUNTIME_CLASS(CLevelView));
	pApp->AddDocTemplate(pDocTemplate);
//	theApp.m_Doc_DetailsIDs.Add((WORD)IDS_LEVEL_DTL);
//	theApp.m_Doc_IconIDs.Add((WORD)IDR_LEVELTYPE);
//	theApp.m_Doc_TypeIDs.Add((WORD)IDR_LEVELTYPE);
}