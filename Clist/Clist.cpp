// Clist.cpp : Defines the initialization routines for the DLL.
//

#include "stdafx.h"
#include "..\TopoGraphicxGIS.h"
#include "..\TpSymbols.h"
#include "..\tpms\tpms.h"
#include "resource.h"
#include "clist.h"
#include "listframe.h"
#include <afxdllx.h>
#include <cmath>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


static AFX_EXTENSION_MODULE ClistDLL = { NULL, NULL };

extern "C" int APIENTRY
DllMain(HINSTANCE hInstance, DWORD dwReason, LPVOID lpReserved)
{
	// Remove this if you use lpReserved
	UNREFERENCED_PARAMETER(lpReserved);

	if (dwReason == DLL_PROCESS_ATTACH)
	{
		TRACE0("CLIST.DLL Initializing!\n");
		
		// Extension DLL one-time initialization
		if (!AfxInitExtensionModule(ClistDLL, hInstance))
			return 0;
	}
	else if (dwReason == DLL_PROCESS_DETACH)
	{
		TRACE0("CLIST.DLL Terminating!\n");
		// Terminate the library before destructors are called
		AfxTermExtensionModule(ClistDLL);
	}
	return 1;   // ok
}

// exported dll initialization is run in context of running application
extern "C" AFX_EXT_API void WINAPI InitClistDll()
{
		// Insert this DLL into the resource chain
		new CDynLinkLibrary(ClistDLL);
// initialize dlls
	InitTpms();// tpms.dll
// register the document template provided to the app
	CTopoGraphicxGISApp* pApp = (CTopoGraphicxGISApp*)AfxGetApp();
	ASSERT(pApp != NULL);

	CMultiDocTemplate* pDocTemplate;
	pDocTemplate = new CMultiDocTemplate(IDR_LISTTYPE,
		RUNTIME_CLASS(CListDoc),
		RUNTIME_CLASS(CListFrame),// for MDI child windows
		RUNTIME_CLASS(CListViews));
	pApp->AddDocTemplate(pDocTemplate);
}

