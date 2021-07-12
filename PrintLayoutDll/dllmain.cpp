// dllmain.cpp : Defines the initialization routines for the DLL.
//

#include "pch.h"
#include "framework.h"

#include <afxdllx.h>
#include "..\TopoGraphicxGIS.h"
#include "resource.h"       // main symbols
#include "MapPrintView.h"
#include "MapPrintDoc.h"
#include "MapPrintFrame.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

static AFX_EXTENSION_MODULE PrintLayoutDll = { false, nullptr };

extern "C" int APIENTRY
DllMain(HINSTANCE hInstance, DWORD dwReason, LPVOID lpReserved)
{
	// Remove this if you use lpReserved
	UNREFERENCED_PARAMETER(lpReserved);

	if (dwReason == DLL_PROCESS_ATTACH)
	{
		TRACE0("PrintLayoutDll.DLL Initializing!\n");

		// Extension DLL one-time initialization
		if (!AfxInitExtensionModule(PrintLayoutDll, hInstance))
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

		//new CDynLinkLibrary(PrintLayoutDll);
	}
	else if (dwReason == DLL_PROCESS_DETACH)
	{
		TRACE0("PrintLayoutDll.DLL Terminating!\n");

		// Terminate the library before destructors are called
		AfxTermExtensionModule(PrintLayoutDll);
	}
	return 1;   // ok
}


// Exported DLL initialization is run in context of running application

extern "C" AFX_EXT_API  void WINAPI InitPrintLayoutDll()
{
	// Insert this DLL into the resource chain
	new CDynLinkLibrary(PrintLayoutDll);

	// register the document template provided to the app
	CTopoGraphicxGISApp* pApp = (CTopoGraphicxGISApp*)AfxGetApp();

	ASSERT(pApp != NULL);
	CMultiDocTemplate* pDocTemplate;
	pDocTemplate = new CMultiDocTemplate(IDR_PRINT_FRAME,
		RUNTIME_CLASS(CMapPrintDoc),
		RUNTIME_CLASS(CMapPrintFrame),// for MDI child windows
		RUNTIME_CLASS(CMapPrintView));
/*	
    pApp->AddDocTemplate(pDocTemplate);
	pApp->m_pLoutTemplate = pDocTemplate;
	pApp->m_Doc_DetailsIDs.Add((WORD)(IDS_3DCONTOURTYPE_DTL));
	pApp->m_Doc_IconIDs.Add((WORD)IDR_3DCONTOURTYPE);
	pApp->m_Doc_TypeIDs.Add((WORD)IDR_3DCONTOURTYPE);
*/
}
