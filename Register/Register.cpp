// Register.cpp : Defines the initialization routines for the DLL.
//

#include "stdafx.h"
#include "resource.h"
#include "..\topographicxGIS.h"
#include "..\tpms\tpms.h"
#include "regframe.h"
#include "Register.h"
#include <afxdllx.h>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


static AFX_EXTENSION_MODULE RegisterDLL = { NULL, NULL };

extern "C" int APIENTRY
DllMain(HINSTANCE hInstance, DWORD dwReason, LPVOID lpReserved)
{
	// Remove this if you use lpReserved
	UNREFERENCED_PARAMETER(lpReserved);

	if (dwReason == DLL_PROCESS_ATTACH)
	{
		TRACE0("REGISTER.DLL Initializing!\n");
		
		// Extension DLL one-time initialization
		if (!AfxInitExtensionModule(RegisterDLL, hInstance))
			return 0;

		// Insert this DLL into the resource chain
		// NOTE: If this Extension DLL is being implicitly linked to by
		//  an MFC Regular DLL (such as an ActiveX Control)
		//  instead of an MFC application, then you will want to
		//  remove this line from DllMain and put it in a separate
		//  function exported from this Extension DLL.  The Regular DLL
		//  that uses this Extension DLL should then explicitly call that
		//  function to initialize this Extension DLL.  Otherwise,
		//  the CDynLinkLibrary object will not be attached to the
		//  Regular DLL's resource chain, and serious problems will
		//  result.

		new CDynLinkLibrary(RegisterDLL);
	}
	else if (dwReason == DLL_PROCESS_DETACH)
	{
		TRACE0("REGISTER.DLL Terminating!\n");
		// Terminate the library before destructors are called
		AfxTermExtensionModule(RegisterDLL);
	}
	return 1;   // ok
}

// exported dll initialization is run in context of running application
extern "C" /*AFX_EXT_API*/ void WINAPI InitRegisterDll()
{
// Insert this DLL into the resource chain
	new CDynLinkLibrary(RegisterDLL);
// initialize dlls
	InitTpms();// tpms.dll
// register the document template provided to the app
	CTopoGraphicxGISApp* pApp = (CTopoGraphicxGISApp*)AfxGetApp();
	ASSERT(pApp != NULL);

	CMultiDocTemplate* pDocTemplate;
	pDocTemplate = new CMultiDocTemplate(IDR_REGISTERTYPE,
		RUNTIME_CLASS(CRegisterDoc),
		RUNTIME_CLASS(CRegFrame),// for MDI child windows
		RUNTIME_CLASS(CRegisterView));
	pApp->AddDocTemplate(pDocTemplate);
	pApp->m_Doc_DetailsIDs.Add((WORD)(IDS_REGISTER_DTL));
	pApp->m_Doc_IconIDs.Add((WORD)IDR_REGISTERTYPE);
	pApp->m_Doc_TypeIDs.Add((WORD)IDR_REGISTERTYPE);

}
