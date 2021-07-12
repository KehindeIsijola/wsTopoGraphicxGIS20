#include "stdafx.h"
#include "Resource.h"
#include "..\TopoGraphicxGIS.h"
#include "..\Tpms\Tpms.h"
#include "Report.h"
#include "Repframe.h"
#include "ipframe.h"
#include <afxdllx.h>

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


static AFX_EXTENSION_MODULE ReportDLL = { NULL, NULL };

static const CLSID BASED_CODE clsid =
{ 0x73FDDC80L, 0xAEA9, 0x101A, { 0x98, 0xA7, 0x00, 0xAA, 0x00, 0x37, 0x49, 0x59} };

extern "C" int APIENTRY
DllMain(HINSTANCE hInstance, DWORD dwReason, LPVOID lpReserved)
{
	// Remove this if you use lpReserved
	UNREFERENCED_PARAMETER(lpReserved);

	if (dwReason == DLL_PROCESS_ATTACH)
	{
		TRACE0("Report.DLL Initializing!\n");
		
		// Extension DLL one-time initialization
		if (!AfxInitExtensionModule(ReportDLL, hInstance))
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

		new CDynLinkLibrary(ReportDLL);
	}
	else if (dwReason == DLL_PROCESS_DETACH)
	{
		TRACE0("Report.DLL Terminating!\n");
		// Terminate the library before destructors are called

		AfxTermExtensionModule(ReportDLL);
	}
	return 1;   // ok
}
// exported dll initialization is run in context of running application
extern "C" AFX_EXT_API void WINAPI InitReportDll()
{
		// Insert this DLL into the resource chain
		new CDynLinkLibrary(ReportDLL);
// initialize dlls
	InitTpms();// tpms.dll
// initialization that must be done before splash dialog is shown
// register the document template provided to the app
	CTopoGraphicxGISApp* pApp = (CTopoGraphicxGISApp*)AfxGetApp();
	ASSERT(pApp != NULL);
//	COleTemplateServer m_server;

	CMultiDocTemplate* pDocTemplate;
	pDocTemplate = new CMultiDocTemplate(IDR_REPORTTYPE,
		RUNTIME_CLASS(CRepDoc),
		RUNTIME_CLASS(CRepFrame),// for MDI child windows
		RUNTIME_CLASS(CRepView));
	pDocTemplate->SetContainerInfo(IDR_CNTR_REPORTTYPE_IP);
	// connect the server to the document template
//	pDocTemplate->SetServerInfo(
//		IDR_REPORTTYPE_EMBEDDED, IDR_REPORTTYPE_INPLACE,
//		RUNTIME_CLASS(CInPlaceFrame));
//	m_server.ConnectTemplate(clsid, pDocTemplate, TRUE);

	pApp->AddDocTemplate(pDocTemplate);
//	pApp->m_Doc_DetailsIDs.Add((WORD)(IDS_WRITER_DTL));
//	pApp->m_Doc_IconIDs.Add((WORD)IDR_REPORTTYPE);
//	pApp->m_Doc_TypeIDs.Add((WORD)IDR_REPORTTYPE);


}
