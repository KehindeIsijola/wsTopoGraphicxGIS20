// Fees.cpp : Defines the initialization routines for the DLL.
//

#include "stdafx.h"
#include "..\TpSymbols.h"
#include "..\tpms\tpms.h"
#include "../TopoGraphicxGIS.h"
#include "resource.h"
#include "fees.h"
#include "feesframe.h"
#include <afxdllx.h>
#include <cmath>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


static AFX_EXTENSION_MODULE FeesDLL = { NULL, NULL };

extern "C" int APIENTRY
DllMain(HINSTANCE hInstance, DWORD dwReason, LPVOID lpReserved)
{
	// Remove this if you use lpReserved
	UNREFERENCED_PARAMETER(lpReserved);

	if (dwReason == DLL_PROCESS_ATTACH)
	{
		TRACE0("FEES.DLL Initializing!\n");
		
		// Extension DLL one-time initialization
		if (!AfxInitExtensionModule(FeesDLL, hInstance))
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

		new CDynLinkLibrary(FeesDLL);
	}
	else if (dwReason == DLL_PROCESS_DETACH)
	{
		TRACE0("FEES.DLL Terminating!\n");
		// Terminate the library before destructors are called
		AfxTermExtensionModule(FeesDLL);
	}
	return 1;   // ok
}

// exported dll initialization is run in context of running application
extern "C" AFX_EXT_API void WINAPI InitFeesDll()
{
		// Insert this DLL into the resource chain
		new CDynLinkLibrary(FeesDLL);
// register the document template provided to the app
	CTopoGraphicxGISApp* pApp = (CTopoGraphicxGISApp*)AfxGetApp();
	ASSERT(pApp != NULL);

	CMultiDocTemplate* pDocTemplate;
	pDocTemplate = new CMultiDocTemplate(IDR_FEESTYPE,
		RUNTIME_CLASS(CFeesDoc),
		RUNTIME_CLASS(CFeesFrame),// for MDI child windows
		RUNTIME_CLASS(CFeesView));
	pApp->AddDocTemplate(pDocTemplate);
//	theApp.m_Doc_DetailsIDs.Add((WORD)(IDS_FEES_DTL));
//	theApp.m_Doc_IconIDs.Add((WORD)IDR_FEESTYPE);
//	theApp.m_Doc_TypeIDs.Add((WORD)IDR_FEESTYPE);
}