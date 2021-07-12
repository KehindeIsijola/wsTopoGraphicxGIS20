// dllmain.cpp : Implementation of DllMain.

#include "stdafx.h"
#include "resource.h"
#include "TopoGraphicxGISHandlers_i.h"
#include "dllmain.h"
#include "xdlldata.h"

CTopoGraphicxGISHandlersModule _AtlModule;

class CTopoGraphicxGISHandlersApp : public CWinApp
{
public:

// Overrides
	virtual BOOL InitInstance();
	virtual int ExitInstance();

	DECLARE_MESSAGE_MAP()
};

BEGIN_MESSAGE_MAP(CTopoGraphicxGISHandlersApp, CWinApp)
END_MESSAGE_MAP()

CTopoGraphicxGISHandlersApp theApp;

BOOL CTopoGraphicxGISHandlersApp::InitInstance()
{
	if (!PrxDllMain(m_hInstance, DLL_PROCESS_ATTACH, NULL))
		return FALSE;
	return CWinApp::InitInstance();
}

int CTopoGraphicxGISHandlersApp::ExitInstance()
{
	return CWinApp::ExitInstance();
}
