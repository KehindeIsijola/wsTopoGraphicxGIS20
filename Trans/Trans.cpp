// Trans.cpp : Defines the initialization routines for the DLL.
//

#include "stdafx.h"
#include "..\TopoGraphicxGIS.h"
#include "..\TpSymbols.h"
#include "..\tpms\tpms.h"
#include "resource.h"
#include "trans.h"
#include "transframe.h"
#include <afxdllx.h>
#include <cmath>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

HINSTANCE m_hInstance;
int m_thisInstance;
CTransDoc* transdoc = NULL;

static AFX_EXTENSION_MODULE TransDLL = { NULL, NULL };

extern "C" int APIENTRY
DllMain(HINSTANCE hInstance, DWORD dwReason, LPVOID lpReserved)
{
	// Remove this if you use lpReserved
	UNREFERENCED_PARAMETER(lpReserved);
	m_hInstance = hInstance;

	if (dwReason == DLL_PROCESS_ATTACH)
	{
		TRACE0("TRANS.DLL Initializing!\n");
		
		// Extension DLL one-time initialization
		if (!AfxInitExtensionModule(TransDLL, hInstance))
			return 0;

	}
	else if (dwReason == DLL_PROCESS_DETACH)
	{
		TRACE0("TRANS.DLL Terminating!\n");
		// Terminate the library before destructors are called
		AfxTermExtensionModule(TransDLL);
	}
	return 1;   // ok
}

// exported dll initialization is run in context of running application
extern "C" void WINAPI InitTransDll()
{
		// Insert this DLL into the resource chain
		new CDynLinkLibrary(TransDLL);
// initialize dlls
	InitTpms();// tpms.dll
//	InitOutFrame();// splitframe
// register the document template provided to the app
	CTopoGraphicxGISApp* pApp = (CTopoGraphicxGISApp*)AfxGetApp();
	ASSERT(pApp != NULL);

	CMultiDocTemplate* pDocTemplate;
	pDocTemplate = new CMultiDocTemplate(IDR_TRANSTYPE,
		RUNTIME_CLASS(CTransDoc),
		RUNTIME_CLASS(CTransFrame),// for MDI child windows
		RUNTIME_CLASS(CTransView));

	pApp->AddDocTemplate(pDocTemplate);
}
extern "C" void WINAPI UnloadTransDll()
{
	AfxTermExtensionModule(TransDLL);
	AfxFreeLibrary(m_hInstance);

}
