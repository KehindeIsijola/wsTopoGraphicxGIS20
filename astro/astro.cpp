// astro.cpp : Defines the initialization routines for the DLL.
//

#include "stdafx.h"
#include "..\TopographicxGIS.h"
#include "..\TpSymbols.h"
#include "..\tpms\tpms.h"
#include "resource.h"
#include "astro.h"
#include "astroframe.h"
#include <afxdllx.h>
#include <cmath>

class CTopoGraphicxGISApp;

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


static AFX_EXTENSION_MODULE AstroDLL = { NULL, NULL };

extern "C" int APIENTRY
DllMain(HINSTANCE hInstance, DWORD dwReason, LPVOID lpReserved)
{
	// Remove this if you use lpReserved
	UNREFERENCED_PARAMETER(lpReserved);

	if (dwReason == DLL_PROCESS_ATTACH)
	{
		TRACE0("ASTRO.DLL Initializing!\n");
		
		// Extension DLL one-time initialization
		if (!AfxInitExtensionModule(AstroDLL, hInstance))
			return 0;

	}
	else if (dwReason == DLL_PROCESS_DETACH)
	{
		TRACE0("ASTRO.DLL Terminating!\n");
		// Terminate the library before destructors are called
		AfxTermExtensionModule(AstroDLL);
	}
	return 1;   // ok
}

// exported dll initialization is run in context of running application
extern "C" AFX_EXT_API void WINAPI InitAstroDll()
{
		// Insert this DLL into the resource chain
		new CDynLinkLibrary(AstroDLL);
// initialize dlls
	InitTpms();// tpms.dll
// register the document template provided to the app
	CTopoGraphicxGISApp* pApp = (CTopoGraphicxGISApp*)AfxGetApp();
	ASSERT(pApp != NULL);

	CMultiDocTemplate* pDocTemplate;
	pDocTemplate = new CMultiDocTemplate(IDR_ASTROTYPE,
		RUNTIME_CLASS(CAstroDoc),
		RUNTIME_CLASS(CAstroFrame),// for MDI child windows
		RUNTIME_CLASS(CAstroView));
	pApp->AddDocTemplate(pDocTemplate);
//	theApp.m_Doc_DetailsIDs.Add((WORD)(IDS_ASTRO_DTL));
//	theApp.m_Doc_IconIDs.Add((WORD)IDR_ASTROTYPE);
//	theApp.m_Doc_TypeIDs.Add((WORD)IDR_ASTROTYPE);

}