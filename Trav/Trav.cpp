// Trav.cpp : Defines the initialization routines for the DLL.
//

#include "stdafx.h"
#include "resource.h"
#include "..\comResource.h"
#include "trav.h"
#include "travframe.h"
#include <afxdllx.h>
#include "..\TopographicxGIS.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif
// TravView.cpp : implementation file
//


static AFX_EXTENSION_MODULE TravDLL = { NULL, NULL };

extern "C" int APIENTRY
DllMain(HINSTANCE hInstance, DWORD dwReason, LPVOID lpReserved)
{
	// Remove this if you use lpReserved
	UNREFERENCED_PARAMETER(lpReserved);

	if (dwReason == DLL_PROCESS_ATTACH)
	{
		TRACE0("TRAV.DLL Initializing!\n");
		
		// Extension DLL one-time initialization
		if (!AfxInitExtensionModule(TravDLL, hInstance))
			return 0;

	}
	else if (dwReason == DLL_PROCESS_DETACH)
	{
		TRACE0("TRAV.DLL Terminating!\n");
		// Terminate the library before destructors are called
		AfxTermExtensionModule(TravDLL);
	}
	return 1;   // ok
}

// exported dll initialization is run in context of running application
extern "C" void WINAPI InitTravDll()
{
		// Insert this DLL into the resource chain
		new CDynLinkLibrary(TravDLL);
// initialize dlls
	InitTpms();// tpms.dll
	CTopoGraphicxGISApp* pApp = (CTopoGraphicxGISApp*)AfxGetApp();
	ASSERT(pApp != NULL);
	CMultiDocTemplate* pDocTemplate;
	pDocTemplate = new CMultiDocTemplate(IDR_TRAVTYPE,
		RUNTIME_CLASS(CTravDoc),
		RUNTIME_CLASS(CTravFrame),// for MDI child windows
		RUNTIME_CLASS(CTravView));
//	pDocTemplate->SetContainerInfo(IDR_TOPOTYPE_CNTR_IP);
	pApp->AddDocTemplate(pDocTemplate);
//	theApp.m_Doc_DetailsIDs.Add((WORD)IDS_TRAV_DTL);
//	theApp.m_Doc_IconIDs.Add((WORD)IDR_TRAVTYPE);
//	theApp.m_Doc_TypeIDs.Add((WORD)IDR_TRAVTYPE);
}

