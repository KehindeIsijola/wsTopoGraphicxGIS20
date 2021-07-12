// dllmain.cpp : Implementation of DllMain.

#include "pch.h"
#include "framework.h"
#include "resource.h"
#include "PrintLayoutHandlers_i.h"
#include "dllmain.h"
#include "xdlldata.h"

CPrintLayoutHandlersModule _AtlModule;

class CPrintLayoutHandlersApp : public CWinApp
{
public:

// Overrides
	virtual BOOL InitInstance();
	virtual int ExitInstance();

	DECLARE_MESSAGE_MAP()
};

BEGIN_MESSAGE_MAP(CPrintLayoutHandlersApp, CWinApp)
END_MESSAGE_MAP()

CPrintLayoutHandlersApp theApp;

BOOL CPrintLayoutHandlersApp::InitInstance()
{
	if (!PrxDllMain(m_hInstance, DLL_PROCESS_ATTACH, nullptr))
		return FALSE;
	return CWinApp::InitInstance();
}

int CPrintLayoutHandlersApp::ExitInstance()
{
	return CWinApp::ExitInstance();
}
