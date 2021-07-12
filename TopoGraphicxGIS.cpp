

    // TopoGraphicxGIS.cpp : Defines the class behaviors for the application.
//

#include "stdafx.h"
#include "IpFrame.h"
#include "TopoPadview.h"
#include "TopoPaddoc.h"
#include "TopoPadframe.h"
#include "PrintLayoutDll/dllmain.h"
#include "TopoGraphicxGIS.h"
#include "OptionDlg.h"
#include "3DContourView.h"
#include "ContourDoc.h"
#include "ContourView.h"
#include "ContourConrecDoc.h"
#include "ContourConrecView.h"
#include "MainFrm.h"
#include "ChildFrm.h"
#include "TopoFrm.h"
#include "tpms/tpms.h"//for tpms.dll
#include "astroframe.h"
#include "astrodoc.h"
#include "astroview.h"
#include "feesframe.h"
#include "feesdoc.h"
#include "feesview.h"
#include "TipDlg.h"
#include "filenewd.h"
#include "ProductValidation.h"
#include "tpms/download.h"
#include "atltime.h"
#include <UrlMon.h>
#include <locale.h>
#include "UserDefines.h"
#include "TopoGraphicxGISDoc.h"
#include "TopoGraphicxGISView.h"
#include "MyPropertySheet.h"
#include "listdoc.h"
#include "listviews.h"
#include "listframe.h"
#include "homeieDoc.h"
#include "homeieVw.h"
#include "ChildHomeFrm.h"
#include "LevelDoc.h"
#include "LevelView.h"
#include "LevelFrame.h"
#include "LevelTypes.h"
#include "MapData.h"

using namespace System;
using namespace System::Data;
using namespace System::Collections;
using namespace kicDxfDoc;
using namespace std;
using namespace System::Windows::Forms;
using namespace System::Drawing;
using namespace System::Text;
using namespace System::Runtime::InteropServices;
using namespace System::Collections::Generic;
using namespace System::Reflection;
using namespace System::IO;
using namespace System::IO::Compression;

        // Maps letters to numbers.
      //  private int[] boolType = {0, 1};

    const int ColumnBase = 26;
    const int DigitMax = 7; // ceil(log26(Int32.Max))
    CString ThouLetters[] = { _T(""), _T("M"), _T("MM"), _T("MMM") };
    CString HundLetters[] = { _T(""), _T("C"), _T("CC"), _T("CCC"), _T("CD"), _T("D"), _T("DC"), _T("DCC"), _T("DCCC"), _T("CM") };
    CString TensLetters[] = { _T(""), _T("X"), _T("XX"), _T("XXX"), _T("XL"), _T("L"), _T("LX"), _T("LXX"), _T("LXXX"), _T("XC") };
    CString OnesLetters[] = { _T(""), _T("I"), _T("II"), _T("III"), _T("IV"), _T("V"), _T("VI"), _T("VII"), _T("VIII"), _T("IX") };
    CString CapitalLetters(_T("ABCDEFGHIJKLMNOPQRSTUVWXYZ"));
    CString SmallLetters(_T("abcdefghijklmnopqrstuvwxyz"));



#pragma region RegData definitions
CString CRegData::DocFolder = _T("");
CString CRegData::WorkingFolder = _T("");
CString CRegData::WKT = _T("");
CString CRegData::EPSGRef = _T("");
CString CRegData::Ellipsoid = _T("");
CString CRegData::LtmName = _T("");
CString CRegData::UtmName = _T("");
BOOL CRegData::ProjectionAssigned = FALSE;
double CRegData::MeanRadius = 0.0;
double CRegData::MinorAxis = 0.0;
double CRegData::MajorAxis = 0.0;
double CRegData::Flattening = 0.0;
double CRegData::MeridianRadius = 0.0;
double CRegData::PrimeVerticalRadius = 0.0;
//general grid variables
//CString CRegData::GridName;
double CRegData::ScaleFactor = 0.0;
double CRegData::FalseEasting = 0.0;
double CRegData::FalseNorthing = 0.0;
double CRegData::CentralMeridian = 0.0;
	// projections
int CRegData::PlottingScale = 0;
int CRegData::UtmZone = 0;
double CRegData::UtmCentralMeridian = 0.0;
double CRegData::UtmFalseNorthing = 0.0;
double CRegData::UtmFalseEasting = 0.0;
double CRegData::UtmScaleFactor = 0.0;
double CRegData::LtmCentralMeridian = 0.0;
double CRegData::LtmFalseNorthing = 0.0;
double CRegData::LtmFalseEasting = 0.0;
double CRegData::LtmScaleFactor = 0.0;
PROPDATA prodata;// global instance of PRODATA struct for this file
int PROPDATA::Index = 0;
CString PROPDATA::subject = _T("Main App");
int nProperties = 10;
static const TCHAR szSection[] = _T("Tip");
static const TCHAR szIntTipsTimeInterval[] = _T("TipsTimeInterval");
CString url = _T("");
CString filename = _T("userfile.text");
#pragma endregion RegData definitions

#ifdef _DEBUG
#define new DEBUG_NEW
#endif
#pragma region Global Variables
static TCHAR BASED_CODE szAllUsers[] = _T("AllowedUsers");
static TCHAR BASED_CODE szUser[] = _T("User");
static TCHAR BASED_CODE szNoOfUsers[] = _T("NoOfUsers");

//
// User id to be accessed in binary which can be modified
CString AccessCode = _T("");
//DWORD nDocFolder = 0;
//DWORD nWorkingFolder = 0;
//DWORD nHelpFullPath = 0;
DWORD nCurrentView = 2;

#define MAX_USERBUFLEN 296
#define iColumns 296
#define User( n ) "User##n\0"
#pragma endregion

#pragma region mditaboptions
CMDITabOptions::CMDITabOptions()
{
	m_nMDITabsType = CMDITabOptions::MDITabsStandard;
	m_bTabsOnTop = TRUE;
	m_bActiveTabCloseButton = FALSE;
	m_nTabsStyle = CMFCTabCtrl::STYLE_3D_ONENOTE;
	m_bTabsAutoColor = TRUE;
	m_bMDITabsIcons = TRUE;
	m_bMDITabsDocMenu = TRUE;
	m_bDragMDITabs = TRUE;
	m_bMDITabsContextMenu = TRUE;
	m_nMDITabsBorderSize = 2;
	m_bDisableMDIChildRedraw = FALSE;
	m_bFlatFrame = TRUE;
	m_bCustomTooltips = TRUE;
	m_bOutputWindowPointsOnly = FALSE;
	m_bOutputWindowSort = FALSE;
	m_bUseInputPane = FALSE;
}

void CMDITabOptions::Load ()
{
	m_nMDITabsType =  (MDITabsType) theApp.GetInt (_T("ShowMDITabs"), TRUE);
	m_bTabsOnTop = theApp.GetInt (_T("TabsOnTop"), TRUE);
	m_bActiveTabCloseButton = theApp.GetInt (_T("ActiveTabCloseButton"), FALSE);
	m_nTabsStyle = (CMFCTabCtrl::Style) theApp.GetInt (_T("TabsStyle"), CMFCTabCtrl::STYLE_3D_ONENOTE);
	m_bTabsAutoColor = theApp.GetInt (_T("TabsAutoColor"), FALSE);
	m_bMDITabsIcons = theApp.GetInt (_T("MDITabsIcons"), TRUE);
	m_bMDITabsDocMenu = theApp.GetInt (_T("MDITabsDocMenu"), FALSE);
	m_bDragMDITabs = theApp.GetInt (_T("DragMDITabs"), TRUE);
	m_bMDITabsContextMenu = theApp.GetInt (_T("MDITabsContextMenu"), TRUE);
	m_nMDITabsBorderSize = theApp.GetInt (_T("MDITabsBorderSize"), TRUE);
	m_bDisableMDIChildRedraw = theApp.GetInt (_T("DisableMDIChildRedraw"), TRUE);
	m_bFlatFrame = theApp.GetInt (_T("FlatFrame"), TRUE);
	m_bCustomTooltips = theApp.GetInt (_T("CustomTooltips"), FALSE);
	m_bOutputWindowPointsOnly = theApp.GetInt (_T("OutputWindowPointsOnly"), FALSE);
	m_bOutputWindowSort = theApp.GetInt (_T("OutputWindowSort"), FALSE);
	m_bUseInputPane = theApp.GetInt(_T("UseInputPaneForDataEntry"), FALSE);
}

void CMDITabOptions::Save ()
{
	theApp.WriteInt (_T("ShowMDITabs"), m_nMDITabsType);
	theApp.WriteInt (_T("TabsOnTop"), m_bTabsOnTop);
	theApp.WriteInt (_T("ActiveTabCloseButton"), m_bActiveTabCloseButton);
	theApp.WriteInt (_T("TabsStyle"), m_nTabsStyle);
	theApp.WriteInt (_T("TabsAutoColor"), m_bTabsAutoColor);
	theApp.WriteInt (_T("MDITabsIcons"), m_bMDITabsIcons);
	theApp.WriteInt (_T("MDITabsDocMenu"), m_bMDITabsDocMenu);
	theApp.WriteInt (_T("DragMDITabs"), m_bDragMDITabs);
	theApp.WriteInt (_T("MDITabsContextMenu"), m_bMDITabsContextMenu);
	theApp.WriteInt (_T("MDITabsBorderSize"), m_nMDITabsBorderSize);
	theApp.WriteInt (_T("DisableMDIChildRedraw"), m_bDisableMDIChildRedraw);
	theApp.WriteInt (_T("FlatFrame"), m_bFlatFrame);
	theApp.WriteInt (_T("CustomTooltips"), m_bCustomTooltips);
	theApp.WriteInt (_T("OutputWindowPointsOnly"), m_bOutputWindowPointsOnly);
	theApp.WriteInt(_T("OutputWindowSort"), m_bOutputWindowSort);
	theApp.WriteInt(_T("UseInputPaneForDataEntry"), m_bUseInputPane);
}
#pragma endregion mditaboptions


#pragma region CTopoGraphicxGISApp

BEGIN_MESSAGE_MAP(CTopoGraphicxGISApp, CWinAppEx)
	ON_COMMAND(ID_APP_ABOUT, &CTopoGraphicxGISApp::OnAppAbout)
	ON_COMMAND(ID_INTEROPTION, &CTopoGraphicxGISApp::OnInteroption)
	// Standard file based document commands
	ON_COMMAND(ID_FILE_NEW, &CTopoGraphicxGISApp::OnFileNew)
//	ON_COMMAND(ID_FILE_OPEN, &CWinAppEx::OnFileOpen)
	ON_COMMAND(ID_FILE_OPEN, &CTopoGraphicxGISApp::OnFileOpen)
	ON_COMMAND(ID_FILE_PRINT_SETUP, &CWinAppEx::OnFilePrintSetup)
	// Standard print setup command
	ON_COMMAND(CG_IDS_TIPOFTHEDAY, &CTopoGraphicxGISApp::ShowTipOfTheDay)
	ON_COMMAND(ID_VIEW_STARTPAGE, &CTopoGraphicxGISApp::OnViewStartPage)
	ON_COMMAND(ID_HELP_TOPOGRAPHICXHELP, &CTopoGraphicxGISApp::OnHelpTopographicxhelp)
	ON_COMMAND(ID_DOC_COORDLISTING, &CTopoGraphicxGISApp::OnDocCoordlisting)
	ON_COMMAND(ID_DOC_DRAWING, &CTopoGraphicxGISApp::OnDocDrawing)
	ON_COMMAND(ID_DOC_REPORT, &CTopoGraphicxGISApp::OnDocReport)
	ON_COMMAND(ID_DOC_ASTRONOMY, &CTopoGraphicxGISApp::OnDocAstronomy)
	ON_COMMAND(ID_DOC_HEIGHTING, &CTopoGraphicxGISApp::OnDocHeighting)
	ON_COMMAND(ID_DOC_FEES, &CTopoGraphicxGISApp::OnDocFees)
	ON_COMMAND(ID_DOC_INTERNET, &CTopoGraphicxGISApp::OnDocInternet)
	ON_UPDATE_COMMAND_UI(ID_APP_SETTINGS, &CTopoGraphicxGISApp::OnUpdateOnAppSettings)
	ON_COMMAND(ID_APP_SETTINGS, &CTopoGraphicxGISApp::OnAppSettings)
	ON_COMMAND(ID_DOC_SURFACE, &CTopoGraphicxGISApp::OnDocSurface)
//	ON_COMMAND(ID_PROJECTION_SETPARAMETERS, &CTopoGraphicxGISApp::OnProjectionSetparameters)
//    ON_COMMAND(ID_DOC_PRINT, &CTopoGraphicxGISApp::OnDocPrint)
//	ON_UPDATE_COMMAND_UI(ID_DOC_PRINT, &CTopoGraphicxGISApp::OnUpdateDocPrint)
ON_UPDATE_COMMAND_UI(CG_IDS_TIPOFTHEDAY, &CTopoGraphicxGISApp::OnUpdateIdsTipoftheday)
END_MESSAGE_MAP()


// CTopoGraphicxGISApp construction

CTopoGraphicxGISApp::CTopoGraphicxGISApp() : 
	  m_nDiameter(0)
    , m_nInterpolater(1)
    , m_ViewType(2)
    , m_pDrawingView(nullptr)
    , m_bItsMapView(false)
	, m_db(NULL)
{

	_tsetlocale(LC_ALL, _T(""));
	EnableHtmlHelp();
	m_bShowTipOftheDay = FALSE;
//	m_pStartPage = NULL;
//	if (!CheckOpenPermission(m_AllowedUsers, m_AllowedUsers.GetSize() > 0))
//		exit(0);

	m_bHiColorIcons = false;
//	m_dwRestartManagerSupportFlags = AFX_RESTART_MANAGER_SUPPORT_ALL_ASPECTS;
	m_dwRestartManagerSupportFlags = AFX_RESTART_MANAGER_SUPPORT_RECOVERY_ASPECTS;
	m_nAutosaveInterval = 600000;//autosave at 10 minutes intervals

#ifdef _MANAGED
	// If the application is built using Common Language Runtime support (/clr):
	//     1) This additional setting is needed for Restart Manager support to work properly.
	//     2) In your project, you must add a reference to System.Windows.Forms in order to build.
	System::Windows::Forms::Application::SetUnhandledExceptionMode(System::Windows::Forms::UnhandledExceptionMode::ThrowException);
#endif
	// TODO: replace application ID string below with unique ID string; recommended
	// format for string is CompanyName.ProductName.SubProduct.VersionInformation
	SetAppID(_T("TopoGraphicxGIS.AppID.NoVersion"));

	// TODO: add construction code here,
	// Place all significant initialization in InitInstance
	m_urldownloading = NULL;
	m_desktopAlert = NULL;
	m_dlg = NULL;

}

// The one and only CTopoGraphicxGISApp object

 CTopoGraphicxGISApp theApp;
// This identifier was generated to be statistically unique for your app
// You may change it if you prefer to choose a specific identifier

// {6002ACD7-11CE-4D1F-B146-13AB8AF34144}
static const CLSID clsid =
{ 0x6002ACD7, 0x11CE, 0x4D1F, { 0xB1, 0x46, 0x13, 0xAB, 0x8A, 0xF3, 0x41, 0x44 } };

const GUID CDECL _tlid = { 0x180162B5, 0x6D68, 0x449D, { 0x9F, 0x22, 0x9A, 0x37, 0xC6, 0x8, 0x35, 0x26 } };
const WORD _wVerMajor = 1;
const WORD _wVerMinor = 0;


// CTopoGraphicxGISApp initialization

BOOL CTopoGraphicxGISApp::InitInstance()
{	// InitCommonControlsEx() is required on Windows XP if an application
// TODO: call AfxInitRichEdit2() to initialize richedit2 library.\n"    CreateMutex(NULL, FALSE, "_TopoGraphicxGISMutex");
	// manifest specifies use of ComCtl32.dll version 6 or later to enable
	// visual styles.  Otherwise, any window creation will fail.
	INITCOMMONCONTROLSEX InitCtrls;
	InitCtrls.dwSize = sizeof(InitCtrls);
	// Set this to include all the common control classes you want to use
	// in your application.
	InitCtrls.dwICC = ICC_WIN95_CLASSES;
	InitCommonControlsEx(&InitCtrls);

	CWinAppEx::InitInstance();
	if (!AfxSocketInit())
	{
		AfxMessageBox(IDP_SOCKETS_INIT_FAILED);
		return FALSE;
	}
    
    // Initialize OLE libraries
	if (!AfxOleInit())
	{
		AfxMessageBox(IDP_OLE_INIT_FAILED);
		return FALSE;
	}
    HRESULT hr = OleInitialize(NULL);
    if(hr == S_FALSE)
        {
        OleUninitialize();
        }
	AfxEnableControlContainer();
	EnableTaskbarInteraction();
	// Standard initialization
	// If you are not using these features and wish to reduce the size
	// of your final executable, you should remove from the following
	// the specific initialization routines you do not need
	// Change the registry key under which our settings are stored
	// TODO: You should modify this string to be something appropriate
	// such as the name of your company or organization
	SetRegistryKey(_T("Kehinde Isijola And Company"));
	LoadStdProfileSettings(16);  // Load standard INI file options (including MRU)

	SetRegistryBase (_T("Settings"));
	m_Options.Load ();

		// Initialize all Managers for usage. They are automatically constructed
	// if not yet present
	InitContextMenuManager();
	InitKeyboardManager();
	InitTooltipManager();

	EnableUserTools(ID_TOOLS_ENTRY, ID_USER_TOOL1, ID_USER_TOOL10, RUNTIME_CLASS(CUserTool), IDR_MENU_ARGS, IDR_MENU_DIRS);

	CMFCToolTipInfo ttParams;
	ttParams.m_bVislManagerTheme = TRUE;
	GetTooltipManager()->SetTooltipParams(AFX_TOOLTIP_TYPE_ALL,	RUNTIME_CLASS(CMFCToolTipCtrl), &ttParams);

#pragma region HelpFileReallocation
	//First free the string allocated by MFC at CWinApp startup.
	//The string is allocated before InitInstance is called.
	free((void*)m_pszHelpFilePath);
	CString ts = Environment::CurrentDirectory;
    m_docFolder = ts + _T("\\TopoDocuments\\");
	m_helpPath = ts + _T("\\HelpFiles\\TopoGraphicxGIS.chm");
	ts.Append(_T("\\HelpFiles\\"));
	m_pszHelpFilePath = _tcsdup(ts);
#pragma endregion
	LoadIcon(IDI_TOPOGRAPHICXGISTYPE);
#pragma region DocumentTemplates
// Initialise dlls and provide additional document templates
	InitTpms();

	// Register the application's document templates.  Document templates
	//  serve as the connection between documents, frame windows and views

	    m_pTopoTemplate = new CMultiDocTemplate(IDR_TOPOGRAPHICXGISTYPE,
		RUNTIME_CLASS(CTopoGraphicxGISDoc),
		RUNTIME_CLASS(CTopoFrame), // custom MDI child frame
		RUNTIME_CLASS(CTopoGraphicxGISView));

		if (!m_pTopoTemplate)
			return FALSE;
		m_pTopoTemplate->SetContainerInfo(IDR_TOPOTYPE_CNTR_IP);
		m_pTopoTemplate->SetServerInfo(IDR_TOPOTYPE_SRVR_EMB, IDR_TOPOTYPE_SRVR_IP,	RUNTIME_CLASS(CInPlaceFrame));
		AddDocTemplate(m_pTopoTemplate);

		m_Doc_DetailsIDs.SetSize(0);
		m_Doc_IconIDs.SetSize(0);
		m_Doc_TypeIDs.SetSize(0);
		m_Doc_Names.SetSize(0);
		m_Doc_DetailsIDs.Add((WORD)IDS_TOPOGRAPHICS_DTL);
		m_Doc_IconIDs.Add((WORD)IDI_TOPOGRAPHICXGISTYPE);
		m_Doc_TypeIDs.Add((WORD)IDR_TOPOGRAPHICXGISTYPE);
        
		// initialization that must be done before splash dialog is shown
		CTopoPadFrame::Initialize();

		// add doc template
		m_pPadDocTemplate = new CMultiDocTemplate(IDR_TEXTTYPE,
			RUNTIME_CLASS(CTopoPadDoc),
			RUNTIME_CLASS(CTopoPadFrame),
			RUNTIME_CLASS(CTopoPadView));
		m_pPadDocTemplate->SetServerInfo(IDR_TEXTTYPE_EMBEDDED, IDR_TEXTTYPE_INPLACE, RUNTIME_CLASS(CInPlaceFrame));
		AddDocTemplate(m_pPadDocTemplate);
		m_Doc_DetailsIDs.Add((WORD)IDS_WAFERTYPE_DTL);
		m_Doc_IconIDs.Add((WORD)IDI_WAFERTYPE);
		m_Doc_TypeIDs.Add((WORD)IDR_WAFERTYPE);


        m_pListTemplate = new CMultiDocTemplate(IDR_LISTTYPE,
		RUNTIME_CLASS(CListDoc),
		RUNTIME_CLASS(CChildFrame),// for MDI child windows
		RUNTIME_CLASS(CListViews));
		AddDocTemplate(m_pListTemplate);
		m_Doc_DetailsIDs.Add((WORD)(IDS_LIST_DTL));
		m_Doc_IconIDs.Add((WORD)IDR_LISTTYPE);
		m_Doc_TypeIDs.Add((WORD)IDR_LISTTYPE);


	m_pContourTemplate = new CMultiDocTemplate(IDR_CONTOURTYPE,
		RUNTIME_CLASS(CContourDoc),
		RUNTIME_CLASS(CChildFrame), // custom MDI child frame
		RUNTIME_CLASS(CContourView));
//	m_Doc_DetailsIDs.Add((WORD)(IDS_CONTOURTYPE_DTL));
//	m_Doc_IconIDs.Add((WORD)IDR_CONTOURTYPE);
//	m_Doc_TypeIDs.Add((WORD)IDR_CONTOURTYPE);

	m_pContourConrecTemplate = new CMultiDocTemplate(IDR_CONTOURTYPE,
		RUNTIME_CLASS(CContourConrecDoc),
		RUNTIME_CLASS(CChildFrame), // custom MDI child frame
		RUNTIME_CLASS(CContourConrecView));
	//	m_Doc_DetailsIDs.Add((WORD)(IDS_CONTOURTYPE_DTL));
	//	m_Doc_IconIDs.Add((WORD)IDR_CONTOURTYPE);
	//	m_Doc_TypeIDs.Add((WORD)IDR_CONTOURTYPE);

	m_p3DContourTemplate = new CMultiDocTemplate(IDR_3DCONTOURTYPE,
		RUNTIME_CLASS(C3DContourDoc),
		RUNTIME_CLASS(CChildFrame), // custom MDI child frame
		RUNTIME_CLASS(C3DContourView));
//	m_Doc_DetailsIDs.Add((WORD)(IDS_3DCONTOURTYPE_DTL));
//	m_Doc_IconIDs.Add((WORD)IDR_3DCONTOURTYPE);
//	m_Doc_TypeIDs.Add((WORD)IDR_3DCONTOURTYPE);


	m_pHomeieTemplate = new CMultiDocTemplate(IDR_HOMEIETYPE,
		RUNTIME_CLASS(CHomeieDoc),
		RUNTIME_CLASS(CChildHomeFrame), // custom MDI child frame
		RUNTIME_CLASS(CHomeieView));
  
	m_pLevelTemplate = new CMultiDocTemplate(IDR_LEVELTYPE,
		RUNTIME_CLASS(CLevelDoc),
		RUNTIME_CLASS(CLevelFrame),// for MDI child windows
		RUNTIME_CLASS(CLevelView));
		AddDocTemplate(m_pLevelTemplate);
		m_Doc_DetailsIDs.Add((WORD)(IDS_WRITER_DTL));
		m_Doc_IconIDs.Add((WORD)IDR_REPORTTYPE);
		m_Doc_TypeIDs.Add((WORD)IDR_REPORTTYPE);

		m_pAstroTemplate = new CMultiDocTemplate(IDR_ASTROTYPE,
		RUNTIME_CLASS(CAstroDoc),
		RUNTIME_CLASS(CAstroFrame),// for MDI child windows
		RUNTIME_CLASS(CAstroView));
		AddDocTemplate(m_pAstroTemplate);
		m_Doc_DetailsIDs.Add((WORD)(IDS_ASTRO_DTL));
		m_Doc_IconIDs.Add((WORD)IDR_ASTROTYPE);
		m_Doc_TypeIDs.Add((WORD)IDR_ASTROTYPE);

		m_pFeesTemplate = new CMultiDocTemplate(IDR_FEESTYPE,
		RUNTIME_CLASS(CFeesDoc),
		RUNTIME_CLASS(CFeesFrame),// for MDI child windows
		RUNTIME_CLASS(CFeesView));
	    AddDocTemplate(m_pFeesTemplate);
		m_Doc_DetailsIDs.Add((WORD)(IDS_FEES_DTL));
		m_Doc_IconIDs.Add((WORD)IDR_FEESTYPE);
		m_Doc_TypeIDs.Add((WORD)IDR_FEESTYPE);

		InitPrintLayoutDll();

#pragma endregion IniDLLs


		// connect the server to the document template
		m_serverTXT.ConnectTemplate(clsid, m_pPadDocTemplate, FALSE);
	    m_server.ConnectTemplate(clsid, m_pTopoTemplate, FALSE);
	// Register all OLE server factories as running.  This enables the
	//  OLE libraries to create objects from other applications
	    COleTemplateServer::RegisterAll();
		// Note: MDI applications register all server objects without regard
		//  to the /Embedding or /Automation on the command line
//	ReadRegistry();

	// create main MDI Frame window
	CMainFrame* pMainFrame = new CMainFrame;
	if (!pMainFrame || !pMainFrame->LoadFrame(IDR_MAINFRAME))
	{
		delete pMainFrame;
		return FALSE;
	}
	m_pMainWnd = pMainFrame;
	// call DragAcceptFiles only if there's a suffix
	//  In an MDI app, this should occur immediately after setting m_pMainWnd
	PropertyUpdate();

	// Parse command line for standard shell commands, DDE, file open
	CCommandLineInfo cmdInfo;
	ParseCommandLine(cmdInfo);
	if (!m_pMainWnd->IsIconic() && cmdInfo.m_bShowSplash &&	m_splash.Create(m_pMainWnd))
	{
		m_splash.ShowWindow(SW_SHOW);
		m_splash.UpdateWindow();
		m_splash.SetTimer(1, 5000, NULL);
	}
	m_dwSplashTime = (DWORD)::GetTickCount64();

	RegisterShellFileTypes(TRUE);
	EnableShellOpen();
	// Enable drag/drop open
	m_pMainWnd->DragAcceptFiles();
		// Enable DDE Execute open

//	CTopoPadView::Initialize();
	dlgPageSetup.Initialize();
/*
	// App was launched with /Embedding or /Automation switch.
	// Run app as automation server.
	if (cmdInfo.m_bRunEmbedded || cmdInfo.m_bRunAutomated)
	{
		// Don't show the main window
		return TRUE;
	}
	// App was launched with /Unregserver or /Unregister switch.  Unregister
	// typelibrary.  Other unregistration occurs in ProcessShellCommand().
	else if (cmdInfo.m_nShellCommand == CCommandLineInfo::AppUnregister)
	{
		UnregisterShellFileTypes();
		m_server.UpdateRegistry(OAT_INPLACE_SERVER, NULL, NULL, FALSE);
	}
	// App was launched standalone or with other switches (e.g. /Register
	// or /Regserver).  Update registry entries, including typelibrary.
	else
	{
		m_server.UpdateRegistry(OAT_INPLACE_SERVER);
	}
	*/
    cmdInfo.m_nShellCommand = CCommandLineInfo::FileNothing;
	if (!ProcessShellCommand(cmdInfo))
		return FALSE;
	// The main window has been initialized, so show and update it.
	if (!ReloadWindowPlacement(pMainFrame))
	{
		pMainFrame->ShowWindow(/*SW_SHOWMAXIMIZED ||*/ SW_SHOW);
		pMainFrame->UpdateWindow();
	}
	// Open A Webpage
	TipMessage();// create tip message dialog
	ShowAlert();

	// create desktop alert dialog
	//	ReadServerRD();

	// Open new Drawing documenut
	//OnDocDrawing();
	return TRUE;
}

CTopoGraphicxGISApp::~CTopoGraphicxGISApp()
{
	if(m_pContourTemplate)
		delete m_pContourTemplate;
	if(m_p3DContourTemplate)
		delete m_p3DContourTemplate;
}

// CTopoGraphicxGISApp customization load/save methods

void CTopoGraphicxGISApp::PreLoadState()
{
	BOOL bNameValid;
	CString strName;
	bNameValid = strName.LoadString(IDS_EDIT_MENU);
	ASSERT(bNameValid);
	GetContextMenuManager()->AddMenu(strName, IDR_POPUP_EDIT);
	bNameValid = strName.LoadString(IDS_EXPLORER);
	ASSERT(bNameValid);
	GetContextMenuManager()->AddMenu(strName, IDR_POPUP_EXPLORER);
}

void CTopoGraphicxGISApp::LoadCustomState()
{
	CString s;
//    m_ViewType= GetInt (_T("MapViewType"), 2);
	CRegData::ProjectionAssigned = GetInt(_T("ProjectionAssined"), FALSE);
	CRegData::Ellipsoid = GetString(_T("Ellipsoid"), _T("Clarke 1880 (M)"));
	s = GetString(_T("MajorAxis"), _T("0"));
	CRegData::MajorAxis = s2d(s); 
	s = GetString(_T("Inverse Flattening"), _T("0"));
	CRegData::Flattening = s2d(s); 
	s.ReleaseBuffer();
	CRegData::LtmName = GetString(_T("LtmName"), _T("NTN West Belt") );
	CRegData::UtmName = GetString(_T("UtmName"), _T("UTN Zone 31") );
	CRegData::UtmZone = GetInt(_T("UtmZone"), 31);
	s = GetString(_T("UtmCentralMeridian"), _T("0"));
	CRegData::UtmCentralMeridian = s2d(s); 
	s = GetString(_T("UtmFalseNorthing"), _T("0"));
	CRegData::UtmFalseNorthing = s2d(s); 
	s = GetString(_T("UtmFalseEasting"), _T("0"));
	CRegData::UtmFalseEasting = s2d(s); 
	s = GetString(_T("UtmScaleFactor"), _T("0"));
	CRegData::UtmScaleFactor = s2d(s); 
	s = GetString(_T("LtmCentralMeridian"), _T("0"));
	CRegData::LtmCentralMeridian = s2d(s); 
	s = GetString(_T("LtmFalseNorthing"), _T("0"));
	CRegData::LtmFalseNorthing = s2d(s); 
	s = GetString(_T("LtmFalseEasting"), _T("0"));
	CRegData::UtmFalseEasting = s2d(s); 
	s = GetString(_T("LtmScaleFactor"), _T("0"));
	CRegData::LtmScaleFactor = s2d(s); 
//AutoCAD Settings
	s = GetString(_T("BorderGap"), _T("10.0"));
	CCreateDXF::m_BorderGap = s2f(s);
	CCreateDXF::m_PlanNo = GetString(_T("PlanNo"), _T("OG//0807//2017//40"));
	CCreateDXF::m_SurName = GetString(_T("SurName"), _T("Kehinde O. A. Isijola"));
	CCreateDXF::m_RefPlanNo = GetString(_T("RefPlanNo"), _T("XXXXX"));
	CCreateDXF::m_Designation = GetString(_T("Designation"), _T("Surveyor"));
	CCreateDXF::m_TitleOfSurvey = GetString(_T("TitleOfSurvey"), _T("Kehinde O. A. Isijola"));
	CCreateDXF::m_Locality = GetString(_T("Locality"), _T("Kehinde Isijola Avenue, Mowe"));
	CCreateDXF::m_LGA = GetString(_T("LGA"), _T("Obafemi//Owode Local Govt. Area"));
	CCreateDXF::m_Spr = GetString(_T("State//Province//Region"), _T("Obafemi//Owode Local Govt. Area"));
	CCreateDXF::m_DateOfSurvey = GetString(_T("DateOfSurvey"), _T("XXXXXX"));
	s = GetString(_T("Scale"), _T("500.0"));
	CCreateDXF::m_Scale = s2i(s); 
	s = GetString(_T("dbTextSize"), _T("2.0"));
	CCreateDXF::m_Scale = s2f(s); 
	s = GetString(_T("beaconIdTextSize"), _T("1.2"));
	CCreateDXF::m_beaconIdTextSize = s2f(s); 
	s = GetString(_T("coordTextSize"), _T("2.0"));
	CCreateDXF::m_coordTextSize = s2f(s); 
	s = GetString(_T("PlanNoTextSize"), _T("1.5"));
	CCreateDXF::m_PlanNoTextSize = s2f(s); 
	s = GetString(_T("SurNameTextSize"), _T("1.5"));
	CCreateDXF::m_SurNameTextSize = s2f(s); 
	s = GetString(_T("DateTextSize"), _T("1.5"));
	CCreateDXF::m_DateTextSize = s2f(s); 
	s = GetString(_T("TitleTextSize"), _T("1.5"));
	CCreateDXF::m_TitleTextSize = s2f(s); 
	s = GetString(_T("TitleBuddyTextSize"), _T("1.5"));
	CCreateDXF::m_TitleBuddyTextSize = s2f(s); 
	s = GetString(_T("PointStyle"), _T("0.8"));
	CCreateDXF::m_PointStyle = s2f(s); 
	s = GetString(_T("OrientTextSize"), _T("1.2"));
	CCreateDXF::m_OrientTextSize = s2f(s); 
	s = GetString(_T("ScaleTextSize"), _T("1.0"));
	CCreateDXF::m_ScaleTextSize = s2f(s); 
	s = GetString(_T("BlockPlotTextSize"), _T("1.0"));
	CCreateDXF::m_BlockPlotTextSize = s2f(s); 
	s = GetString(_T("GridIntervalX"), _T("50.0"));
	CCreateDXF::m_GridIntervalX = s2f(s);
	s = GetString(_T("GridIntervalX"), _T("50.0"));
	CCreateDXF::m_GridIntervalY = s2f(s);
	CCreateDXF::m_ShowArea = (bool)GetInt(_T("ShowArea"), 1);
	s = GetString(_T("OrPlanItemsTextSize"), _T("1.2"));
	CCreateDXF::m_OrPlanItemsTextSize = s2f(s); 
	s = GetString(_T("AreaListingTextSize"), _T("1.2"));
	CCreateDXF::m_AreaListingTextSize = s2f(s);
	s = GetString(_T("AreaTextSize"), _T("1.0"));
	CCreateDXF::m_AreaTextSize = s2f(s);
	CCreateDXF::m_DistanceUnit = GetString(_T("DistanceUnit"), _T("m"));
//	CCreateDXF::m_SurveyorsAddress = WriteString(_T("SurveyorsAddress"), _T("Kehinde Isijola And Co;Block D Plot 2 Road F;Sparklight Estate;Km2, Lagos-Ibadan Express Road;Isheri, Ogun State;Tel:08033027256"));
	// output formats
	COutputSpecs::DSTFormat = GetString(_T("DSTFormat"), _T("%12.4fm") );// distance format
	COutputSpecs::XYZFormat = GetString(_T("XYZFormat"), _T("%12.4fm") );//xyz format
	COutputSpecs::ANGFormat = GetString(_T("ANGFormat"), _T("%03d° %02d\' %06.3f\""));//angular format
	COutputSpecs::GEOFormat = GetString(_T("GEOFormat"), _T("%03d° %02d\' %010.7f\""));//lonlat format
}

void CTopoGraphicxGISApp::SaveCustomState()
{
    CString s;s.Format(_T("%d"), CRegData::ProjectionAssigned);
	WriteString(_T("ProjectionAssined"), s);
	WriteString(_T("Ellipsoid"), CRegData::Ellipsoid);
	WriteString(_T("MajorAxis"), d2s(CRegData::MajorAxis));
	WriteString(_T("Inverse Flattening"), d2s(CRegData::Flattening));
	WriteString(_T("LtmName"), CRegData::LtmName );
	WriteString(_T("UtmName"), CRegData::UtmName );
    s.Format(_T("%d"), CRegData::UtmZone);
	WriteString(_T("UtmZone"),  s);
	WriteString(_T("UtmCentralMeridian"), d2s(CRegData::UtmCentralMeridian));
	WriteString(_T("UtmFalseNorthing"), d2s(CRegData::UtmFalseNorthing));
	WriteString(_T("UtmFalseEasting"), d2s(CRegData::UtmFalseEasting));
	WriteString(_T("UtmScaleFactor"), d2s(CRegData::UtmScaleFactor));
	WriteString(_T("LtmCentralMeridian"), d2s(CRegData::LtmCentralMeridian));
	WriteString(_T("LtmFalseNorthing"), d2s(CRegData::LtmFalseNorthing));
	WriteString(_T("LtmFalseEasting"), d2s(CRegData::LtmFalseEasting));
	WriteString(_T("LtmScaleFactor"), d2s(CRegData::LtmScaleFactor));
	WriteString(_T("DSTFormat"), COutputSpecs::DSTFormat );// distance format
	WriteString(_T("XYZFormat"), COutputSpecs::XYZFormat);//xyz format
	WriteString(_T("ANGFormat"), COutputSpecs::ANGFormat);//angular format
	WriteString(_T("GEOFormat"), COutputSpecs::GEOFormat);//lonlat format
	if(CCreateDXF::m_UpdateRegistry)
	{//AutoCAD Settings
		CCreateDXF::m_UpdateRegistry = false;
		WriteString(_T("BorderGap"), f2s(CCreateDXF::m_BorderGap));
		WriteString(_T("RePlanNo"), CCreateDXF::m_RefPlanNo);
		WriteString(_T("Designation"), CCreateDXF::m_Designation);
		WriteString(_T("PlanNo"), CCreateDXF::m_PlanNo);
		WriteString(_T("SurName"),CCreateDXF::m_SurName);
		WriteString(_T("TitleOfSurvey"), CCreateDXF::m_TitleOfSurvey);
		WriteString(_T("Locality"), CCreateDXF::m_Locality);
		WriteString(_T("LGA"), CCreateDXF::m_LGA);
		WriteString(_T("State/Province/Region"), CCreateDXF::m_Spr);
		WriteString(_T("DateOfSurvey"), CCreateDXF::m_DateOfSurvey);
        s.Format(_T("%d"), CRegData::PlottingScale);
		WriteString(_T("Scale"), s);
		WriteString(_T("dbTextSize"), f2s(CCreateDXF::m_dbTextSize));
		WriteString(_T("beaconIdTextSize"), f2s(CCreateDXF::m_beaconIdTextSize));
		WriteString(_T("coordTextSize"), f2s(CCreateDXF::m_coordTextSize));
		WriteString(_T("PlanNoTextSize"), f2s(CCreateDXF::m_PlanNoTextSize));
		WriteString(_T("SurNameTextSize"), f2s(CCreateDXF::m_SurNameTextSize));
		WriteString(_T("DateTextSize"), f2s(CCreateDXF::m_DateTextSize));
		WriteString(_T("TitleTextSize"), f2s(CCreateDXF::m_TitleTextSize));
		WriteString(_T("TitleBuddyTextSize"), f2s(CCreateDXF::m_TitleBuddyTextSize));
		WriteString(_T("PointStyle"), f2s(CCreateDXF::m_PointStyle));
		WriteString(_T("OrientTextSize"), f2s(CCreateDXF::m_OrientTextSize));
		WriteString(_T("ScaleTextSize"), f2s(CCreateDXF::m_ScaleTextSize));
		WriteString(_T("BlockPlotTextSize"), f2s(CCreateDXF::m_BlockPlotTextSize));
		WriteString(_T("GridIntervalX"), f2s(CCreateDXF::m_GridIntervalX));
		WriteString(_T("GridIntervalY"), f2s(CCreateDXF::m_GridIntervalY));
        s.Format(_T("%d"), CCreateDXF::m_ShowArea? 1:0);
		WriteString(_T("ShowArea"), s);
		WriteString(_T("DistanceUnit"), CCreateDXF::m_DistanceUnit);
		WriteString(_T("OrPlanItemsSize"), f2s(CCreateDXF::m_OrPlanItemsTextSize));
		WriteString(_T("SurveyorsAdd"), _T("Kehinde Isijola And Co;Block D Plot 2 Road F;Sparklight Estate;Km2, Lagos-Ibadan Express Road;Isheri, Ogun State;Tel:08033027256"));
	}
}
int CTopoGraphicxGISApp::ExitInstance() 
{
	m_Options.Save ();
	AfxOleTerm(FALSE);
	return CWinAppEx::ExitInstance();
}
/////////////////////////////////////////////////////////////////////////////
// CTopoGraphicxApp message handlers

BOOL CTopoGraphicxGISApp::OnIdle(LONG lCount)
{
	// call base class idle first
 	BOOL bResult = CWinAppEx::OnIdle(lCount);

	// then do our work
	if (m_splash.m_hWnd != NULL)
	{
		if (::GetTickCount64() - m_dwSplashTime > 4000)
		{
			// timeout expired, destroy the splash window
			m_splash.DestroyWindow();
			m_pMainWnd->UpdateWindow();
		
			// This placement guarranttees that tips come after splash
			ShowTipAtStartup();
			// NOTE: don't set bResult to FALSE,
			//  CWinApp::OnIdle may have returned TRUE
		}
		else
		{
			// check again later...
			bResult = TRUE;
		}
	//	DownloadUsersFile();
//		ReadServerRD();
	}

	return bResult;
}
BOOL CTopoGraphicxGISApp::PreTranslateMessage(MSG* pMsg)
{

	if (m_splash.m_hWnd != NULL &&
		(pMsg->message == WM_KEYDOWN ||
		 pMsg->message == WM_SYSKEYDOWN ||
		 pMsg->message == WM_LBUTTONDOWN ||
		 pMsg->message == WM_RBUTTONDOWN ||
		 pMsg->message == WM_MBUTTONDOWN ||
		 pMsg->message == WM_NCLBUTTONDOWN ||
		 pMsg->message == WM_NCRBUTTONDOWN ||
		 pMsg->message == WM_NCMBUTTONDOWN))
	{
		m_splash.DestroyWindow();
		m_pMainWnd->UpdateWindow();
	}
	return CWinAppEx::PreTranslateMessage(pMsg);
}
void CTopoGraphicxGISApp::OnAppAbout()
{
//	m_desktopAlert->SetValues(m_strText, m_strLink);
	POSITION pos = GetFirstDocTemplatePosition();
	CDocTemplate* pDocTemplate;
	CString s;
	CAboutDlg about;
    about.m_ProductStrings.RemoveAll();
	//populate the document listbox
	while(pos!=NULL)
	{
		pDocTemplate = GetNextDocTemplate(pos);
		pDocTemplate->GetDocString(s,CDocTemplate::regFileTypeName);
		about.m_ProductStrings.Add(s);
	}
	about.DoModal();
}
void CTopoGraphicxGISApp::ShowTipAtStartup(void)
{
	// CG: This function added for 'Tip of the Day' component.

	    if(m_dlg == NULL)
			m_dlg = new CTipDlg(NULL); //tip dialog and hide for now

	 	if(!(m_dlg->IsWindowVisible()))
			m_dlg->ShowWindow(SW_SHOWNORMAL);	
}
void CTopoGraphicxGISApp::ShowTipOfTheDay(void)
{
	// CG: This function added for 'Tip of the Day' component.

	if (!(m_dlg->IsWindowVisible()))
		m_dlg->ShowWindow(SW_SHOWNORMAL);
	else
		m_dlg->ShowWindow(SW_HIDE);

	m_bShowTipOftheDay = m_dlg->IsWindowVisible();
}
void CTopoGraphicxGISApp::OnUpdateIdsTipoftheday(CCmdUI *pCmdUI)
{
	pCmdUI->SetCheck(m_bShowTipOftheDay);
	// TODO: Add your command update UI handler code here
}


void CTopoGraphicxGISApp::OnFileNew()
{
	int nDocType = 0;
	CFileNewDialog dlg;
	if (dlg.DoModal() == IDOK)
	{
		m_pDocTemplate = dlg.m_pSelectedTemplate;
		m_pDocTemplate->OpenDocumentFile(NULL);
        if(m_pDocTemplate == m_pTopoTemplate)
            m_bItsMapView = true;
		if(m_pDocTemplate == m_pLoutTemplate && m_pDrawingView != NULL)
		((CMainFrame*)AfxGetMainWnd())->MakeCategoryActive(4);
	}
}
void CTopoGraphicxGISApp::OnAppSettings()
{
    CMDIFrameWnd *pFrame = (CMDIFrameWnd*)AfxGetApp()->GetMainWnd();
    CMDIChildWnd *pChild = pFrame->MDIGetActive(); 
    // Get the active view attached to the active MDI child window.
    CTopoGraphicxGISView *pView = (CTopoGraphicxGISView*)pChild->GetActiveView();
    m_bItsMapView = pView != NULL;

if(pView)
    {
	
	CMyPropertySheet *pPropSheet = new CMyPropertySheet(CMFCPropertySheet::PropSheetLook_OutlookBar, &pView->m_map, pView->m_pDoc->m_pMapData, IDB_ICONS_LARGE, 32);
	    pPropSheet->EnablePageHeader(pView->m_bHeader ? HEADER_HEIGHT : 0);
	pPropSheet->DoModal();
	delete pPropSheet;
   }

/*	
if(m_pDrawingView)

	CPropGridDlg dlg;
	INT_PTR nResponse = dlg.DoModal();
	if (nResponse == IDOK)
	{
		// TODO: Place code here to handle when the dialog is
		//  dismissed with OK
	}
	else if (nResponse == IDCANCEL)
	{
		// TODO: Place code here to handle when the dialog is
		//  dismissed with Cancel
	}
    */
}
void CTopoGraphicxGISApp::OnUpdateOnAppSettings(CCmdUI* pCmdUI)
    {
            pCmdUI->Enable(m_bItsMapView);
    }

void CTopoGraphicxGISApp::OnViewStartPage()
	{

	CHomeieDoc* pHomeieDoc = static_cast<CHomeieDoc*>(theApp.m_pHomeieTemplate->CreateNewDocument());
	pHomeieDoc->SetTitle(_T("TopoIEExplorer"));
//	pHomeieDoc->OnOpenDocument("ReadMe.htm");
//	pHomeieDoc->SetPathName("ReadMe.htm");
	CFrameWnd* pFrame = theApp.m_pHomeieTemplate->CreateNewFrame(pHomeieDoc, NULL);
	theApp.m_pHomeieTemplate->InitialUpdateFrame(pFrame, pHomeieDoc);
}

void CTopoGraphicxGISApp::OnUpdateOnViewStartPage(CCmdUI* pCmdUI)
	{
		//pCmdUI->Enable(!m_pStartPage);
}


BOOL CTopoGraphicxGISApp::PromptForFileName(CString& fileName, UINT nIDSTitle,DWORD dwFlags, BOOL bOpenFileDialog)
{
// prompt for file name - used for open and save as
// static function called from app
	CFileDialog dlgFile(bOpenFileDialog);
	CString title;

	VERIFY(title.LoadString(nIDSTitle));

	dlgFile.m_ofn.Flags |= dwFlags;
	dlgFile.m_ofn.Flags &= ~OFN_SHOWHELP;

	dlgFile.m_ofn.nFilterIndex = m_nFilterIndex;
	CString s1, s2, strDefExt = _T("txt");
	dlgFile.m_ofn.lpstrDefExt = strDefExt.GetBuffer();

	CString strFilter = _T("");
	POSITION pos = GetFirstDocTemplatePosition();
	CMultiDocTemplate* pDocTemplate;
//populate 
	while(pos!=NULL)
	{
		pDocTemplate = (CMultiDocTemplate*)GetNextDocTemplate(pos);
		pDocTemplate->GetDocString(s1, CDocTemplate::filterName); s1.Append(_T("|"));
		pDocTemplate->GetDocString(s2, CDocTemplate::filterExt); s2.Append(_T("|"));
		strFilter.Append(s1);
		strFilter.Append(s2);
	}
	strFilter.Append(_T("All Files|*.*||"));
	strFilter.Append(_T("||"));

	dlgFile.m_ofn.lpstrFilter = strFilter.GetBuffer();
	dlgFile.m_ofn.lpstrTitle = title;
	dlgFile.m_ofn.lpstrFile = fileName.GetBuffer(_MAX_PATH);

	BOOL bRet = (dlgFile.DoModal() == IDOK) ? TRUE : FALSE;
	m_nFilterIndex = dlgFile.m_ofn.nFilterIndex;
	fileName.ReleaseBuffer();
	strFilter.ReleaseBuffer();
	strDefExt.ReleaseBuffer();
	return bRet;
}
void CTopoGraphicxGISApp::OnFileOpen()
{
	// prompt the user (with all document templates)
	CString newName;
	if (!PromptForFileName(newName, AFX_IDS_OPENFILE, OFN_HIDEREADONLY | OFN_FILEMUSTEXIST, TRUE))
		return; // open cancelled
	OpenDocumentFile(newName);
}

void CTopoGraphicxGISApp::ReadRegistry(void)
{
	CWinApp* pApp = AfxGetApp();
	CString s = _T("");
	m_RegisteredOwner = pApp->GetProfileString(TEXT("Settings"), TEXT("RegisteredOwner"));
	OnHelpProductvalidation();// get and validate accesscode

	int day;
	int y, m, d;
	{
	m_InstalledDate = pApp->GetProfileString(TEXT("Settings"), TEXT("InstalledDate"));
	//	AfxMessageBox(m_InstalledDate);
		day = m_InstalledDate.FindOneOf(_T("/-"));
		CTime tLegal = CTime::GetCurrentTime();
		if(day != -1)// properly installed version
		{
        s = m_InstalledDate.Left(4);
		y = s2i(s);
        s = m_InstalledDate.Right(2);
		d = s2i(s);
		s = m_InstalledDate.Mid(day+1,2);
		m = s2i(s);
		SYSTEMTIME st;
		st.wDay = d;
		st.wYear = y;
		st.wMonth = m;
		st.wHour = st.wMinute= st.wSecond = 0;
		CTime t1(st);// installed date
		CTimeSpan lduration(732, 0, 0, 0);// legal duration = 2years from 
		tLegal = t1 + lduration;//time of expiration
		int h = tLegal.GetYear();
		}

		CTime currentTime = CTime::GetCurrentTime(); 
		m_Legal = currentTime<tLegal;// && m_Legal;
	}
	
	m_ProductId = pApp->GetProfileString(TEXT("Settings"), TEXT("SerialNumber"), TEXT("0000-00000000000-0000"));

	m_RegisteredCompany = pApp->GetProfileString(TEXT("Settings"), TEXT("Organisation"));

	m_ProductCode = pApp->GetProfileString(TEXT("Settings"), TEXT("ProductCode"));

	m_VersionNumber = pApp->GetProfileString(TEXT("Settings"), TEXT("ProductVersion"));

//	char Usage[10];
	DWORD UsageCount = pApp->GetProfileInt(TEXT("Usage"), TEXT("UsageCount"), 0) + 1;
	pApp->WriteProfileInt(TEXT("Usage"), TEXT("UsageCount"), (LONG)UsageCount);
//	itoa(UsageCount, Usage, 10);m_Usage = Usage;
	m_Usage = i2s(UsageCount);


	m_PrintLock = m_Legal;//!m_Legal? TRUE : FALSE;
	if(m_Legal)
	{
		m_strText = _T("Legal Copy");
		m_strLink = _T("http://www.isurvey.com.ng");
	}
	else
	{
		m_strText = _T("This copy of TopoGraphicx is not yet fully functional. Click the link below for procedure to register this copy");
		m_strLink = _T("http://www.isurvey.com.ng");
	}
}
void CTopoGraphicxGISApp::OnHelpProductvalidation()
{
//	LONG lRet;
	CString regPath;
	CString Organisation, userName;
	DWORD dwType = REG_SZ;
	int ret = regPath.LoadString(IDS_REGPATH_I);
//	HKEY hKey;    // address of handle to open key



	CWinApp* pApp = AfxGetApp();
	AccessCode = pApp->GetProfileString(TEXT("TopoGraphicxCode"), TEXT("AccessCode"),_T(""));
	m_RegisteredOwner = pApp->GetProfileString(TEXT("Settings"), TEXT("RegisteredOwner"),_T(""));
	bool bAC = false, bRO = false;
	if(!CodeValidate(AccessCode))
	{	
		CProductValidation pv;
		pv.m_AccessCode = AccessCode;
		pv.m_Organisation = m_RegisteredCompany;
		pv.m_UserName= m_RegisteredOwner;
		if(pv.DoModal() == IDOK)
		{
			if((bAC = AccessCode != pv.m_AccessCode))// new value entered
				AccessCode = pv.m_AccessCode;
			if((bRO = userName != pv.m_UserName))// new value entered
				userName = pv.m_UserName;
			Organisation = pv.m_Organisation;

		}
		bool bValid = bAC & bRO;
			if(CodeValidate(AccessCode))
			{
				if(bValid)
				{// new accessCode != AccessCode and valid
					pApp->WriteProfileString(TEXT("TopoGraphicxCode"), TEXT("AccessCode"), AccessCode);
					pApp->WriteProfileString(TEXT("RegisteredOwner"), TEXT("RegisteredOwner"), userName);
				}
			}
			else
			{
			AfxMessageBox(_T("Code Entered is invalid"));
			}
	}

}

#pragma region  Helps
void CTopoGraphicxGISApp::TipMessage()
{
	if (m_dlg == NULL)
		m_dlg = new CTipDlg(NULL); //tip dialog and hide for now
	if (m_dlg == NULL)
		return;
	if (m_dlg)
		m_dlg->ShowWindow(SW_HIDE);
	
//	else
//	{
//		if(!m_dlg->IsWindowVisible())
//			m_dlg->ShowWindow(SW_SHOWNORMAL);	
//	}
}
void CTopoGraphicxGISApp::OnUpdateHelpProductvalidation(CCmdUI *pCmdUI)
{
	pCmdUI->Enable(!AccessCode.IsEmpty());
	// TODO: Add your command update UI handler code here
}
void CTopoGraphicxGISApp::GetHtmlHelpPath()
    {
	    CString fp;
		CMainFrame* mwnd = (CMainFrame*)AfxGetMainWnd();
        fp = mwnd->m_wndPropertiesBar.GetValue(_T("HTML Help Path"), (int)PropertyIndexer::nHTMLHelpPath);
		if(fp.IsEmpty())
			m_helpPath = fp;
		else
		{
			int ll= GetCurrentDirectory((DWORD)256, fp.GetBuffer());
            m_helpPath = fp + _T("//TopoGraphicxGIS.chm");
		}
    }
void CTopoGraphicxGISApp::OnHtmlHelp()
{
	CMainFrame* pWnd = (CMainFrame*)AfxGetMainWnd();
	::HtmlHelp(	pWnd->GetSafeHwnd(), m_pszHelpFilePath, HH_DISPLAY_TOPIC,NULL);
}
void CTopoGraphicxGISApp::ShowAlert()
{
	m_desktopAlert = new CDesktopAlertDlg;
	if(m_desktopAlert)
		m_desktopAlert->ShowWindow(SW_HIDE);
}
void CTopoGraphicxGISApp::OnHelpTopographicxhelp()
{
try {
  //  AfxMessageBox(m_helpPath);
	CMainFrame* pWnd = (CMainFrame*)AfxGetMainWnd();
	::HtmlHelp(	pWnd->GetSafeHwnd(), m_helpPath, HH_DISPLAY_TOPIC,NULL);
    }
catch(...)
    {
    AfxMessageBox(_T("Error fetching Help File"));
    }
}
#pragma endregion

bool CTopoGraphicxGISApp::CodeValidate(CString& code)
{
	CString s, AccessCode = code;AccessCode.Trim();
	// first 4 chars, sum to be divisible by 5
		s = AccessCode.Left(4);
        if(!SumDivisibleBy(s, 5))
            return false;
	  
	// second 4 chars, sum to be divisible by 2
		s = AccessCode.Mid(5, 4);
        if(!SumDivisibleBy(s, 2))
            return false;
	

	// third 4 chars, sum to be divisible by 7
		s = AccessCode.Mid(10,4);
        if(!SumDivisibleBy(s, 7))
            return false;
  
	// last 4 chars, sum to be divisible by 4
		s = AccessCode.Right(4);
        if(!SumDivisibleBy(s, 4))
            return false;
	 return true;
}
bool CTopoGraphicxGISApp::SumDivisibleBy(CString s, int num)
{
    CString str;
    int n = 0;
    char* ch;
		for (int i = 0; i < 4/*s.GetLength()*/; i++)
		{
            str = s.Mid(i, 1);
	        n += strtol((char*)str.GetBuffer(str.GetLength()), &ch, 10);
	        str.ReleaseBuffer();
		}
		if(n%num != 0)
		    return false;
        return true;
}

BOOL CTopoGraphicxGISApp::IsIdleMessage(MSG* pMsg)
{
	if (pMsg->message == WM_MOUSEMOVE || pMsg->message == WM_NCMOUSEMOVE)
		return TRUE;
	return CWinAppEx::IsIdleMessage(pMsg);
}

void CTopoGraphicxGISApp::UpdateInputView(BOOL bResetInputView)
{
	((CMainFrame*)AfxGetMainWnd())->UpdateInputView(bResetInputView);

}

void CTopoGraphicxGISApp::UpdateMDITabs (BOOL bResetMDIChild)
{
	((CMainFrame*) AfxGetMainWnd ())->UpdateMDITabs (bResetMDIChild);
}
CString CTopoGraphicxGISApp::GetPV(CPropValueArray& pva, CString Name)
{
		CPropertyValues* prop = new CPropertyValues();
		for(int i = 0; i < pva.GetCount(); i++)
			if(pva[i]->Name == Name)
				return pva[i]->Value;
		return _T("");
	}
CString  CTopoGraphicxGISApp::DocFolder()
	{	
	    CString fp;
		CMainFrame* mwnd = (CMainFrame*)AfxGetMainWnd();
		fp = mwnd->m_wndPropertiesBar.GetValue(_T("Document Folder"), (int)PropertyIndexer::nDocFolder);
		if(fp.IsEmpty())
			return fp;
		else
			return Environment::GetFolderPath(System::Environment::SpecialFolder::MyDocuments) + _T("\\TopoGraphicxGIS\\");

    return _T("");
	}
CString  CTopoGraphicxGISApp::WorkingFolder()
	{	
	    CString fp;
		CMainFrame* mwnd = (CMainFrame*)AfxGetMainWnd();
		fp = mwnd->m_wndPropertiesBar.GetValue(_T("Working Folder"), (int)PropertyIndexer::nWorkingFolder);
		if(fp.IsEmpty())
			return fp;
		else
		{
			int ll= GetCurrentDirectory((DWORD)256, fp.GetBuffer());
			return 	fp;
		}
        
    return _T("");
	}
int  CTopoGraphicxGISApp::CurrentView()
	{	
    return 0;
	}
void CTopoGraphicxGISApp::initProps()
{
	//myPropValues.Append(TopoPropValues);
}
void CTopoGraphicxGISApp::UpdateCaption(CString str)
{
		 	if(!m_dlg->IsWindowVisible())
				((CMainFrame*)AfxGetMainWnd ())->SetCaptionBarText(str);
}

void CTopoGraphicxGISApp::PropertyUpdate()
{
#pragma region Application Settings
	PROPDATA::Index = 0;
	CString Name =_T("Main App");
	CString Value =_T("");
	CString Desc =_T("Main Driver Module");
    CMFCPropertyGridProperty *pSection = CPropertiesViewBar::AddSection(_T("Main App"));

    Name =_T("This Installation");
	Value = m_Legal ? _T("Registered") : _T("Not Registered");
	Desc = _T("Status of your package");
    CPropertiesViewBar::AddStringItem(pSection, Name, Value, Desc, (int)PropertyIndexer::nStatus, false);
    PropertyMap.SetAt(Name, Value);

	Name =_T("Usage");
	Value = m_Usage;
	Desc = _T("No of times used");
    CPropertiesViewBar::AddStringItem(pSection, Name, Value, Desc, (int)PropertyIndexer::nUsage, false);
    PropertyMap.SetAt(Name, Value);

	Name =_T("AccessCode");
	Value = AccessCode;
	Desc = _T("This Product Access code");
    CPropertiesViewBar::AddStringItem(pSection, Name, Value, Desc, (int)PropertyIndexer::nAccessCode, false);
    PropertyMap.SetAt(Name, Value);
	
	Name =_T("Registered Owner");
	Value = m_RegisteredOwner;
	Desc = _T("Owner of this product");
    CPropertiesViewBar::AddStringItem(pSection, Name, Value, Desc, (int)PropertyIndexer::nRegisteredOwner, false);
    PropertyMap.SetAt(Name, Value);

	Name =_T("Company");
	Value = m_RegisteredCompany;
	Desc = _T("Company of Owner of Product");
    CPropertiesViewBar::AddStringItem(pSection, Name, Value, Desc, (int)PropertyIndexer::nCompanyName, false);
    PropertyMap.SetAt(Name, Value);

	Name =_T("ProductId");
	Value = m_ProductId;
	Desc = _T("This product installation Id");
    CPropertiesViewBar::AddStringItem(pSection, Name, Value, Desc, (int)PropertyIndexer::nProductId, false);
    PropertyMap.SetAt(Name, Value);

	Name =_T("ProductCode");
	Value = m_ProductCode;
	Desc = _T("This product installation code");
    CPropertiesViewBar::AddStringItem(pSection, Name, Value, Desc, (int)PropertyIndexer::nProductCode, false);
    PropertyMap.SetAt(Name, Value);

	Name =_T("Version No");
	Value = m_VersionNumber;
	Desc = _T("This product version number");
    CPropertiesViewBar::AddStringItem(pSection, Name, Value, Desc, (int)PropertyIndexer::nVersionNo, false);
    PropertyMap.SetAt(Name, Value);

	using namespace System;
	CString fp = Environment::GetFolderPath(System::Environment::SpecialFolder::MyDocuments) + _T("\\TopoGraphicxGIS");

	Name =_T("Document Folder");
	Value = fp;
	Desc = _T("Default Folder for document files");
//	nDocFolder = PROPDATA::Index;
    CPropertiesViewBar::AddFolderItem(pSection, Name, Desc, _T("c:\\"), (int)PropertyIndexer::nDocFolder);
    PropertyMap.SetAt(Name, Value);
	
	Name =_T("HTML Help Path");
	Desc = _T("Default HTML Help Path");
//	nHelpFullPath = PROPDATA::Index;
    CPropertiesViewBar::AddFileItem(pSection, Name, Desc, _T("TopoGraphicxGIS"), _T("chm"),_T("Help Files(*.chm)|*.chm|All Files(*.*)|*.*||"),_T("c://"), (int)PropertyIndexer::nHTMLHelpPath);
    PropertyMap.SetAt(Name, Value);

	Name =_T("Working Folder");
	Value = fp;
	Desc = _T("Default Working Folder");
    CPropertiesViewBar::AddFolderItem(pSection, Name, Desc, _T("c://"), (int)PropertyIndexer::nWorkingFolder);
    PropertyMap.SetAt(Name, Value);

	Name =_T("Tips Frequency");
	Value.Format(_T("%d"), theApp.GetProfileInt(szSection, szIntTipsTimeInterval, 10));
	Desc = _T("Rate at which tips show");
    CPropertiesViewBar::AddStringItem(pSection, Name, Value, Desc, (int)PropertyIndexer::nTipsFrequency, false);
    PropertyMap.SetAt(Name, Value);
    m_pMainWnd->SendMessage(WM_USER_ADDGROUP_PROPERTIES, 0, (LPARAM)pSection);
#pragma endregion

#pragma region Projections
	Name = _T("Local Grid");
    pSection = CPropertiesViewBar::AddSection(Name);

	Name =_T("NTMBelt");
	Value = CRegData::LtmName;
	Desc = _T("Click to set new Local/UTM Grid");
    GOptions.RemoveAll();
        GOptions.Add(_T("West Belt"));
        GOptions.Add(_T("Mid Belt"));
        GOptions.Add(_T("East Belt"));
        CPropertiesViewBar::AddOptionsItem(pSection, Name, Value, Desc, GOptions, (int)PropertyIndexer::nNTMBelt);

    PropertyMap.SetAt(Name, Value);

	Value.Format(_T("%f"), CRegData::LtmScaleFactor);
	Name =_T("LtmScaleFactor");
	Desc = _T("Local Grid Scale Factor");
    CPropertiesViewBar::AddStringItem(pSection, Name, Value, Desc, (int)PropertyIndexer::nLtmScaleFactor);
    PropertyMap.SetAt(Name, Value);

	Value.Format(_T("%f"), CRegData::LtmFalseEasting);
	Name =_T("LtmFalseEasting");
	Desc = _T("Local Grid False Easting");
    CPropertiesViewBar::AddStringItem(pSection, Name, Value, Desc, (int)PropertyIndexer::nLtmFalseEasting);
    PropertyMap.SetAt(Name, Value);

	Value.Format(_T("%f"), CRegData::LtmFalseNorthing);
	Name =_T("LtmFalseNorthing");
	Desc = _T("Local Grid False Northing");
    CPropertiesViewBar::AddStringItem(pSection, Name, Value, Desc, (int)PropertyIndexer::nLtmFalseNorthing);
    PropertyMap.SetAt(Name, Value);

	Value.Format(_T("%f"), CRegData::LtmCentralMeridian);
	Name =_T("LtmCentralMeridian");
	Desc = _T("Local Grid Central Meridian");
    CPropertiesViewBar::AddStringItem(pSection, Name, Value, Desc, (int)PropertyIndexer::nLtmCentralMeridian);
    PropertyMap.SetAt(Name, Value);
    m_pMainWnd->SendMessage(WM_USER_ADDGROUP_PROPERTIES, 0, (LPARAM)pSection);
	
    Name = _T("UTM Grid");
	Value = _T("");
	Desc = _T("");
    pSection = CPropertiesViewBar::AddSection(Name);

	Value = CRegData::UtmName;
	Name =_T("UTMZone");
	Desc = _T("Click to set new Local/UTM Grid");
    GOptions.RemoveAll();
    for(int zone = 1; zone < 61; zone++)
        {
 		CString str;
	    str.Format(_T("%d"), zone);
	    //str.Trim();
        GOptions.Add(_T("Zone ") + str);
        }
    CPropertiesViewBar::AddOptionsItem(pSection, Name, Value, Desc, GOptions, (int)PropertyIndexer::nUTMZone);
    PropertyMap.SetAt(Name, Value);
    m_nUTMGrid = PROPDATA::Index;
	Value.Format(_T("%f"), CRegData::UtmScaleFactor);
	Name =_T("UtmScaleFactor");
	Desc = _T("UTM Zone Scale Factor");
    CPropertiesViewBar::AddStringItem(pSection, Name, Value, Desc, (int)PropertyIndexer::nUtmScaleFactor);
    PropertyMap.SetAt(Name, Value);

	Value.Format(_T("%f"), CRegData::UtmFalseEasting);
	Name =_T("UtmFalseEasting");
	Desc = _T("UTM Zone False Easting");
    CPropertiesViewBar::AddStringItem(pSection, Name, Value, Desc, (int)PropertyIndexer::nUtmFalseEasting);
    PropertyMap.SetAt(Name, Value);

	Value.Format(_T("%f"), CRegData::UtmFalseNorthing);
	Name =_T("UtmFalseNorthing");
	Desc = _T("UTM Zone False Northing");
    CPropertiesViewBar::AddStringItem(pSection, Name, Value, Desc, (int)PropertyIndexer::nUtmFalseNorthing);
    PropertyMap.SetAt(Name, Value);

	Value.Format(_T("%f"), CRegData::UtmCentralMeridian);
	Name =_T("UtmCentralMeridian");
	Desc = _T("UTM Grid Central Meridian");
    CPropertiesViewBar::AddStringItem(pSection, Name, Value, Desc, (int)PropertyIndexer::nUtmCentralMeridian);
    PropertyMap.SetAt(Name, Value);
    m_pMainWnd->SendMessage(WM_USER_ADDGROUP_PROPERTIES, 0, (LPARAM)pSection);

	Name = _T("Mapping");
    pSection = CPropertiesViewBar::AddSection(Name);

	Name =_T("Projection Reference(EPSG)");
    Value = CRegData::EPSGRef;
	Desc = _T("EPSG Projection Code");
    CPropertiesViewBar::AddCustomItem(pSection, Name, Value, Desc, (int)PropertyIndexer::nEPSGCode);
    PropertyMap.SetAt(Name, Value);

	Name =_T("Projection WKT");
    Value = CRegData::WKT;
	Desc = _T("Projection in WKT format");
    CPropertiesViewBar::AddCustomItem(pSection, Name, Value, Desc, (int)PropertyIndexer::nWKTIndex);
    m_nWKTIndex = PROPDATA::Index;
    PropertyMap.SetAt(Name, Value);
	
    Name =_T("Ellipsoid");
	Value = CRegData::Ellipsoid;
	Desc = _T("Reference Ellipsoid");
    CPropertiesViewBar::AddStringItem(pSection, Name, Value, Desc, (int)PropertyIndexer::nEllipsoid);
    PropertyMap.SetAt(Name, Value);

	Value.Format(_T("%f"), CRegData::MajorAxis);
	Name =_T("SemiMajorAxis");
	Desc = _T("Semi Major Axis");
    CPropertiesViewBar::AddStringItem(pSection, Name, Value, Desc, (int)PropertyIndexer::nMajorAxis);
    PropertyMap.SetAt(Name, Value);

	Value.Format(_T("%f"), CRegData::Flattening);
	Name =_T("InverseFlattening");
	Desc = _T("Inverse Flattening");
    CPropertiesViewBar::AddStringItem(pSection, Name, Value, Desc, (int)PropertyIndexer::nFlattening);
    PropertyMap.SetAt(Name, Value);
    m_pMainWnd->SendMessage(WM_USER_ADDGROUP_PROPERTIES, 0, (LPARAM)pSection);
#pragma endregion

#pragma region AutoCad Settings
	Name = _T("AutoCAD Settings for DXF Export");
    pSection = CPropertiesViewBar::AddSection(Name);
	Value = _T("10.0");
	Name =_T("BorderGap");
	Desc = _T("Border round AutoCad Drawing");
    CPropertiesViewBar::AddStringItem(pSection, Name, Value, Desc, (LPARAM)(int)PropertyIndexer::nBorderGap);
    PropertyMap.SetAt(Name, Value);
	Value = _T("OG//0807//2017//40");
	Name =_T("PlanNo");
	Desc = _T("Plan number of AutoCad Drawing");
    CPropertiesViewBar::AddStringItem(pSection, Name, Value, Desc, (LPARAM)(int)PropertyIndexer::nPlanNo);
    PropertyMap.SetAt(Name, Value);
	Value = _T("Kehinde O. A. Isijola");
	Name =_T("SurName");
	Desc = _T("Name of the Survey to be on Survey Plan AutoCad Drawing");
    CPropertiesViewBar::AddStringItem(pSection, Name, Value, Desc, (LPARAM)(int)PropertyIndexer::nSurName);
    PropertyMap.SetAt(Name, Value);
	Value = _T("XXXXX");
	Name =_T("RefPlanNo");
	Desc = _T("Reference Plan Number of the Survey Plan AutoCad Drawing");
    CPropertiesViewBar::AddStringItem(pSection, Name, Value, Desc, (LPARAM)(int)PropertyIndexer::nRefPlanNo);
    PropertyMap.SetAt(Name, Value);
	Value = _T("Principal Surveyor");
	Name =_T("Designation");
	Desc = _T("Official Designation of the Surveyor to be on AutoCad Drawing");
    CPropertiesViewBar::AddStringItem(pSection, Name, Value, Desc, (LPARAM)(int)PropertyIndexer::nDesignation);
    PropertyMap.SetAt(Name, Value);
	Value = _T("Kehinde O. A. Isijola");
	Name =_T("TitleOfSurvey");
	Desc = _T("Title of survey to be on AutoCad Drawing");
    CPropertiesViewBar::AddStringItem(pSection, Name, Value, Desc, (LPARAM)(int)PropertyIndexer::nSurName);
    PropertyMap.SetAt(Name, Value);
	Value = _T("Kehinde Isijola Avenue, Mowe");
	Name =_T("Locality");
	Desc = _T("Locality of survey to be on AutoCad Drawing");
    CPropertiesViewBar::AddStringItem(pSection, Name, Value, Desc, (LPARAM)(int)PropertyIndexer::nLocality);
    PropertyMap.SetAt(Name, Value);
	Value = _T("Obafemi//Owode Local Govt. Area");
	Name =_T("LGA");
	Desc = _T("Local Government Area of survey to be on AutoCad Drawing");
    CPropertiesViewBar::AddStringItem(pSection, Name, Value, Desc, (LPARAM)(int)PropertyIndexer::nLGA);
    PropertyMap.SetAt(Name, Value);
	Value = _T("Ogun");
	Name =_T("State//Province//Region");
	Desc = _T("State or Province or Region Of survey to be on AutoCad Drawing");
    CPropertiesViewBar::AddStringItem(pSection, Name, Value, Desc, (LPARAM)(int)PropertyIndexer::nStateProvinceRegion);
    PropertyMap.SetAt(Name, Value);
	Value = _T("01/05/2019");
	Name =_T("DateOfSurvey");
	Desc = _T("Date Of survey to be on AutoCad Drawing");
    CPropertiesViewBar::AddCustomItem(pSection, Name, Value, Desc, (LPARAM)(int)PropertyIndexer::nDateOfSurvey);
    PropertyMap.SetAt(Name, Value);
	Value = _T("500");
	Name =_T("Scale 1:");
	Desc = _T("Scale Of  AutoCad Drawing");
    GOptions.RemoveAll();
    for(int iScale = 1; iScale < 20; iScale++)
        {
        CString s = i2s(500*iScale);
        GOptions.Add(s);
        }
    CPropertiesViewBar::AddOptionsItem(pSection, Name, Value, Desc, GOptions, (LPARAM)(int)PropertyIndexer::nScale);
    PropertyMap.SetAt(Name, Value);
	Value = _T("2.0");
	Name =_T("dbTextSize");
	Desc = _T("Distance and bearing text size");
    CPropertiesViewBar::AddStringItem(pSection, Name, Value, Desc, (LPARAM)(int)PropertyIndexer::ndbTextSize);
    PropertyMap.SetAt(Name, Value);
	Value = _T("1.2");
	Name =_T("beaconIdTextSize");
	Desc = _T("BeaconId text size");
    CPropertiesViewBar::AddStringItem(pSection, Name, Value, Desc, (LPARAM)(int)PropertyIndexer::nbeaconIdTextSize);
    PropertyMap.SetAt(Name, Value);
	Value = _T("1.2");
	Name =_T("coordTextSize");
	Desc = _T("Coordinates text size");
    CPropertiesViewBar::AddStringItem(pSection, Name, Value, Desc, (LPARAM)(int)PropertyIndexer::ncoordTextSize);
    PropertyMap.SetAt(Name, Value);
	Value = _T("1.5");
	Name =_T("PlanNoTextSize");
	Desc = _T("Plan Number text size");
    CPropertiesViewBar::AddStringItem(pSection, Name, Value, Desc, (LPARAM)(int)PropertyIndexer::nPlanNoTextSize);
    PropertyMap.SetAt(Name, Value);
	Value = _T("1.5");
	Name =_T("SurNameTextSize");
	Desc = _T("Text size for Surveyor's Name");
    CPropertiesViewBar::AddStringItem(pSection, Name, Value, Desc, (LPARAM)(int)PropertyIndexer::nSurNameTextSize);
    PropertyMap.SetAt(Name, Value);
	Value = _T("1.5");
	Name =_T("DateTextSize");
	Desc = _T("Text size for Date Of Survey");
    CPropertiesViewBar::AddStringItem(pSection, Name, Value, Desc, (LPARAM)(int)PropertyIndexer::nDateTextSize);
    PropertyMap.SetAt(Name, Value);
	Value = _T("1.5");
	Name =_T("TitleTextSize");
	Desc = _T("Text size for Title Of Survey");
    CPropertiesViewBar::AddStringItem(pSection, Name, Value, Desc, (LPARAM)(int)PropertyIndexer::nTitleTextSize);
    PropertyMap.SetAt(Name, Value);
	Value = _T("1.5");
	Name =_T("TitleBuddyTextSize");
	Desc = _T("Text size for texts associate with Title Of Survey");
    CPropertiesViewBar::AddStringItem(pSection, Name, Value, Desc, (LPARAM)(int)PropertyIndexer::nTitleBuddyTextSize);
    PropertyMap.SetAt(Name, Value);
	Value = _T("1.2");
	Name =_T("OrientTextSize");
	Desc = _T("North Point Orientation Text Size");
    CPropertiesViewBar::AddStringItem(pSection, Name, Value, Desc, (LPARAM)(int)PropertyIndexer::nOrientTextSize);
    PropertyMap.SetAt(Name, Value);
	Value = _T("1.0");
	Name =_T("ScaleTextSize");
	Desc = _T("Graphic Scale Text Size");
    CPropertiesViewBar::AddStringItem(pSection, Name, Value, Desc, (LPARAM)(int)PropertyIndexer::nScaleTextSize);
    PropertyMap.SetAt(Name, Value);
	Value = _T("1.0");
	Name =_T("BlockPlotTextSize");
	Desc = _T("Block And Plot Notation Text Size");
    CPropertiesViewBar::AddStringItem(pSection, Name, Value, Desc, (LPARAM)(int)PropertyIndexer::nBlockPlotTextSize);
    PropertyMap.SetAt(Name, Value);
	Value = _T("1.2");
	Name =_T("OrPlanItemsTextSize");
	Desc = _T("Text Size of Other Plan Items of drawing");
    CPropertiesViewBar::AddStringItem(pSection, Name, Value, Desc, (LPARAM)(int)PropertyIndexer::nOrPlanItemsTextSize);
    PropertyMap.SetAt(Name, Value);
	Value = _T("1.2");
	Name =_T("AreaListingTextSize");
	Desc = _T("Text Size of Area Listing of drawing");
    CPropertiesViewBar::AddStringItem(pSection, Name, Value, Desc, (LPARAM)(int)PropertyIndexer::nAreaListingTextSize);
    PropertyMap.SetAt(Name, Value);
	Value = _T("1.0");
	Name =_T("AreaTextSize");
	Desc = _T("Text Size of Area Within Plots of drawing");
    CPropertiesViewBar::AddStringItem(pSection, Name, Value, Desc, (LPARAM)(int)PropertyIndexer::nAreaTextSize);
    PropertyMap.SetAt(Name, Value);
	Value = _T("50");
	Name =_T("GridIntervalY");
	Desc = _T("Grid Interval in Y direction of drawing");
    CPropertiesViewBar::AddStringItem(pSection, Name, Value, Desc, (LPARAM)(int)PropertyIndexer::nGridIntervalY);
    PropertyMap.SetAt(Name, Value);
	Value = _T("50");
	Name =_T("GridIntervalX");
	Desc = _T("Grid Interval in X direction of drawing");
    CPropertiesViewBar::AddStringItem(pSection, Name, Value, Desc, (LPARAM)(int)PropertyIndexer::nGridIntervalX);
    PropertyMap.SetAt(Name, Value);
	Value = _T("0.8");
	Name =_T("PointStyle");
	Desc = _T("AutoCad Point Style for BeaconId Points");
    CPropertiesViewBar::AddStringItem(pSection, Name, Value, Desc, (LPARAM)(int)PropertyIndexer::nPointStyle);
    PropertyMap.SetAt(Name, Value);
	Value = _T("m");
	Name =_T("DistanceUnit");
	Desc = _T("Unit Of Measure of drawing");
    GOptions.RemoveAll();
    GOptions.Add(_T("m"));
    GOptions.Add(_T("cm"));
    GOptions.Add(_T("km"));
    GOptions.Add(_T("ft"));
    GOptions.Add(_T("yard"));
    CPropertiesViewBar::AddOptionsItem(pSection, Name, Value, Desc, GOptions, (LPARAM)(int)PropertyIndexer::nDistanceUnit);
    PropertyMap.SetAt(Name, Value);
	Value = _T("0");
	Name =_T("VergePlot");
    PropertyMap.SetAt(Name, Value);
	Value = _T("0.3");
	Name =_T("VergeGap");
    PropertyMap.SetAt(Name, Value);

	Value = _T("Times New Roman");
	Name = _T("textFont");
	PropertyMap.SetAt(Name, Value);

	m_pMainWnd->SendMessage(WM_USER_ADDGROUP_PROPERTIES, 0, (LPARAM)pSection);
#pragma endregion

}
void CTopoGraphicxGISApp::ReadServerRD(void)
{// function to be executed through on idle msg

//	CString url = _T("http://isurvey.com.ng/assets/_core/doc/ClientList.txt");
	CString filename =_T("TopoRegUsers.txt");
	CDownload dl;
	CString  filepath;
	AccessCode = GetProfileString(TEXT("TopoGraphicxCode"), TEXT("AccessCode"),_T(""));
	m_RegisteredOwner = GetProfileString(TEXT("Settings"), TEXT("RegisteredOwner"),_T(""));

	int ll = dl.GetCurDir(filepath);
	filepath += filename;
	int ret = dl.downloadByRecord(filepath, AccessCode, m_RegisteredOwner);
	if( ret == 1)
	{
		AfxMessageBox(_T("Download Not Complete\nWill use resident data"));
		WriteProfileString(TEXT("TopoGraphicxCode"), TEXT("AccessCode"), _T(""));
	}
	else if( ret == 2)
	{
	//	pApp->WriteProfileInt(TEXT("TopoGraphicxCode"), TEXT("UserFilePos"), ftell(m_pStream));
		return;
	}
	else if( ret == 0)
	{
		return;
	}

	/*
	FILE* m_pStream;
	CTopoGraphicxGISApp* pApp = (CTopoGraphicxGISApp*)AfxGetApp();
	UINT iFilePos = pApp->GetProfileInt(TEXT("TopoGraphicxCode"), TEXT("UserFilePos"), 0);

// read the user file (from online) and get access code
	if ((m_pStream = fopen((const char *)filepath.GetBuffer(), "r")) == NULL) 
	{
		int ret = filepath.LoadString(CG_IDS_FILE_ABSENT);
		return;
	} 
	else
	{
		bool stop = true;
		CStringArray strArray; 
		strArray.SetSize(7);

		if (fseek(m_pStream, iFilePos, SEEK_SET) != 0) 
		{
			AfxMessageBox(CG_IDP_FILE_CORRUPT);
			return;
		}

		while(stop)
		{
			for(int i = 0; i < 7; i++)
			{
				stop = GetNextString(userDetails, m_pStream);
				userDetails.Remove('*');
				strArray[i] = userDetails;
			}
//		m_Legal = false;
			userName = strArray[1];
			userId=strArray[0];
			l1 = userId.Compare(AccessCode)==0;// Compare AccessCode
			l2 = m_RegisteredOwner.Compare(userName)==0;// UserName
				if( (m_Legal = l1 & l2) )
					stop = false;
		}// if not invalidate registry immediately
	}
		pApp->WriteProfileString(TEXT("TopoGraphicxCode"), TEXT("AccessCode"), _T(""));
		pApp->WriteProfileInt(TEXT("TopoGraphicxCode"), TEXT("UserFilePos"), ftell(m_pStream));
		fclose(m_pStream);*/
}

void CTopoGraphicxGISApp::DownloadUsersFile()
{
	if(!m_urldownloading)
	{
		m_urldownloading = new CUrlFileDlg;
		m_urldownloading->ShowWindow(SW_HIDE);	
	}
	else
	{
		if(!m_urldownloading->IsWindowVisible())
			m_urldownloading->ShowWindow(SW_SHOWNORMAL);	

	}

}
void CTopoGraphicxGISApp::SetGrid() 
{
      //  OnProjectionSetparameters();

//	SetProjectiongrid();
}

void CTopoGraphicxGISApp::OnInteroption() 
{
	// TODO: Add your command handler code here
	COptionDlg dlg;
	dlg.m_nDiameter = m_nDiameter;
	dlg.m_nInterpolater = m_nInterpolater;

	if(dlg.DoModal() == IDOK) {
		m_nDiameter = dlg.m_nDiameter;
		m_nInterpolater = dlg.m_nInterpolater;
	}
}
void CTopoGraphicxGISApp::CreateACADDXF(CMSFlexGrid* grid, int iStart, int iEnd, BOOL csvFormat)
{
	DataTable^ dataTable = gcnew DataTable();
	DataRow^ row;
	// get ready to convert CMapStringToString object to System::Collections::Generic::Dictionary objet
	Dictionary<String^, Object^>^ objectList = gcnew Dictionary<String^, Object^>;

#pragma region AutoCAD Settings
	ArrayList^ tpArray = gcnew ArrayList();
	for (int i = 0; i < PropertyMap.GetCount(); i++)
	{
		POSITION pos;
		CString key;
		CString str;

		// Iterate through the entire map, dumping both key and object(CString). 
		for (pos = PropertyMap.GetStartPosition(); pos != NULL;)
		{
			PropertyMap.GetNextAssoc(pos, key, str);
			String^ Key = gcnew String (key);
			String^ o = gcnew String (str);
		//	Object^ o = gcnew Object();
		//	o = gcnew (System::String^)(str);
			objectList->Add(Key, o);
		}
	}
/*
    CMapStringToString::CPair *pCurVal = PropertyMap.PLookup(_T("BorderGap"));
    tpArray->Add(gcnew String(pCurVal->value));

    pCurVal = PropertyMap.PLookup(_T("PlanNo"));
    tpArray->Add(gcnew String(pCurVal->value));
//	s = gcnew System::String(GetString(_T("PlanNo"), _T("")));
//	tpArray->Add(s);
    pCurVal = PropertyMap.PLookup(_T("SurName"));
    tpArray->Add(gcnew String(pCurVal->value));
//	s = gcnew System::String(GetString(_T("SurName"), _T("Kehinde O. Isijola, B.SC(Hons), M.SC, FNIS")));
//	tpArray->Add(s);
    pCurVal = PropertyMap.PLookup(_T("TitleOfSurvey"));
    tpArray->Add(gcnew String(pCurVal->value));
//	s = gcnew System::String(GetString(_T("TitleOfSurvey"), _T("Kehinde O. A. Isijola")));
//	tpArray->Add(s);
    pCurVal = PropertyMap.PLookup(_T("Locality"));
    tpArray->Add(gcnew String(pCurVal->value));
//	s = gcnew System::String(GetString(_T("Locality"), _T("Mowe")));
//	tpArray->Add(s);
    pCurVal = PropertyMap.PLookup(_T("LGA"));
    tpArray->Add(gcnew String(pCurVal->value));
//	s = gcnew System::String(GetString(_T("LGA"), _T("Obafemi//Owode Local Govt. Area")));
//	tpArray->Add(s);
    pCurVal = PropertyMap.PLookup(_T("State//Province//Region"));
    tpArray->Add(gcnew String(pCurVal->value));
//	s = gcnew System::String(GetString(_T("State//Province//Region"), _T("Ogun")));
//	tpArray->Add(s);
    pCurVal = PropertyMap.PLookup(_T("DateOfSurvey"));
    tpArray->Add(gcnew String(pCurVal->value));
//	s = gcnew System::String(GetString(_T("DateOfSurvey"), _T("")));
//	tpArray->Add(s);
	//	public float m_AreaListingTextSize = 1.2F;
    pCurVal = PropertyMap.PLookup(_T("Scale"));
    tpArray->Add(gcnew String(pCurVal->value));
//	s = gcnew System::String(GetString(_T("Scale"), _T("500")));
//	tpArray->Add(s);
    pCurVal = PropertyMap.PLookup(_T("dbTextSize"));
    tpArray->Add(gcnew String(pCurVal->value));
//	s = gcnew System::String(GetString(_T("dbTextSize"), _T("1.2")));
//	tpArray->Add(s);
    pCurVal = PropertyMap.PLookup(_T("beaconIdTextSize"));
    tpArray->Add(gcnew String(pCurVal->value));
//	s = gcnew System::String(GetString(_T("beaconIdTextSize"), _T("1.2")));
//	tpArray->Add(s);
    pCurVal = PropertyMap.PLookup(_T("coordTextSize"));
    tpArray->Add(gcnew String(pCurVal->value));
//	s = gcnew System::String(GetString(_T("coordTextSize"), _T("1.5")));
//	tpArray->Add(s);
    pCurVal = PropertyMap.PLookup(_T("PlanNoTextSize"));
    tpArray->Add(gcnew String(pCurVal->value));
//	s = gcnew System::String(GetString(_T("PlanNoTextSize"), _T("1.5")));
//	tpArray->Add(s);
    pCurVal = PropertyMap.PLookup(_T("SurNameTextSize"));
    tpArray->Add(gcnew String(pCurVal->value));
//	s = gcnew System::String(GetString(_T("SurNameTextSize"), _T("1.5")));
//	tpArray->Add(s);
    pCurVal = PropertyMap.PLookup(_T("DateTextSize"));
    tpArray->Add(gcnew String(pCurVal->value));
//	s = gcnew System::String(GetString(_T("DateTextSize"), _T("1.5")));
//	tpArray->Add(s);
    pCurVal = PropertyMap.PLookup(_T("TitleTextSize"));
    tpArray->Add(gcnew String(pCurVal->value));
//	s = gcnew System::String(GetString(_T("TitleTextSize"), _T("2.0")));
//	tpArray->Add(s);
    pCurVal = PropertyMap.PLookup(_T("TitleBuddyTextSize"));
    tpArray->Add(gcnew String(pCurVal->value));
//	s = gcnew System::String(GetString(_T("TitleBuddyTextSize"), _T("1.5")));
//	tpArray->Add(s);
    pCurVal = PropertyMap.PLookup(_T("PointStyle"));
    tpArray->Add(gcnew String(pCurVal->value));
//	s = gcnew System::String(GetString(_T("PointStyle"), _T("0.8")));
//	tpArray->Add(s);
    pCurVal = PropertyMap.PLookup(_T("OrientTextSize"));
    tpArray->Add(gcnew String(pCurVal->value));
//	s = gcnew System::String(GetString(_T("OrientTextSize"), _T("1.2")));
//	tpArray->Add(s);
    pCurVal = PropertyMap.PLookup(_T("ScaleTextSize"));
    tpArray->Add(gcnew String(pCurVal->value));
//	s = gcnew System::String(GetString(_T("ScaleTextSize"), _T("1.0")));
//	tpArray->Add(s);
    pCurVal = PropertyMap.PLookup(_T("BlockPlotTextSize"));
    tpArray->Add(gcnew String(pCurVal->value));
//	s = gcnew System::String(GetString(_T("BlockPlotTextSize"), _T("1.0")));
//	tpArray->Add(s);
    pCurVal = PropertyMap.PLookup(_T("GridIntervalY"));
    tpArray->Add(gcnew String(pCurVal->value));
//	s = gcnew System::String(GetString(_T("GridIntervalY"), _T("50.0")));
//	tpArray->Add(s);
    pCurVal = PropertyMap.PLookup(_T("GridIntervalX"));
    tpArray->Add(gcnew String(pCurVal->value));
//	s = gcnew System::String(GetString(_T("GridIntervalX"), _T("50.0")));
//	tpArray->Add(s);
    pCurVal = PropertyMap.PLookup(_T("ShowArea"));
    tpArray->Add(gcnew String(pCurVal->value));
//	s = gcnew System::String(i2s(GetInt(_T("ShowArea"), 1)));
//	tpArray->Add(s);
    pCurVal = PropertyMap.PLookup(_T("AreaListingTextSize"));
    tpArray->Add(gcnew String(pCurVal->value));
//	s = gcnew System::String(GetString(_T("AreaListingTextSize"), _T("1")));
//	tpArray->Add(s);
    pCurVal = PropertyMap.PLookup(_T("AreaTextSize"));
    tpArray->Add(gcnew String(pCurVal->value));
//	s = gcnew System::String(GetString(_T("AreaTextSize"), _T("1")));
//	tpArray->Add(s);
    pCurVal = PropertyMap.PLookup(_T("OrPlanItemsTextSize"));
    tpArray->Add(gcnew String(pCurVal->value));
//	s = gcnew System::String(GetString(_T("OrPlanItemsTextSize"), _T("1.2")));
//	tpArray->Add(s);
    pCurVal = PropertyMap.PLookup(_T("RefPlanNo"));
    tpArray->Add(gcnew String(pCurVal->value));
//	s = gcnew System::String(GetString(_T("RefPlanNo"), _T("XXXXXXX")));
//	tpArray->Add(s);
    pCurVal = PropertyMap.PLookup(_T("Designation"));
    tpArray->Add(gcnew String(pCurVal->value));
//	s = gcnew System::String(GetString(_T("Designation"), _T("Surveyor")));
//	tpArray->Add(s);
    pCurVal = PropertyMap.PLookup(_T("DistanceUnit"));
    tpArray->Add(gcnew String(pCurVal->value));
//	s = gcnew System::String(GetString(_T("DistanceUnit"), _T("m")));
//	tpArray->Add(s);
    pCurVal = PropertyMap.PLookup(_T("CoordinatesOrigin"));
    tpArray->Add(gcnew String(pCurVal->value));
//	s = gcnew System::String(GetString(_T("CoordinatesOrigin"), _T("UTM Zone31")));
//	tpArray->Add(s);
    pCurVal = PropertyMap.PLookup(_T("SurveyorsAdd"));
    tpArray->Add(gcnew String(pCurVal->value));
    pCurVal = PropertyMap.PLookup(_T("VergerPlot"));
    tpArray->Add(gcnew String(pCurVal->value));
    pCurVal = PropertyMap.PLookup(_T("VergeGap"));
    tpArray->Add(gcnew String(pCurVal->value));
	*/
#pragma endregion

for (int i = 0; i < grid->GetCols(); i++)
{
	// Create first column and add to the DataTable.
	String^ ColName = gcnew String(grid->GetTextMatrix(0L,i));
	DataColumn^ column = gcnew DataColumn(ColName);
	column->DataType = System::Type::GetType("System.String");
	column->AutoIncrement = false;
	column->Caption = ColName;
	column->ReadOnly = true;
	column->Unique = false;
	// Add the column to the DataColumnCollection.
	dataTable->Columns->Add(column);

 }


for (int r = 0; r < grid->GetRows(); r++)
	{
		row = dataTable->NewRow();
		for (int c = 0; c < grid->GetCols(); c++)
		{

			String^ ColName = gcnew System::String(grid->GetTextMatrix(0L, c));
			System::String^ str = gcnew System::String(grid->GetTextMatrix(r, c));
			row[ColName] = str;
		}
		dataTable->Rows->Add(row);
	}


	Form1^ frm = gcnew Form1();
	int AutoCadVersion = 8;
	if (frm->ShowDialog() == System::Windows::Forms::DialogResult::OK)
	{
		AutoCadVersion = frm->m_selectedIndex;
	}

	ArrayList^ NotesOnPlan = gcnew ArrayList();

	//kicDxfDoc::NotePad np = new NotePad();
	//if (np.ShowDialog() == DialogResult.OK)
	//{
	//	NotesOnPlan = np.m_strNotes;
	//}

    kicDxfDoc::AutoCadHeader ah = AutoCadHeader(64, AutoCadVersion, 0.8, true);
    
	if (AutoCadVersion > 4)
	{
		Program^ dxf = gcnew Program();
		dxf->WriteAutoCadDXF(dataTable, iStart, iEnd, objectList, ah, NotesOnPlan, false);
	}
	else
	{
		CreateACADDXF(grid, iStart, iEnd);

	}

}

void CTopoGraphicxGISApp::UpdateRtfFile(CMSFlexGrid* grid, int iStart, int iEnd)
{
	DataTable^ dataTable = gcnew DataTable();
	DataRow^ row;

#pragma region Columns Definitions

	for( int col = 0; col < grid->GetCols(); col++)
		{ 
	// Create columns and add to the DataTable.
		System::String^ str = gcnew System::String(grid->GetTextMatrix(0, col));
		DataColumn^ column = gcnew DataColumn(str);
		column->DataType = System::Type::GetType("System.String");
		column->AutoIncrement = false;
		column->Caption = str;
		column->ReadOnly = true;
		column->Unique = false;
	// Add the column to the DataColumnCollection.
		dataTable->Columns->Add(column);
    }


	for (int i = 0; i < grid->GetRows(); i++)
	{
		row = dataTable->NewRow();
		for (int i = 0; i < grid->GetCols(); i++)
		{
			System::String^ str = gcnew System::String(grid->GetTextMatrix(i, i));
			row[i] = str;
		}
		dataTable->Rows->Add(row);
	}
#pragma endregion
#pragma region InsertTableInRichTextBox
	String^ FILE_PATH = gcnew System::String(GetRtfFile());
	int width = 1000;
	StringBuilder^ sringTableRtf = gcnew StringBuilder();

	//beginning of rich text format,dont customise this begining line 

	sringTableRtf->Append("{\rtf1 ");

	//create rows with cells each 
	int cellwidth;

	//Start the Row 
	sringTableRtf->Append("\trowd");

	//Populate the Table header from DataTable column headings.

	for (int j = 0; j < dataTable->Columns->Count; j++)
	{ //A cell with width 1000. 
		sringTableRtf->Append("\\cellx" + ((j + 1)* width).ToString());

		if (j == 0)
			sringTableRtf->Append("\\intbl  " + dataTable->Columns[j]->ColumnName);
		else
			sringTableRtf->Append("\\cell   " + dataTable->Columns[j]->ColumnName);
	}
	//Add the table header row 
	sringTableRtf->Append("\\intbl \\cell \\row");
	//oop to populate the table cell data from DataTable 

	for (int i = 0; i < dataTable->Rows->Count; i++)
	{ //Start the Row 
		DataRow^ row = dataTable->Rows[i];

		sringTableRtf->Append("\\trowd");

		for (int j = 0; j < dataTable->Columns->Count; j++)
		{
			cellwidth = (j + 1)* width;
			//A cell with width 1000. 
			sringTableRtf->Append("\\cellx" + cellwidth.ToString());

			if (j == 0)
				sringTableRtf->Append("\\intbl" + row[j]);
			else
				sringTableRtf->Append("\\cell" + row[j]);

		}
		//Insert data row 
		sringTableRtf->Append("\\intbl \\cell \\row");
	}

	sringTableRtf->Append("\\pard");
	sringTableRtf->Append("}");

	RichTextBox^ richTextBox1 = gcnew RichTextBox();
	RichTextBox^ richTextBox2 = gcnew RichTextBox();
    richTextBox1->LoadFile(FILE_PATH, System::Windows::Forms::RichTextBoxStreamType::RichText);
	String^ NL = System::Environment::NewLine;

	System::Drawing::Color^ color = richTextBox1->SelectionColor;
	System::Drawing::Font^ font = richTextBox1->SelectionFont;
	richTextBox1->DetectUrls = true;
	richTextBox1->SelectionFont = gcnew System::Drawing::Font("Verdana", 10, System::Drawing::FontStyle::Regular);
	richTextBox1->SelectionColor = Color::Red;

	richTextBox2->Clear();
	richTextBox2->Rtf = sringTableRtf->ToString();

	// put original text after
	//      richTextBox1.DetectUrls = false;
	richTextBox1->SelectionFont = font;
	richTextBox1->SelectionColor = (Color)color;
	richTextBox1->Select(richTextBox1->TextLength, 0);
	richTextBox1->SelectedRtf = richTextBox2->Rtf;

    richTextBox1->SaveFile(FILE_PATH, System::Windows::Forms::RichTextBoxStreamType::RichText);
#pragma endregion
}
void CTopoGraphicxGISApp::UpdateRtfFile(CStringArray strTexts)
{
	ArrayList^ texts = gcnew ArrayList();
	for (int i = 0; i < strTexts.GetCount(); i++)
		texts->Add(gcnew System::String(strTexts[i]));

	String^ FILE_PATH = gcnew System::String(GetRtfFile());
	RichTextBox^ richTextBox1 = gcnew RichTextBox();
	RichTextBox^ richTextBox2 = gcnew RichTextBox();
    richTextBox2->LoadFile(FILE_PATH, System::Windows::Forms::RichTextBoxStreamType::RichText);
	String^ NL = System::Environment::NewLine;

	System::Drawing::Color^ color = richTextBox1->SelectionColor;
	System::Drawing::Font^ font = richTextBox1->SelectionFont;
	richTextBox1->Clear();
	richTextBox1->DetectUrls = true;
	richTextBox1->SelectionFont = gcnew System::Drawing::Font("Verdana", 10, System::Drawing::FontStyle::Regular);
	richTextBox1->SelectionColor = Color::Red;

	for(int i = 0; i < texts->Count; i++)
	{
		richTextBox1->AppendText(texts[i] + NL);
		// Add Line Feed (if you want one)
	}
	// put original text after
	//      richTextBox1.DetectUrls = false;
	richTextBox1->SelectionFont = font;
	richTextBox1->SelectionColor = (Color)color;
	richTextBox1->Select(richTextBox1->TextLength, 0);
	richTextBox1->SelectedRtf = richTextBox2->Rtf;

    richTextBox1->SaveFile(FILE_PATH, System::Windows::Forms::RichTextBoxStreamType::RichText);
}
CString CTopoGraphicxGISApp::GetRtfFile()
{
	// get file dialog to open the data file
	DWORD dwFlags = OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT | OFN_EXPLORER | OFN_CREATEPROMPT | OFN_NOCHANGEDIR;

	CFileDialog  myFileDlg(true, _T("rtf"), _T("Report.rtf"), dwFlags, _T("Report Files (*.rtf)|*.rtf|Text Files (*.txt)|*.txt|All Files (*.*)|*.*||"));
	myFileDlg.m_ofn.lpstrTitle = _T("Opening Report File");

	myFileDlg.DoModal();
	return myFileDlg.GetPathName();
}

void CTopoGraphicxGISApp::SetWProj(void)
    {
    }
void CTopoGraphicxGISApp::OpenMapLayout(CDMap *map)
{
	CMapPrintDoc *pLoutDoc = (CMapPrintDoc*)m_pLoutTemplate->OpenDocumentFile(NULL);
//	if (pLoutDoc)
//		pLoutDoc->m_loutMap = map;

}

void CTopoGraphicxGISApp::OnDocCoordlisting()
{
	// Member of document Template, requires simple procedure
	m_pListTemplate->OpenDocumentFile(NULL);

	// TODO: Add your command handler code here
}

void CTopoGraphicxGISApp::OnDocDrawing()
{
	// Member of document Template, requires simple procedure
	m_pTopoTemplate->OpenDocumentFile(NULL);
    m_bItsMapView = true;
	// TODO: Add your command handler code here
}

void CTopoGraphicxGISApp::OnDocReport()
{
	// TODO: Add your command handler code here
     m_pPadDocTemplate->OpenDocumentFile(NULL);
	 ((CMainFrame*)m_pMainWnd)->MakeCategoryActive(12);
}

void CTopoGraphicxGISApp::OnDocHeighting()
{
	m_pLevelTemplate->OpenDocumentFile(NULL, TRUE, TRUE);
	//	CLevelDoc *pLevelDoc = static_cast<CLevelDoc*>(m_pLevelTemplate->CreateNewDocument());
	// 		pLevelDoc->SetTitle(_T("Height.hdf"));
	//   CFrameWnd* pFrame = m_pLevelTemplate->CreateNewFrame(pLevelDoc, NULL);
		// TODO: Add your command handler code here
	//		m_pLevelTemplate->InitialUpdateFrame(pFrame, pLevelDoc);
}

void CTopoGraphicxGISApp::OnDocInternet()
{
	m_pHomeieTemplate->OpenDocumentFile(NULL, TRUE, TRUE);
}


void CTopoGraphicxGISApp::OnDocAstronomy()
{
      m_pAstroTemplate->OpenDocumentFile(NULL, TRUE, TRUE);
// TODO: Add your command handler code here
}

void CTopoGraphicxGISApp::OnDocFees()
{
     m_pFeesTemplate->OpenDocumentFile(NULL, TRUE, TRUE);
}

void CTopoGraphicxGISApp::OnDocSurface()
{
	m_pPadDocTemplate->OpenDocumentFile(NULL, TRUE, TRUE);
	// TODO: Add your command handler code here
}

void CTopoGraphicxGISApp::OnDocPrint()
    {
	 m_pLoutTemplate->OpenDocumentFile(NULL, TRUE, TRUE);
	 ((CMainFrame*)m_pMainWnd)->MakeCategoryActive(4);
    }

void CTopoGraphicxGISApp::OnUpdateDocPrint(CCmdUI* pCmdUI)
    {
         pCmdUI->Enable(m_pDrawingView != NULL );
    }

void CTopoGraphicxGISApp::ZoomSettings()
{
    CMDIFrameWnd *pFrame = (CMDIFrameWnd*)AfxGetApp()->GetMainWnd();
    CMDIChildWnd *pChild = pFrame->MDIGetActive(); 

    // Get the active view attached to the active MDI child window.
    CTopoGraphicxGISView *pView = (CTopoGraphicxGISView*)pChild->GetActiveView();
    if(pView)// Send Message if Drawing
        {
         //   pView->SendMessage(WM_USER_ZOOMSETTINGS);
            pView->SendMessage(ID_MEASURING_SETTINGS);
            
        }

}

void CTopoGraphicxGISApp::ZoomDrawing(bool flag, int zoomIncreament)
{
    CMDIFrameWnd *pFrame = (CMDIFrameWnd*)AfxGetApp()->GetMainWnd();
    CMDIChildWnd *pChild = pFrame->MDIGetActive(); 

    // Get the active view attached to the active MDI child window.
    CTopoGraphicxGISView *pView = (CTopoGraphicxGISView*)pChild->GetActiveView();
    if(pView)// Send Message if Drawing
    {
        pView->SendMessage(WM_USER_ZOOMPERCENT, (WPARAM)flag, (LPARAM)zoomIncreament);
    }
}

        // Convert Roman numerals to an integer.
int CTopoGraphicxGISApp::RomanToArabic(CString roman)
        {
            // Initialize the letter map.
        if (myMap.IsEmpty() == 0)
            {
                myMap['I'] = 1;
                myMap['V'] =  5;
                myMap['X'] =  10;
                myMap['L'] =  50;
                myMap['C'] =  100;
                myMap['D'] =  500;
                myMap['M'] =  1000;
            }

            if (roman.GetLength() == 0) return 0;
            roman = roman.MakeUpper();

            // See if the number begins with (.
            if (roman[0] == '(')
            {
                // Find the closing parenthesis.
            int pos = roman.ReverseFind(')');

                // Get the value inside the parentheses.
            CString part1 = roman.Mid(1, pos - 1);
            CString part2 = roman.Mid(pos + 1); part2 = part2.Left(part2.GetLength() - 1);
                return 1000 * RomanToArabic(part1) + RomanToArabic(part2);
            }


            CMyMap pCurVal;

            // The number doesn't begin with (.
            // Convert the letters' values.
            int total = 0;
            int last_value = 0;
            for (int i = roman.GetLength() - 1; i >= 0; i--)
            {
                  int new_value = myMap.PLookup(i)->value;

                // See if we should add or subtract.
                if (new_value < last_value)
                    total -= new_value;
                else
                {
                    total += new_value;
                    last_value = new_value;
                }
            }


            // Return the result.
            return total;
        }
        // Convert Roman numerals to an integer.
CString  CTopoGraphicxGISApp::ArabicToRoman(int arabic)
        {
        // Map digits to letters.

// See if it's >= 4000.
            if (arabic >= 4000)
            {
                // Use parentheses.
                int thou = arabic / 1000;
                arabic %= 1000;
                return _T("(") + ArabicToRoman(thou) + _T(")") +
                    ArabicToRoman(arabic);
            }

            // Otherwise process the letters.
            CString result("");

            // Pull out thousands.
            int num;
            num = arabic / 1000;
            result += CString(ThouLetters[num]);
            arabic %= 1000;

            // Handle hundreds.
            num = arabic / 100;
            result += CString(HundLetters[num]);
            arabic %= 100;

            // Handle tens.
            num = arabic / 10;
            result += CString(TensLetters[num]);
            arabic %= 10;

            // Handle ones.
            result += CString(OnesLetters[arabic]);
            return result;
        }
CString CTopoGraphicxGISApp::IndexToColumn(int index, bool Cap)
        {
            if (index <= 0)
                throw gcnew System::IndexOutOfRangeException("index must be a positive number");

            CString s(Cap ? CapitalLetters[index - 1]: SmallLetters[index - 1]);
             if (index <= ColumnBase)
               return s;

            StringBuilder sb("");
            sb.Append(' ', DigitMax);
            int current = index;
            int offset = DigitMax;
            while (current > 0)
            {
            sb[--offset] = Cap ? CapitalLetters[--current % ColumnBase] : SmallLetters[--current % ColumnBase];
                current /= ColumnBase;
            }
            sb.ToString(offset, DigitMax - offset);
            return sb.ToString();
        }

void CTopoGraphicxGISApp::OnSettingsReferenceellipsoid()
{
	CRefEllipsoid refell;
	if (refell.DoModal() == IDOK)
	{
        CMainFrame *pWnd = (CMainFrame*)GetMainWnd();
        CString Value;    
		m_Ellipsoid = refell.GetName();
		m_MajorAxis = refell.GetSemiMajorAxis();
		m_Flattening = refell.GetFlattening();
        pWnd->SendMessage(WM_USER_UPDATEPROPERTYITEM, (WPARAM)m_Ellipsoid.GetBuffer(), (LPARAM)(int)PropertyIndexer::nEllipsoid);
  	    Value.Format(_T("%f"), m_MajorAxis);
        pWnd->SendMessage(WM_USER_UPDATEPROPERTYITEM, (WPARAM)Value.GetBuffer(), (LPARAM)(int)PropertyIndexer::nMajorAxis);
  	    Value.Format(_T("%f"), m_Flattening);
        pWnd->SendMessage(WM_USER_UPDATEPROPERTYITEM, (WPARAM)Value.GetBuffer(), (LPARAM)(int)PropertyIndexer::nFlattening);
    

	}

}

int ColumnToIndex(CString s)
{
	// 27= AA = pow(26, i=1) + p=0 + pow(26, i=0) + p=0, p is zero based index of Digits
	// 28= AB = pow(26, i=1) + p=1 + pow(26,i=0) + p=0, i is zero based index of char string

	int index = 0;

	for (int i = s.GetLength() - 1; i >= 0; i--)
	{
		index += (int)pow(26, i) + CapitalLetters.Find(s[i]);

	}

	return index;

}

void CTopoGraphicxGISApp::CompressFile(CString fn, CString ZipFile)
{
	String^ myFn(gcnew System::String(fn));
	String^ myZipFile(gcnew System::String(ZipFile));

	FileStream^ zipToOpen = gcnew System::IO::FileStream(myZipFile, FileMode::Open);
	{
		ZipArchive^ archive = gcnew ZipArchive(zipToOpen, ZipArchiveMode::Create);
		{
			ZipArchiveEntry^ readmeEntry = archive->CreateEntry(myFn);
			StreamWriter^ writer = gcnew StreamWriter(readmeEntry->Open());
			{
				writer->WriteLine("Information about this package.");
				writer->WriteLine("========================");
			}
		}
	}
}
#pragma endregion CTopoGraphicxGISApp

//}





