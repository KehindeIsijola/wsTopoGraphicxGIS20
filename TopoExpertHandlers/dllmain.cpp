// dllmain.cpp : Implementation of DllMain.

#include "stdafx.h"
#include "resource.h"
#include "TopoExpertHandlers_i.h"
#include "dllmain.h"
#include "xdlldata.h"

CTopoExpertHandlersModule _AtlModule;

class CTopoExpertHandlersApp : public CWinApp
{
public:

// Overrides
	virtual BOOL InitInstance();
	virtual int ExitInstance();

	DECLARE_MESSAGE_MAP()
};

BEGIN_MESSAGE_MAP(CTopoExpertHandlersApp, CWinApp)
END_MESSAGE_MAP()

CTopoExpertHandlersApp theApp;

BOOL CTopoExpertHandlersApp::InitInstance()
{
	if (!PrxDllMain(m_hInstance, DLL_PROCESS_ATTACH, NULL))
		return FALSE;
	return CWinApp::InitInstance();
}

int CTopoExpertHandlersApp::ExitInstance()
{
	return CWinApp::ExitInstance();
}
