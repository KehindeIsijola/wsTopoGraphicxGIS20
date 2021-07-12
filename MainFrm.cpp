//namespace TopoGraphicxGIS {

// MainFrm.cpp : implementation of the CMainFrame class
//

#include "stdafx.h"
#include "TopoGraphicxGIS.h"
#include "tpms\tpms.h"
#include "tpms\resource.h"
#include "UserDefines.h"
#include "AppComponents.h"
#include "MainFrm.h"
#include <wininet.h>
#include "GeoReferenceDlg.h"
#include "TopoGraphicxGISView.h"
#include "ExternalTools.h"
#pragma warning(disable : 4244) /* Ignore warnings for types macro redefinition */

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

class CTopoGraphicxGISView;

// CMainFrame
#define UM_RECALCLAYOUT (WM_USER + 101)

IMPLEMENT_DYNAMIC(CMainFrame, CMDIFrameWndEx)

const int  iMaxUserToolbars = 10;
const UINT uiFirstUserToolBarId = AFX_IDW_CONTROLBAR_FIRST + 40;
const UINT uiLastUserToolBarId = uiFirstUserToolBarId + iMaxUserToolbars - 1;

BEGIN_MESSAGE_MAP(CMainFrame, CMDIFrameWndEx)
	ON_WM_CHILDACTIVATE()
	ON_WM_MDIACTIVATE()
	ON_WM_SHOWWINDOW()
	ON_WM_COPYDATA()
	ON_WM_SYSCOMMAND()
	ON_WM_CREATE()
	//	ON_WM_TIMER()
	ON_WM_LBUTTONDBLCLK()
	ON_MESSAGE(WM_USER_VIEWINPUTBOX, &CMainFrame::OnViewInputbox)
	ON_MESSAGE(WM_USER_KEYBOARDMAP, &CMainFrame::OnHelpKeyboardmap)
	ON_MESSAGE(ID_VIEW_INPUTBOX, &CMainFrame::OnViewInputbox)
	ON_UPDATE_COMMAND_UI(ID_INDICATOR_TIME, &CMainFrame::OnUpdateTime)
	ON_UPDATE_COMMAND_UI(ID_INDICATOR_DATE, &CMainFrame::OnUpdateDate)
	ON_COMMAND(ID_INDICATOR_POSITION, &CMainFrame::OnPos)
	ON_UPDATE_COMMAND_UI_RANGE(ID_INDICATOR_POSITIONXY, ID_INDICATOR_POSITIONLL, &CMainFrame::OnUpdatePos)
	ON_COMMAND(IDM_MAIL_ME, &CMainFrame::OnMailMe)
	// Global help commands
	ON_COMMAND(ID_HELP_FINDER, &CMDIFrameWndEx::OnHelpFinder)
	ON_COMMAND(ID_HELP, &CMDIFrameWndEx::OnHelp)
	ON_COMMAND(ID_CONTEXT_HELP, &CMDIFrameWndEx::OnContextHelp)
	ON_COMMAND(ID_DEFAULT_HELP, &CMDIFrameWndEx::OnHelpFinder)
	//	ON_COMMAND(ID_MDI_TABBED, OnMdiTabbed)
	//	ON_UPDATE_COMMAND_UI(ID_MDI_TABBED, OnUpdateMdiTabbed)
	ON_COMMAND(ID_WINDOW_MANAGER, &CMainFrame::OnWindowManager)
	ON_COMMAND(ID_VIEW_CUSTOMIZE, &CMainFrame::OnViewCustomize)
	ON_REGISTERED_MESSAGE(AFX_WM_CREATETOOLBAR, &CMainFrame::OnToolbarCreateNew)
	ON_COMMAND(ID_VIEW_WORKSPACE, &CMainFrame::OnViewWorkspace)
	ON_UPDATE_COMMAND_UI(ID_VIEW_WORKSPACE, &CMainFrame::OnUpdateViewWorkspace)
	ON_COMMAND(ID_VIEW_OUTPUT, &CMainFrame::OnViewOutput)
	ON_UPDATE_COMMAND_UI(ID_VIEW_OUTPUT, &CMainFrame::OnUpdateViewOutput)
	ON_COMMAND(ID_VIEW_PROPERTIES, &CMainFrame::OnViewProperties)
	ON_UPDATE_COMMAND_UI(ID_VIEW_PROPERTIES, &CMainFrame::OnUpdateViewProperties)
	ON_COMMAND(ID_VIEW_MAPPANE, &CMainFrame::OnViewMapPane)
	ON_UPDATE_COMMAND_UI(ID_VIEW_MAPPANE, &CMainFrame::OnUpdateViewMapPane)
	ON_COMMAND_RANGE(ID_VIEW_APPLOOK_WIN_2000, ID_VIEW_APPLOOK_WINDOWS_7, &CMainFrame::OnApplicationLook)
	ON_UPDATE_COMMAND_UI_RANGE(ID_VIEW_APPLOOK_WIN_2000, ID_VIEW_APPLOOK_WINDOWS_7, &CMainFrame::OnUpdateApplicationLook)
	ON_COMMAND(ID_VIEW_CAPTION_BAR, &CMainFrame::OnViewCaptionBar)
	ON_UPDATE_COMMAND_UI(ID_VIEW_CAPTION_BAR, &CMainFrame::OnUpdateViewCaptionBar)
	ON_COMMAND(ID_VIEW_FOLDERS, CMainFrame::OnViewFolders)
	ON_UPDATE_COMMAND_UI(ID_VIEW_FOLDERS, CMainFrame::OnUpdateViewFolders)
	ON_COMMAND(ID_VIEW_STARTPAGE, &CMainFrame::OnViewStartpage)
	ON_UPDATE_COMMAND_UI(ID_VIEW_STARTPAGE, &CMainFrame::OnUpdateViewStartpage)
	ON_COMMAND(ID_SETTING_PROJECTIONTARGET, &CMainFrame::OnSettingProjectiontarget)
	ON_UPDATE_COMMAND_UI(ID_SETTING_PROJECTIONTARGET, &CMainFrame::OnUpdateSettingProjectiontarget)
	ON_COMMAND(ID_SETTING_PROJECTIONSOURCE, &CMainFrame::OnSettingProjectionsource)
	ON_UPDATE_COMMAND_UI(ID_SETTING_PROJECTIONSOURCE, &CMainFrame::OnUpdateSettingProjectionsource)
	ON_COMMAND(ID_TOOLS_OPTIONS, &CMainFrame::OnOptions)
	ON_COMMAND(ID_TOOLS_GEOREFERENCER, &CMainFrame::OnToolsGeoreferencer)
	ON_COMMAND(ID_TOOLS_CALCULATOR, &CMainFrame::OnToolsCalculator)
	ON_COMMAND(ID_TOOLS_PROJECTION, &CMainFrame::OnToolsProjection)
	ON_COMMAND(ID_TOOLS_RTKLAUNCH, &CMainFrame::OnToolsRtklaunch)
	ON_COMMAND(ID_VIEW_INPUT, &CMainFrame::OnViewInputwindow)
	ON_UPDATE_COMMAND_UI(ID_VIEW_INPUT, &CMainFrame::OnUpdateViewInputwindow)
	ON_COMMAND(ID_ZOOM_BAR, &CMainFrame::OnSlider)
	ON_MESSAGE(WM_USER_GETINPUT, &CMainFrame::OnGetInput)
	ON_MESSAGE(WM_USER_ADDSTRINT2COMBO, &CMainFrame::OnAddStr2InputCombo)
	ON_MESSAGE(WM_USER_RESPONSE, &CMainFrame::OnGetResponse)
	ON_MESSAGE(WM_USER_ADD2DEFAULT, &CMainFrame::OnAdd2Default)
	ON_MESSAGE(WM_USER_MSGINPUT, &CMainFrame::OnMessageInput)
	ON_MESSAGE(WM_USER_RESPONSESIZE, &CMainFrame::OnGetResponseSize)
	ON_MESSAGE(WM_USER_SETCOMBOVISIBLE, &CMainFrame::OnSetInputComboVisibility)
	ON_MESSAGE(WM_USER_ADDGROUP_PROPERTIES, &CMainFrame::OnAddPropertyGroup)
	ON_MESSAGE(WM_USER_UPDATEPROPERTYITEM, &CMainFrame::OnUpdatePropertyItem)
	ON_MESSAGE(WM_USER_OPEN_MAPPANES, &CMainFrame::OnOpenMapPanes)
	ON_MESSAGE(WM_USER_TRANS_PLOT, &CMainFrame::OnTransPlot)
    ON_COMMAND(ID_EDIT_CUT, &CMainFrame::OnEditCut)
	ON_COMMAND_RANGE(ID_PANEL_SCALEBAR, ID_TOOLS_TILEPROVIDER, &CMainFrame::OnRibbonOptions)
	ON_COMMAND(ID_ZOOM_SETTINGS, &CMainFrame::OnZoomSettings)
	ON_COMMAND(ID_APP_SETTINGS, &CMainFrame::OnAppSettings)
	ON_COMMAND_RANGE(ID_GO_SENDMAIL, ID_USER_TOOL10, OnUserTooling)

	ON_COMMAND(ID_VIEW_MAPLEGEND, &CMainFrame::OnViewMaplegend)
	//ON_UPDATE_COMMAND_UI(ID_CHKVOICE, &CMainFrame::OnUpdateRibbonBtnVoiceInput)
	ON_COMMAND(ID_CHKVOICE, &CMainFrame::OnChkvoice)
	ON_UPDATE_COMMAND_UI(ID_CHKVOICE, &CMainFrame::OnUpdateChkvoice)
	ON_COMMAND(ID_CHKVOICE_INPUT, &CMainFrame::OnChkvoiceInput)
	ON_UPDATE_COMMAND_UI(ID_CHKVOICE_INPUT, &CMainFrame::OnUpdateChkvoiceInput)
	ON_UPDATE_COMMAND_UI(ID_VIEW_MAPLEGEND, &CMainFrame::OnUpdateViewMaplegend)
	ON_COMMAND(ID_EXTERNAL_TOOLS, &CMainFrame::OnExternalTools)
	ON_COMMAND(ID_CHK_TRAPRMOUSEDN, &CMainFrame::OnChkTraprmousedn)
	ON_UPDATE_COMMAND_UI(ID_CHK_TRAPRMOUSEDN, &CMainFrame::OnUpdateChkTraprmousedn)
	ON_UPDATE_COMMAND_UI(ID_CHKVOICE_INPUT, &CMainFrame::OnUpdateChkvoiceInput)
END_MESSAGE_MAP()

static UINT indicators[] =
{
	ID_SEPARATOR,           // status line indicator
	ID_INDICATOR_POSITION,
	ID_INDICATOR_CAPS,
	ID_INDICATOR_NUM,
	ID_INDICATOR_SCRL,
	ID_INDICATOR_TIME,
	ID_INDICATOR_DATE
};

// CMainFrame construction/destruction

CMainFrame::CMainFrame()
{
	// TODO: add member initialization code here
	theApp.m_nAppLook = theApp.GetInt(_T("ApplicationLook"), ID_VIEW_APPLOOK_VS_2008);
	m_pStartPage = NULL;
	//    m_nTimer = SetTimer(1, 20000, 0);
	CMFCPopupMenu::SetForceShadow(TRUE);

	m_bCanConvertControlBarToMDIChild = TRUE;
	m_ProjectionName = _T("Set Projection");
	/*
#pragma region PopulateProvidersCombo
	// Get the active view attached to the active MDI child window.
	CTopoGraphicxGISView* pView = (CTopoGraphicxGISView*)GetActiveView();
	ITilesPtr m_tiles;
	m_tiles.CreateInstance(__uuidof(Tiles));
	m_tiles = pView->m_map.get_Tiles();
	ITileProvidersPtr m_TileProviders;
	m_TileProviders.CreateInstance(__uuidof(TileProviders));
	m_TileProviders = m_tiles->Providers;
	CMFCRibbonComboBox* pComboBox = DYNAMIC_DOWNCAST(CMFCRibbonComboBox, m_wndRibbonBar.FindByID(ID_TOOLS_TILEPROVIDER));
	pComboBox->RemoveAllItems();
	for (int i = 0; i < m_TileProviders->Count; i++)
	{
		pComboBox->AddItem((_bstr_t)m_TileProviders->GetName(i));
	}
#pragma endregion
	*/
	m_bSettingSourceProj = true;
	m_bSettingTargetProj = true;
	m_ViewWorkSpace = true;
	m_ViewOutputWindow = true;
    m_ViewInputWindow = true;
    m_ViewLegendWindow = true;
	m_ViewStartPage = true;
	m_ViewFolders = true;
	m_ViewCaptionBar = true;
	m_ViewProperties = true;
	m_ViewMapPane = true;
	m_bCheckBoxVoice = FALSE;
	HWND m_RHandle = NULL;
	HWND m_DWHandle = NULL; // drawing
	m_XPos = _T("");
	m_YPos = _T("");
	m_strZone = _T("");
	m_XLat = _T("");
	m_YLon = _T("");
	m_ribButton = NULL;

	/*
vector<std::string> SpeechTexts = { "-- format",
"-- [text to recognize] | [text to display or execute] | [is text a command?]",
"-- simple text --",
"zero|0|0",
"one|1|0",
"two|2|0",
"three|3|0",
"number three|3|0",
"four|4|0",
"five|5|0",
"six|6|0",
"seven|7|0",
"eight|8|0",
"nine|9|0",
"ten|10|0",
"Degrees|°|0",
"Minutes|'|0",
"Seconds|\"|0",
"Point|.|0",
"Dot|.|0",
"Backspace|Backspace|0",
"First Row Select|FirstSelect|0",
"Second Row Select|SecondSelect|0",
"Select|Select|0",
"Space| |0",
"Enter|\r|0",
"Minus|-|0",
"Plus|+|0",
"Divide|\\|0",
"Times|*|0",
"A|a|0",
"B|b|0",
"C|c|0",
"D|d|0",
"E|e|0",
"G|g|0",
"H|h|0",
"I|i|0",
"J|j|0",
"K|k|0",
"L|l|0",
"M|m|0",
"N|n|0",
"O|o|0",
"p|p|0",
"Q|q|0",
"R|r|0",
"S|s|0",
"T|t|0",
"U|u|0",
"V|v|0",
"W|w|0",
"X|x|0",
"Y|y|0",
"Z|z|0",
"Cap A|A|0",
"Cap B|B|0",
"Cap C|C|0",
"Cap D|D|0",
"Cap E|E|0",
"Cap F|F|0",
"Cap G|G|0",
"Cap H|H|0",
"Cap I|I|0",
"Cap J|J|0",
"Cap K|K|0",
"Cap L|L|0",
"Cap M|M|0",
"Cap N|N|0",
"Cap O|O|0",
"Cap P|P|0",
"Cap Q|Q|0",
"Cap R|R|0",
"Cap S|S|0",
"Cap T|T|0",
"Cap U|U|0",
"Cap V|V|0",
"Cap W|W|0",
"Cap X|X|0",
"Cap Y|Y|0",
"Cap Z|Z|0",
"-- Parent Commands --",
"Column Left|ColumnLeft|2",
"Column Right|ColumnRight|2",
"Column zero|Column0|2",
"Column one|Column1|2",
"Column two|Column2|2",
"Column three|Column3|2",
"Column four|Column4|2",
"Column five|Column5|2",
"Column six|Column6|2",
"Column seven|Column7|2",
"Column eight|Column8|2",
"Point ID|Column0|2",
"Bearing|Column1|2",
"Northing|Column3|2",
"Easting|Column4|2",
"Height|Column5|2",
"Notes And Comments|Column6|2",
"Tag Comments|Column7|2",
"TitleCol|Column8|2",
"Row Up|RowUp|2",
"Row Down|Row Down|2",
"Row Minus|DelRow|2",
"Row Plus|AddRow|2",
"Insert Row|AddRow|2",
"Delete Row|DelRow|2",
"Update Cell|Update|2",
"File Save|FileSafe|2",
"File Read|FileRead|2",
"App Exit|AppExit|2",
"Compute Area|ComputeArea|2",
"Compute XY|ComputeXY|2",
"Compute Bearing|ComputeBearing|2",
"Create CAD|CreateDXF|2",
"Provisional Stamp|Stamp|2",
"Show Area Within Plots|AreaWithinPlots|2",
"Show Area List|AreaList|2",
"Verge Plots|VergePlots|2",
"Record Copy|RecordCopy|2",
"Image Stamp|ImageStamp|2",
"Customize Paper|CustomizePaper|2",
"Blue Paper|BluePaper|2",
"Annotate Lots|AnnotateLots|2",
"Show Row Numbers|RowNumbers|2",
"Edit Notes|EditNotes|2",
"Repeat Header|RepeatHeader|2",
"Exit App|AppExit|2",
"Adjust|Adjust|2",
"Block Notation Roman|BlockRoman|2",
"Block Notation Letter|BlockLetter|2",
"Block Notation Arabic|BlockArabic|2",
"Plot Notation Roman|PlotRoman|2",
"Plot Notation Letter|PlotLetter|2",
"Plot Notation Arabic|PlotArabic|2",
"Help About|HelpAbout|2",
"-- App Commands --",
"wordpad|wordpad.exe|1",
"calculator|calc.exe|1",
"autocad|acad.exe|1",
"Command|Clear|3",
"Exit Thread|Exit|3",
"Cell|WriteCell|3",
"Text|WriteText|3"
	};
	*/
    }

CMainFrame::~CMainFrame()
{

}

int CMainFrame::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CMDIFrameWndEx::OnCreate(lpCreateStruct) == -1)
		return -1;
//	HICON hMainFrmBarIcon = (HICON) ::LoadImage(::AfxGetResourceHandle(), MAKEINTRESOURCE(IDR_MAINFRAME), IMAGE_ICON, ::GetSystemMetrics(SM_CXSMICON), ::GetSystemMetrics(SM_CYSMICON), 0);
//	SetIcon(hMainFrmBarIcon, TRUE);

	//CString strName = _T("Class :");
	//strName.Append(lpCreateStruct->lpszClass);
	//AfxMessageBox(strName);
	//strName = "Name :";
	//strName.Append(lpCreateStruct->lpszName);
	//AfxMessageBox(strName);

	// set the visual manager and style based on persisted value
	OnApplicationLook(theApp.m_nAppLook);
/*
	BOOL bNameValid;
	if (!m_wndMenuBar.Create(this))
	{
		TRACE0("Failed to create menubar\n");
		return -1;      // fail to create
	}

	m_wndMenuBar.SetPaneStyle(m_wndMenuBar.GetPaneStyle() | CBRS_SIZE_DYNAMIC | CBRS_TOOLTIPS | CBRS_FLYBY);
	// prevent the menu bar from taking the focus on activation
	CMFCPopupMenu::SetForceMenuFocus(FALSE);
	if (!m_wndToolBar.CreateEx(this, TBSTYLE_FLAT, WS_CHILD | WS_VISIBLE | CBRS_TOP | CBRS_GRIPPER | CBRS_TOOLTIPS | CBRS_FLYBY | CBRS_SIZE_DYNAMIC) ||
		!m_wndToolBar.LoadToolBar(theApp.m_bHiColorIcons ? IDR_MAINFRAME_256 : IDR_MAINFRAME))
	{
		TRACE0("Failed to create toolbar\n");
		return -1;      // fail to create
	}

	CString strToolBarName;
	bNameValid = strToolBarName.LoadString(IDS_TOOLBAR_STANDARD);
	ASSERT(bNameValid);
	m_wndToolBar.SetWindowText(strToolBarName);

	CString strCustomize;
	bNameValid = strCustomize.LoadString(IDS_TOOLBAR_CUSTOMIZE);
	ASSERT(bNameValid);
	m_wndToolBar.EnableCustomizeButton(TRUE, ID_VIEW_CUSTOMIZE, strCustomize);
    
	// Allow user-defined toolbars operations:
	InitUserToolbars(NULL, uiFirstUserToolBarId, uiLastUserToolBarId);
	*/
	// Create the ribbon bar
	if (!m_wndRibbonBar.Create(this))
	{
		return -1;   //Failed to create ribbon bar
	}
	m_wndRibbonBar.LoadFromResource(IDR_RIBBON);
	m_wndRibbonBar.EnableToolTips();

    AddPanelToTools();

	CImageList imagesWorkspace;
	imagesWorkspace.Create (IDB_WORKSPACE, 16, 0, RGB (255, 0, 255));

	if (!m_wndWorkSpace.Create (_T("MDI Tabs Options"), this, CRect (0, 0, 300, 300),
		TRUE, ID_VIEW_WORKSPACE,
		WS_CHILD | WS_VISIBLE | WS_CLIPSIBLINGS | WS_CLIPCHILDREN | CBRS_LEFT | CBRS_FLOAT_MULTI))
	{
		TRACE0("Failed to create Workspace bar\n");
		return FALSE;      // fail to create
	}

	m_wndWorkSpace.SetIcon (imagesWorkspace.ExtractIcon (0), FALSE);
		// Create docking control windows:
	if (!CreateDockingBars())
	{
		return -1;
	}


    // TODO: Delete these five lines if you don't want the toolbar and menubar to be dockable
	m_wndWorkSpace.EnableDocking(CBRS_ALIGN_ANY);
	m_wndPropertiesBar.EnableDocking(CBRS_ALIGN_ANY);
	m_wndFoldersBar.EnableDocking (CBRS_ALIGN_ANY);
	m_wndFileView.EnableDocking (CBRS_ALIGN_ANY);
	m_wndInputBar.EnableDocking (CBRS_ALIGN_ANY);
	m_wndOutputView.EnableDocking(CBRS_ALIGN_ANY);
	m_wndLegendView.EnableDocking (CBRS_ALIGN_ANY);
	m_wndMapPanel.EnableDocking (CBRS_ALIGN_ANY);

	EnableDocking(CBRS_ALIGN_ANY);
	DockPane (&m_wndWorkSpace);
	DockPane(&m_wndPropertiesBar);
    DockPane (&m_wndFoldersBar);
    DockPane (&m_wndFileView);
	DockPane (&m_wndInputBar);
	DockPane(&m_wndOutputView);
	DockPane(&m_wndLegendView);
	DockPane(&m_wndMapPanel);


	// enable Visual Studio 2005 style docking window behavior
	CDockingManager::SetDockingMode(DT_SMART);
	// enable Visual Studio 2005 style docking window auto-hide behavior
	EnableAutoHidePanes(CBRS_ALIGN_ANY);

	// Navigation pane will be created at left, so temporary disable docking at the left side:
	EnableDocking(CBRS_ALIGN_TOP | CBRS_ALIGN_BOTTOM | CBRS_ALIGN_RIGHT);

	// Create and setup "Outlook" navigation bar:
//	if (!CreateOutlookBar(m_wndNavigationBar, ID_VIEW_NAVIGATION, m_wndTree, m_wndCalendar, 250))
//	if (!CreateOutlookBar(250))
//	{
//		TRACE0("Failed to create navigation pane\n");
//		return -1;      // fail to create
//	}

	// Create a caption bar:
	if (!CreateCaptionBar())
	{
		TRACE0("Failed to create caption bar\n");
		return -1;      // fail to create
	}

	if (!CreateStatusBar())
	{
		return -1;
	}

	// Outlook bar is created and docking on the left side should be allowed.
	EnableDocking(CBRS_ALIGN_LEFT);
	EnableAutoHidePanes(CBRS_ALIGN_RIGHT);

	// Enable enhanced windows management dialog
	EnableWindowsDialog(ID_WINDOW_MANAGER, ID_WINDOW_MANAGER, TRUE);

	// Enable toolbar and docking window menu replacement
//	EnablePaneMenu(TRUE, ID_VIEW_CUSTOMIZE, strCustomize, ID_VIEW_TOOLBAR);
//	SendMessage(WM_USER_OPEN_MAPPANES, WPARAM(0), LPARAM(0));
	// enable quick (Alt+drag) toolbar customization
//	CMFCToolBar::EnableQuickCustomization();
/*	
	if (CMFCToolBar::GetUserImages() == NULL)
	{
		// load user-defined toolbar images
		if (m_UserImages.Load(_T(".\\UserImages.bmp")))
		{
			CMFCToolBar::SetUserImages(&m_UserImages);
		}
	}
    */

//	RECT MyRect;
	// substitute 4 with the zero-based index of your status bar pane. 
	// For example, if you put your pane first in the indicators array, 
	// you¡¯d put 0, second you¡¯d put 1, etc.
//	m_wndStatusBar.GetItemRect(1, &MyRect);  
		//Create the progress control
//	m_wndProgress.Create(WS_VISIBLE|WS_CHILD, MyRect, &m_wndStatusBar, ID_INDICATOR_PROGRESS_PANE);
//	m_wndProgress.SetRange(0, 100); //Set the range to between 0 and 100
//	m_wndProgress.SetPos(0);

	// enable menu personalization (most-recently used commands)
	// TODO: define your own basic commands, ensuring that each pulldown menu has at least one basic command.
/*
	CList<UINT, UINT> lstBasicCommands;

	lstBasicCommands.AddTail(ID_FILE_NEW);
	lstBasicCommands.AddTail(ID_FILE_OPEN);
	lstBasicCommands.AddTail(ID_FILE_SAVE);
	lstBasicCommands.AddTail(ID_FILE_PRINT);
	lstBasicCommands.AddTail(ID_APP_EXIT);
	lstBasicCommands.AddTail(ID_EDIT_CUT);
	lstBasicCommands.AddTail(ID_EDIT_PASTE);
	lstBasicCommands.AddTail(ID_EDIT_UNDO);
	lstBasicCommands.AddTail(ID_APP_ABOUT);
	lstBasicCommands.AddTail(ID_VIEW_STATUS_BAR);
	lstBasicCommands.AddTail(ID_VIEW_TOOLBAR);
	lstBasicCommands.AddTail(ID_VIEW_APPLOOK_OFF_2003);
	lstBasicCommands.AddTail(ID_VIEW_APPLOOK_VS_2005);
	lstBasicCommands.AddTail(ID_VIEW_APPLOOK_OFF_2007_BLUE);
	lstBasicCommands.AddTail(ID_VIEW_APPLOOK_OFF_2007_SILVER);
	lstBasicCommands.AddTail(ID_VIEW_APPLOOK_OFF_2007_BLACK);
	lstBasicCommands.AddTail(ID_VIEW_APPLOOK_OFF_2007_AQUA);
	lstBasicCommands.AddTail(ID_VIEW_APPLOOK_WINDOWS_7);

	CMFCToolBar::SetBasicCommands(lstBasicCommands);
	*/
//	CreateInputBox();
//	m_wndStatusBar.SetTimer(0x1000, 1000, NULL);

	// Switch the order of document name and application name on the window title bar. This
	// improves the usability of the taskbar because the document name is visible with the thumbnail.
	//ModifyStyle(0, FWS_PREFIXTITLE);
		// IDM_SHOWALERT must be in the system command range.
	//ASSERT((IDM_SHOWALERT & 0xFFF0) == IDM_SHOWALERT);
	//ASSERT(IDM_SHOWALERT < 0xF000);
//	ASSERT((ID_VIEW_WORKSPACE & 0xFFF0) == ID_VIEW_WORKSPACE);
	//ASSERT(ID_VIEW_WORKSPACE < 0xF000);
/*
    #ifdef NDEBUG

	CMenu* pSysMenu = GetSystemMenu(FALSE);
	if (pSysMenu != NULL)
	{
		BOOL bValidString;
		CString strAboutMenu, strWorkSpace;
		bValidString = strAboutMenu.LoadString(IDS_SHOWALERT);
		bValidString = strWorkSpace.LoadString(IDS_VIEW_WORKSPACE);
		if (!strAboutMenu.IsEmpty())
		{
			pSysMenu->AppendMenu(MF_SEPARATOR);
			pSysMenu->AppendMenu(MF_STRING, IDM_SHOWALERT, strAboutMenu);
			pSysMenu->AppendMenu(MF_STRING, ID_VIEW_WORKSPACE, strWorkSpace);
			pSysMenu->AppendMenu(MF_SEPARATOR);
		}
	}
    #endif
*/
	return 0;
}
void CMainFrame::OnMailMe() 
{
	// TODO: Add your command handler code here
	// First try ShellExecute()
	//HINSTANCE result = ShellExecute(NULL, _T("open"), _T("mailto:support@isurvey.com.ng?subject=Please send your observation and comment on this software"), NULL, NULL, SW_SHOWNORMAL);
	HINSTANCE result = ShellExecute(NULL, _T("open"), _T("mailto:kehindeoaisijola@yahoo.com?subject=Please send your observation and comment on this software"), NULL, NULL, SW_SHOWNORMAL);
	// If it failed, get the .htm regkey and lookup the program
	result;
}

/*
void CMainFrame::CreateInputBox()
{
// create input box
	m_InputBox = new CInputBox(this);
	CString str;
	str.Format(IDS_INPUTBOX_TITLE, AfxGetAppName());
	m_InputBox->SetWindowText(str);
	int ret = m_InputBox->m_Prompts.LoadString(AFX_IDS_APP_TITLE); 
	m_InputBox->ShowWindow(SW_MINIMIZE);	
}
*/
LRESULT CMainFrame::OnUpdatePropertyItem(WPARAM wp, LPARAM lp)
{
  CString value = CString((LPCTSTR)(wp));
  m_wndPropertiesBar.InsertNewItem(value, (DWORD_PTR) lp);

  return 1;
}
LRESULT CMainFrame::OnAddPropertyGroup(WPARAM wp, LPARAM lp)
{
  CMFCPropertyGridProperty* apGroup =  (CMFCPropertyGridProperty*)lp;
  m_wndPropertiesBar.ValidateChanges(apGroup);    
  return 1;
}
LRESULT CMainFrame::OnHelpKeyboardmap(WPARAM wp, LPARAM lp)
{
	CMFCKeyMapDialog dlg(this, TRUE /* Enable Print */);
	dlg.DoModal();
	return 0;
}
COLORREF CMainFrame::GetColorFromColorButton(int nButtonID)
{
	CArray<CMFCRibbonBaseElement*, CMFCRibbonBaseElement*> arButtons;

	m_wndRibbonBar.GetElementsByID(nButtonID, arButtons);

	if (arButtons.GetSize() == 0)
	{
		return(COLORREF)-1;
	}

	CMFCRibbonColorButton* pColorButton = (CMFCRibbonColorButton*)arButtons.GetAt(0);

	COLORREF clr = pColorButton->GetColor();
	if (clr == (COLORREF)-1)
	{
		clr = pColorButton->GetAutomaticColor();
	}

	return clr;
}
BOOL CMainFrame::PreCreateWindow(CREATESTRUCT& cs)
{

	if( !CMDIFrameWndEx::PreCreateWindow(cs) )
		return FALSE;
	// TODO: Modify the Window class or styles here by modifying
	//  the CREATESTRUCT cs
//	cs.lpszClass = AfxRegisterWndClass(0);
//	cs.x = 0;
//	cs.y = 0;
//    
//    cs.cx = ::GetSystemMetrics(SM_CXSCREEN);
//    cs.cy = ::GetSystemMetrics(SM_CYSCREEN) - ::GetSystemMetrics(SM_CYMENU) - 2*(::GetSystemMetrics(SM_CYBORDER)) -
//        2*(::GetSystemMetrics(SM_CYEDGE));

	return TRUE;
}

// CMainFrame diagnostics

#ifdef _DEBUG
void CMainFrame::AssertValid() const
{
	CMDIFrameWndEx::AssertValid();
}

void CMainFrame::Dump(CDumpContext& dc) const
{
	CMDIFrameWndEx::Dump(dc);
}
#endif //_DEBUG

// CMainFrame message handlers
CMDIChildWndEx* CMainFrame::CreateDocumentWindow (LPCTSTR lpcszDocName)
{
	if (lpcszDocName != NULL && lpcszDocName [0] != '\0')
	{
		CDocument* pDoc = AfxGetApp()->OpenDocumentFile (lpcszDocName);

		if (pDoc != NULL)
		{
			POSITION pos = pDoc->GetFirstViewPosition();

			if (pos != NULL)
			{
				CView* pView = pDoc->GetNextView (pos);
				return DYNAMIC_DOWNCAST (CMDIChildWndEx, pView->GetParent ());
			}   
		}
	}
	return NULL;
}
void CMainFrame::OnWindowManager()
{
	ShowWindowsDialog();
}
void CMainFrame::OnViewCustomize()
{
	CMFCToolBarsCustomizeDialog* pDlgCust = new CMFCToolBarsCustomizeDialog(this, TRUE /* scan menus */);
	pDlgCust->EnableUserDefinedToolbars();
	pDlgCust->Create();
}
void CMainFrame::OnUpdateApplicationLook(CCmdUI* pCmdUI)
{
	pCmdUI->SetRadio(theApp.m_nAppLook == pCmdUI->m_nID);
}
void CMainFrame::OnOptions()
{
}
BOOL CMainFrame::LoadFrame(UINT nIDResource, DWORD dwDefaultStyle, CWnd* pParentWnd, CCreateContext* pContext) 
{
	// base class does the real work

	if (!CMDIFrameWndEx::LoadFrame(nIDResource, dwDefaultStyle, pParentWnd, pContext))
	{
		return FALSE;
	}

	// Add some tools for example....
	CUserToolsManager* pUserToolsManager = theApp.GetUserToolsManager();

	if (pUserToolsManager != NULL && pUserToolsManager->GetUserTools().IsEmpty())
	{
		CUserTool* pTool1 = pUserToolsManager->CreateNewTool();
		pTool1->m_strLabel = _T("&Notepad");
		pTool1->SetCommand(_T("notepad.exe"));


		CUserTool* pTool2 = pUserToolsManager->CreateNewTool();
		pTool2->m_strLabel = _T("&Excel");
		pTool2->SetCommand(_T("excel.exe"));

		CUserTool* pTool3 = pUserToolsManager->CreateNewTool();
		pTool3->m_strLabel = _T("&Windows Explorer");
		pTool3->SetCommand(_T("explorer.exe"));

		CUserTool* pTool4 = pUserToolsManager->CreateNewTool();
		pTool4->m_strLabel = _T("Kehinde Isijola And Co &Home Page");
		pTool4->SetCommand(_T("http://www.isurvey.com.ng"));
	}

	CMDITabInfo mdiTabParams;
	mdiTabParams.m_bTabCustomTooltips = TRUE;

	EnableMDITabbedGroups(TRUE, mdiTabParams);

	// Enable customization button fore all user toolbars:
	for (int i = 0; i < iMaxUserToolbars; i ++)
	{
		CMFCToolBar* pUserToolbar = GetUserToolBarByIndex(i);
		if (pUserToolbar != NULL)
		{
			pUserToolbar->EnableCustomizeButton(TRUE, ID_VIEW_CUSTOMIZE, _T("Customize..."));
		}
	}
	return TRUE;
}
void CMainFrame::OnUpdateMdiTabbed(CCmdUI* pCmdUI)
{
	pCmdUI->SetCheck ();
}
void CMainFrame::OnChildActivate()
{
	CMDIFrameWndEx::OnChildActivate();
	// TODO: Add your message handler code here
}
void CMainFrame::OnMDIActivate(BOOL bActivate, CWnd* pActivateWnd, CWnd* pDeactivateWnd)
{
	CMDIFrameWndEx::OnMDIActivate(bActivate, pActivateWnd, pDeactivateWnd);

	// TODO: Add your message handler code here
}
BOOL CMainFrame::OnCopyData(CWnd* pWnd, COPYDATASTRUCT* pCopyDataStruct)
{
// dwData	Specifies data to be passed to the receiving application. 
// cbData	Specifies the size, in bytes, of the data pointed to by the lpData member. 
// lpDataPointer to data to be passed to the receiving application. This member can be NULL.	
	
	EData *ed = (EData*)pCopyDataStruct->dwData;

	// TODO: Add your message handler code here and/or call default
	DWORD val = ed->DInteger.res;

	if(val == 30)
	{
		CStringArray* sa = (CStringArray*)pCopyDataStruct->lpData;
		FillOutputWindow(sa);

	}
	else if(val == 40)// search for a particular table row
	{
		int* row = (int*)pCopyDataStruct->lpData;
		WPARAM wParam = 40;
		LPARAM lParam = *row;
    	CMDIChildWndEx *pChild = (CMDIChildWndEx *)MDIGetActive();
    	((CTopoGraphicxGISView*)GetActiveView())->SendMessage(WM_USER_TABLEPROCESS, wParam, lParam);
		((CTopoGraphicxGISView*)GetActiveView())->SetFocus();
	}
	else if (val == 60)// search for a particular table row
	{
		CMSFlexGrid* grid = (CMSFlexGrid*)pCopyDataStruct->lpData;
		int nSize = (int)pCopyDataStruct->cbData;
		int iStart = ed->DInteger.low;
		int iEnd = ed->DInteger.high;

		theApp.CreateACADDXF(grid, iStart, iEnd);
		return 0;
	}
	else
	{
		CPropValueArray* PropValues = (CPropValueArray*)pCopyDataStruct->lpData;
		CPropValueArray tempPA;
		int nSize = (int)pCopyDataStruct->cbData / sizeof(CPropertyValues);

		if(ed->flags.t0)
		{
			for(int i = 0; i < nSize; i++)
			{
				CPropertyValues* prop = new CPropertyValues();
				prop = (CPropertyValues*)PropValues->GetAt(i);
				tempPA.Add(prop);
			}

		}
		OnViewProperties();

	}
	return false;
	//return CMDIFrameWndEx::OnCopyData(pWnd, pCopyDataStruct);
}
bool CMainFrame::SetCaptionBarText(CString CaptionText)
{
		m_wndCaptionBar.SetText(CaptionText, CMFCCaptionBar::ALIGN_LEFT);
		m_wndCaptionBar.Invalidate();
	    m_wndCaptionBar.UpdateWindow();

	return false;
}
void CMainFrame::OnSysCommand(UINT nID, LPARAM lParam)
{
	// TODO: Add your message handler code here and/or call default
	if ((nID & 0xFFF0) == IDM_SHOWALERT)
	{
		if(!theApp.m_desktopAlert->IsWindowVisible())
			theApp.m_desktopAlert->ShowWindow(SW_NORMAL);
		else
			theApp.m_desktopAlert->ShowWindow(SW_HIDE);

	}
	else
	{
		CMDIFrameWndEx::OnSysCommand(nID, lParam);
	}

}
void CMainFrame::OnSize(UINT nType, int cx, int cy) 
{
	CMDIFrameWnd::OnSize(nType, cx, cy);
	
	// TODO: Add your message handler code here
	CRect rc;
	rc = m_wndStatusBar.GetElement(1)->GetRect();// .GetItemRect(1, &rc);

	// Reposition the progress control correctly!
	m_wndProgress.SetWindowPos(&wndTop, rc.left, rc.top, rc.right - rc.left, rc.bottom - rc.top, 0); 
}
void CMainFrame::FillOutputWindow(CStringArray* sa)
{
	m_wndOutputView.FillOutputWindow(sa);
}

#pragma region RibbonOperations

LRESULT CMainFrame::OnLoadRibbon(WPARAM wp, LPARAM lp)
{
	bool bActivate = bool(wp);
	CString pCategory; pCategory.Construct((CString*)LPARAM(lp));
	ShowPanelCategory(bActivate, pCategory);

	return 0;
}
void CMainFrame::OnRibbonOptions(UINT id)
{
    CMFCRibbonBaseElement* pElement = m_wndRibbonBar.FindByID(id);
// Get the active MDI child window.
	CMDIChildWndEx *pChild = (CMDIChildWndEx *)MDIGetActive();
// Get the active view attached to the active MDI child window.
	CTopoGraphicxGISView *pView = (CTopoGraphicxGISView*)pChild->GetActiveView();

	if (pElement->GetRuntimeClass() == RUNTIME_CLASS(CMFCRibbonCheckBox))
	{
		CMFCRibbonCheckBox* pCheckBox = DYNAMIC_DOWNCAST(CMFCRibbonCheckBox, m_wndRibbonBar.FindByID(id));
		bItemChecked = pCheckBox->IsChecked();
		pView->SendMessage(id);
	}

}

void CMainFrame::AddPanelToTools(CString panel)
    {
	    CString s;
		for (int nCat = 0; nCat < m_wndRibbonBar.GetCategoryCount(); nCat++)
		{
			CMFCRibbonCategory* rC = m_wndRibbonBar.GetCategory(nCat);
			s = rC->GetName();
			
			if (s == panel)
			{
				//rC->RemovePanel(nCat);

			  CMFCRibbonPanel* pPanel3 = rC->AddPanel(_T("Hyperlink"));
			  if(pPanel3->FindByID(ID_GO_SENDMAIL) == NULL)
			      pPanel3->Add(new CMFCRibbonLinkCtrl(ID_GO_SENDMAIL, _T("Send e-mail"), _T("mailto:kehindeoaisijola@yahoo.com")));
			  if (pPanel3->FindByID(ID_GO_HOMEPAGE) == NULL)
				  pPanel3->Add(new CMFCRibbonLinkCtrl(ID_GO_HOMEPAGE, _T("Visit site"), _T("https://kehindeisijola.wordpress.com")));

			  pPanel3->AddSeparator();
			  CString RegEntries = theApp.GetString(_T("ExternalTools"));
			  CString RegEntriesFolder = theApp.GetString(_T("ExternalToolsFolder"));
			  CString editTitle = theApp.GetString(_T("ExternalToolsTitles"));
			  if (!RegEntries.IsEmpty() && !RegEntriesFolder.IsEmpty() && !editTitle.IsEmpty())
			  {
				  CStringArray strCommands;
				  CStringArray RegFolder;
				  CStringArray strTitle;
				  int curPos = 0;

				  CString resToken = RegEntries.Tokenize(_T(", "), curPos);
				  while (resToken != _T(""))
				  {
					  strCommands.Add(resToken);
					  resToken = RegEntries.Tokenize(_T(" "), curPos);
				  };
				  curPos = 0;
				  resToken = RegEntriesFolder.Tokenize(_T(", "), curPos);
				  while (resToken != _T(""))
				  {
					  RegFolder.Add(resToken);
					  resToken = RegEntriesFolder.Tokenize(_T("% #"), curPos);
				  };
				  curPos = 0;
				  resToken = editTitle.Tokenize(_T(", "), curPos);
				  while (resToken != _T(""))
				  {
					  strTitle.Add(resToken);
					  resToken = editTitle.Tokenize(_T("% #"), curPos);
				  };

				  for (int i = 0; i < strCommands.GetCount(); i++)
				  {
					  if(pPanel3->FindByID(ID_USER_TOOL1 + i) == NULL)
						  pPanel3->Add(new CMFCRibbonLinkCtrl(ID_USER_TOOL1 + i, strTitle[i], strCommands[i]));

				  }

			  }
	//		  pPanel3->Add(new CMFCRibbonLinkCtrl(ID_GO_RUN_NOTEPAD, _T("Launch Notepad"), _T("notepad")));
	//		  pPanel3->Add(new CMFCRibbonLinkCtrl(ID_GO_RUN_AUTOCAD, _T("Launch AutoCad"), _T("Acad")));
	//		  pPanel3->Add(new CMFCRibbonLinkCtrl(ID_GO_RUN_EXCEL, _T("Windows Explorer"), _T("explorer")));
	//		  pPanel3->Add(new CMFCRibbonLinkCtrl(ID_GO_RUN_EXPLORER, _T("Launch Excel"), _T("excel")));
			 // pPanel3->Add(new CMFCRibbonButton(ID_TOOLS_ENTRY, _T("<User defined tools>")));

			  m_wndRibbonBar.UpdateWindow();
			  return;
			}
			else if(panel == "")
			{
				return;
			}
		}
 }

void CMainFrame::OnUserTooling(UINT id)
{
	OnLink(id);
}

void CMainFrame::OnLink(UINT nID)
{
	CArray<CMFCRibbonBaseElement*, CMFCRibbonBaseElement*> ar;
	m_wndRibbonBar.GetElementsByID(nID, ar);

	if (ar.GetSize() >= 1)
	{
		CMFCRibbonLinkCtrl* pLink = DYNAMIC_DOWNCAST(CMFCRibbonLinkCtrl, ar[0]);
		if (pLink != NULL)
		{
			if (!pLink->OpenLink())
			{
				AfxMessageBox(_T("Link failed."));
			}
		}
	}
}

void CMainFrame::ShowPanelCategory(BOOL bShow, CString strCat)
{


	for (int nCat = 0; nCat < m_wndRibbonBar.GetCategoryCount(); nCat++)
	{
		CMFCRibbonCategory* rC = m_wndRibbonBar.GetCategory(nCat);
		if (rC->GetName() == strCat)
		{
			m_wndRibbonBar.ShowCategory(nCat, bShow);
			return;
		}
	}

}
void CMainFrame::MakeCategoryActive(int nIndex)
{
	CMFCRibbonCategory* pCategory = m_wndRibbonBar.GetCategory(nIndex);
	m_wndRibbonBar.SetActiveCategory(pCategory, TRUE);
}

void CMainFrame::OnExternalTools()
{
	CExternalTools extTools;

	if (extTools.DoModal() == IDOK)
	{
		AddPanelToTools();

	}
	// TODO: Add your command handler code here
}

#pragma endregion

#pragma region UIElements
BOOL CMainFrame::CreateDockingBars()
{
	if (!m_wndFoldersBar.Create(_T("Folders"),
		this, CRect(0, 0, 100, 100), TRUE, ID_VIEW_FOLDERS,
		WS_CHILD | WS_VISIBLE | CBRS_LEFT | CBRS_HIDE_INPLACE | WS_CAPTION | CBRS_FLOAT_MULTI))
	{
		TRACE0("Failed to create folders bar\n");
		return FALSE;      // fail to create
	}

	// Create output view:
	UINT styles = WS_CHILD | WS_VISIBLE | WS_CLIPSIBLINGS | WS_CLIPCHILDREN | CBRS_BOTTOM | CBRS_FLOAT_MULTI;
	if (!m_wndOutputView.Create(_T("Output"), this, CRect(0, 0, 100, 100), TRUE, ID_VIEW_OUTPUT, styles))
	{
		TRACE0("Failed to create output bar\n");
		return FALSE;      // fail to create
	}
	// Create input bar:
	if (!m_wndInputBar.Create(_T("Input"), this, CRect(0, 0, 100, 100), TRUE, ID_VIEW_INPUT, styles))
	{
		TRACE0("Failed to create input bar\n");
		return FALSE;      // fail to create
	}
	// Create file view:
	if (!m_wndFileView.Create(_T("Files"),
		this, CRect(0, 0, 200, 200), TRUE, ID_VIEW_FOLDERS,
		WS_CHILD | WS_VISIBLE | CBRS_LEFT | CBRS_HIDE_INPLACE | WS_CAPTION | CBRS_FLOAT_MULTI))
	{
		TRACE0("Failed to create folders bar\n");
		return FALSE;      // fail to create
	}

	UINT Styles2 = WS_CHILD | /*WS_VISIBLE |*/ WS_CLIPSIBLINGS | WS_CLIPCHILDREN | CBRS_LEFT | CBRS_FLOAT_MULTI;
		// Create map legend view:
	if (!m_wndLegendView.Create(_T("Map Legend"), this, CRect(0, 0, 200, 200), TRUE, ID_PANEL_LEGEND, Styles2))
	{
		TRACE0("Failed to create Map Legend\n");
		return FALSE;      // fail to create
	}
	// Create map panel view:
	if (!m_wndMapPanel.Create(_T("Map Panel"), this, CRect(0, 0, 200, 200), TRUE, ID_PANEL_MAPPREVIEW, Styles2))
	{
		TRACE0("Failed to create Map Panel\n");
		return FALSE; // fail to create
	}
	m_wndLegendView.ShowWindow(SW_HIDE);
	m_wndMapPanel.ShowWindow(SW_HIDE);
	if (!m_wndPropertiesBar.Create(_T("Properties"), this, CRect(0, 0, 200, 200), TRUE, ID_VIEW_PROPERTIES, styles))
	{
		TRACE0("Failed to create Properties Bar\n");
		return FALSE; // fail to create
	}


	SetDockingBarsIcons(FALSE);
	GetFolders().SetRelatedList(&m_wndFileView.m_FileList);

	return TRUE;
}
BOOL CMainFrame::CreateStatusBar()
    {
	
	if (!m_wndStatusBar.CreateEx(this, 0, WS_CHILD | WS_VISIBLE | CBRS_BOTTOM, AFX_IDW_STATUS_BAR)	)
	    {
		    TRACE0("Failed to create status bar\n");
		    return -1;      // fail to create
	};

	    CMFCToolBarImages images;
	    images.SetImageSize(CSize(16, 16));

	    std::auto_ptr<CMFCRibbonButtonsGroup> apSBGroup1(new CMFCRibbonButtonsGroup);
	    if (images.Load(IDB_STATUSBAR))
	    {
		    apSBGroup1->SetImages(&images, NULL, NULL);
	    }
		CMFCRibbonButton* rb = new CMFCRibbonButton(ID_TOOLS_PROJECTION, _T(""), 0, -1, TRUE);
		rb->SetDescription(m_ProjectionName);
		rb->SetToolTipText(_T("Click to select projection for map\nProjection"));
		rb->EnableTooltipInfoShortcut();
		
		apSBGroup1->AddButton(rb);//Choose Projection for map
		CMFCRibbonButton* rb1 = new  CMFCRibbonButton(ID_TOOLS_CALCULATOR, _T(""), 2, -1, TRUE);
		rb1->SetDescription(_T("Calculator"));
		rb1->SetToolTipText(_T("Click to use the legacy survey calculator\nCalculator"));
		rb1->EnableTooltipInfoShortcut();
		apSBGroup1->AddButton(rb1);//Calculator Tool
		CMFCRibbonButton* rb2 = new  CMFCRibbonButton(ID_APP_SETTINGS, _T(""), 1, -1, TRUE);
		rb2->SetDescription(_T("Settings"));
		rb2->SetToolTipText(_T("Click to set application parameters\nParameters"));
		rb2->EnableTooltipInfoShortcut();
		apSBGroup1->AddButton(rb2);//Settings
	    m_wndStatusBar.AddExtendedElement(apSBGroup1.release(), _T("Tools"));
	    m_wndStatusBar.AddSeparator();
        m_statusBarButtons = new CMFCRibbonButton(ID_ZOOM_SETTINGS, _T("50%"), -1, -1, TRUE);
		m_statusBarButtons->SetDescription(_T("Zooming"));
		m_statusBarButtons->SetToolTipText(_T("Click or drag to set zoom position\nZoom"));
        m_wndStatusBar.AddExtendedElement(m_statusBarButtons, _T("Zoom Settings"));
 	    m_wndStatusBar.AddSeparator();
       
        m_ribbonSlider = new CMFCRibbonSlider(ID_ZOOM_BAR);
        // Set the various properties of the slider.
        m_ribbonSlider->SetZoomButtons(true);
        m_ribbonSlider->SetPos(0, TRUE);
        m_ribbonSlider->SetRange(0, 100);
        m_ribbonSlider->SetZoomIncrement(3);
        // Add the ribbon slider to the StatusBar panel. 
        m_wndStatusBar.AddExtendedElement(m_ribbonSlider, _T("Zoom Slider"));

		m_ribButton = new CMFCRibbonButton(-1, _T("WGS84"));
		m_ribButton->SetMenu(IDR_MENU_CHOOSEPROJ);
		m_ribButton->SetDefaultCommand(TRUE);
		m_ribButton->SetText(_T("No Projection"));
		m_ribButton->SetDescription(_T("Choose Projection"));
		m_wndStatusBar.AddElement(m_ribButton, _T("No Projection"));
		m_wndStatusBar.AddSeparator();

	    m_wndStatusBar.AddElement(new CMFCRibbonStatusBarPane(ID_INDICATOR_POSITIONXY, _T("00000000000000000000000000000.00 0000000000000000000000000000.00"), TRUE), _T("UTM Coordinates"));
	    m_wndStatusBar.AddSeparator();
	    m_wndStatusBar.AddElement(new CMFCRibbonStatusBarPane(ID_INDICATOR_TIME, _T("  00h 00m 00s"), TRUE), _T("Time"));
	    m_wndStatusBar.AddSeparator();
	    m_wndStatusBar.AddElement(new CMFCRibbonStatusBarPane(ID_INDICATOR_DATE, _T("        00d 00m 000s"), TRUE), _T("Date"));
        m_PrevsliderPos = 50;
		m_ribButton->SetText(m_ProjectionName);
		m_wndStatusBar.Invalidate();
		m_wndStatusBar.UpdateWindow();
		return TRUE;
    }
void CMainFrame::SetDockingBarsIcons(BOOL bHiColorIcons)
{
	/*
	HICON hClassViewIcon = (HICON) ::LoadImage(::AfxGetResourceHandle(), MAKEINTRESOURCE(bHiColorIcons ? IDI_CLASS_VIEW_HC : IDI_CLASS_VIEW), IMAGE_ICON, ::GetSystemMetrics(SM_CXSMICON), ::GetSystemMetrics(SM_CYSMICON), 0);
	m_wndClassView.SetIcon(hClassViewIcon, FALSE);

	HICON hResViewIcon = (HICON) ::LoadImage(::AfxGetResourceHandle(), MAKEINTRESOURCE(bHiColorIcons ? IDI_RES_VIEW_HC : IDI_RES_VIEW), IMAGE_ICON, ::GetSystemMetrics(SM_CXSMICON), ::GetSystemMetrics(SM_CYSMICON), 0);
	m_wndResourceView.SetIcon(hResViewIcon, FALSE);

	HICON hDynamicHelpIcon = (HICON) ::LoadImage(::AfxGetResourceHandle(), MAKEINTRESOURCE(bHiColorIcons ? IDI_DYNAMICHELP_VIEW_HC : IDI_DYNAMICHELP_VIEW), IMAGE_ICON, ::GetSystemMetrics(SM_CXSMICON), ::GetSystemMetrics(SM_CYSMICON), 0);
	m_wndDynamicHelpView.SetIcon(hDynamicHelpIcon, FALSE);
*/
//	HICON hLegendViewIcon = (HICON) ::LoadImage(::AfxGetResourceHandle(), MAKEINTRESOURCE(bHiColorIcons ? IDI_FILE_VIEW_HC : IDI_FILE_VIEW), IMAGE_ICON, ::GetSystemMetrics(SM_CXSMICON), ::GetSystemMetrics(SM_CYSMICON), 0);
//	m_wndLegendView.SetIcon(hLegendViewIcon, FALSE);
	
	HICON hOutputBarIcon = (HICON) ::LoadImage(::AfxGetResourceHandle(), MAKEINTRESOURCE(bHiColorIcons ? IDI_OUTPUT_BAR_HC : IDI_OUTPUT_BAR), IMAGE_ICON, ::GetSystemMetrics(SM_CXSMICON), ::GetSystemMetrics(SM_CYSMICON), 0);
	m_wndOutputView.SetIcon(hOutputBarIcon, FALSE);

	HICON hInputBarIcon = (HICON) ::LoadImage(::AfxGetResourceHandle(), MAKEINTRESOURCE(bHiColorIcons ? IDI_OUTPUT_BAR_HC : IDI_OUTPUT_BAR), IMAGE_ICON, ::GetSystemMetrics(SM_CXSMICON), ::GetSystemMetrics(SM_CYSMICON), 0);
	m_wndInputBar.SetIcon(hInputBarIcon, FALSE);

	HICON hPropertiesBarIcon = (HICON) ::LoadImage(::AfxGetResourceHandle(), MAKEINTRESOURCE(bHiColorIcons ? IDI_PROP_BAR_HC : IDI_PROPERTIES_BAR), IMAGE_ICON, ::GetSystemMetrics(SM_CXSMICON), ::GetSystemMetrics(SM_CYSMICON), 0);
	m_wndPropertiesBar.SetIcon(hPropertiesBarIcon, FALSE);

	UpdateMDITabbedBarsIcons();
}
CMFCShellTreeCtrl& CMainFrame::GetFolders ()
{
	return m_wndFoldersBar.m_wndShellTree;
}
void CMainFrame::SetCurrFolder (LPCTSTR lpszPath)
{
	ASSERT (lpszPath != NULL);
    m_wndAddress.GetEditCtrl().SetWindowText (lpszPath);
}
void CMainFrame::OnUpdateDate(CCmdUI* pCmdUI)
{
	// CG: This function was inserted by 'Status Bar' component.

	// Get current date and format it
	CTime time = CTime::GetCurrentTime();
	CString strDate = time.Format(_T("%a, %b %d, %Y "));

	// BLOCK: compute the width of the date string
	CSize size;
	{
		HGDIOBJ hOldFont = NULL;
		HFONT hFont = (HFONT)m_wndStatusBar.SendMessage(WM_GETFONT);
		CClientDC dc(NULL);
		if (hFont != NULL) 
			hOldFont = dc.SelectObject(hFont);
		size = dc.GetTextExtent(strDate);
		if (hOldFont != NULL) 
			dc.SelectObject(hOldFont);
	}

    CMFCRibbonBaseElement* rb = m_wndStatusBar.FindElement(ID_INDICATOR_DATE);
    rb->SetText(strDate);
	pCmdUI->Enable(TRUE);
	m_wndStatusBar.Invalidate();
	m_wndStatusBar.UpdateWindow();

}
void CMainFrame::OnPos()
{
	// BLOCK: compute the width of the date string
/*
	CString strPos = m_YPos + m_XPos;
	CString strLL = m_YLon + m_XLat;
    CMFCRibbonBaseElement* rb = m_wndStatusBar.FindElement(ID_INDICATOR_POSITIONXY);
    rb->SetText(strPos);
    rb = m_wndStatusBar.FindElement(ID_INDICATOR_POSITIONLL);
    rb->SetText(strLL);
	rb->Redraw();
    m_wndStatusBar.RecalcLayout();
	*/

}
void CMainFrame::OnUpdatePos(CCmdUI* pCmdUI)
{
	// BLOCK: compute the width of the position string
	CString strPos = m_strZone /*+ _T(":")*/;
	strPos.Append((m_YPos + m_XPos));

	pCmdUI->Enable(TRUE);
    CMFCRibbonBaseElement* rb = m_wndStatusBar.FindElement(ID_INDICATOR_POSITIONXY);
	if(rb)
       rb->SetText(strPos);
	m_ribButton->SetText(m_ProjectionName);
	m_wndStatusBar.Invalidate();
	m_wndStatusBar.UpdateWindow();

}
void CMainFrame::OnUpdateTime(CCmdUI* pCmdUI)
{
	// CG: This function was inserted by 'Status Bar' component.

	// Get current date and format it
	CTime time = CTime::GetCurrentTime();
	CString strTime = time.Format(_T("%H:%M.%S "));
// customised
//	struct tm* ptm;
//	ptm = time.GetLocalTm(NULL);
	if(	time.GetHour() >= 12)
		strTime =  strTime +_T("PM ");
	else
		strTime =  strTime +_T("AM ");


	// BLOCK: compute the width of the date string
	CSize size;
	{
		HGDIOBJ hOldFont = NULL;
		HFONT hFont = (HFONT)m_wndStatusBar.SendMessage(WM_GETFONT);
		CClientDC dc(NULL);
		if (hFont != NULL) 
			hOldFont = dc.SelectObject(hFont);
		size = dc.GetTextExtent(strTime);
		if (hOldFont != NULL) 
			dc.SelectObject(hOldFont);
	}

	// Update the pane to reflect the current time
	pCmdUI->Enable(TRUE);
    CMFCRibbonBaseElement* rb = m_wndStatusBar.FindElement(ID_INDICATOR_TIME);
    rb->SetText(strTime);
	m_wndStatusBar.Invalidate();
	m_wndStatusBar.UpdateWindow();

}
BOOL CMainFrame::CreateOutlookBar(CMFCOutlookBar& bar, UINT uiID, CMFCShellTreeCtrl& tree, CCalendarBar& calendar, int nInitialWidth)
{
	bar.SetMode2003();

	BOOL bNameValid;
	CString strTemp;
	bNameValid = strTemp.LoadString(IDS_SHORTCUTS);
	ASSERT(bNameValid);
	if (!bar.Create(strTemp, this, CRect(0, 0, nInitialWidth, 22000), uiID, WS_CHILD | WS_VISIBLE | CBRS_LEFT))
	{
		return FALSE; // fail to create
	}

	CMFCOutlookBarTabCtrl* pOutlookBar = (CMFCOutlookBarTabCtrl*)bar.GetUnderlyingWindow();

	if (pOutlookBar == NULL)
	{
		ASSERT(FALSE);
		return FALSE;
	}

	pOutlookBar->EnableInPlaceEdit(TRUE);

	static UINT uiPageID = 1;

	// can float, can autohide, can resize, CAN NOT CLOSE
	DWORD dwStyle = AFX_CBRS_FLOAT | AFX_CBRS_AUTOHIDE | AFX_CBRS_RESIZE;

	CRect rectDummy(0, 0, 0, 0);
	const DWORD dwTreeStyle = WS_CHILD | WS_VISIBLE | TVS_HASLINES | TVS_LINESATROOT | TVS_HASBUTTONS;

	tree.Create(dwTreeStyle, rectDummy, &bar, 1200);
	bNameValid = strTemp.LoadString(IDS_FOLDERS);
	ASSERT(bNameValid);
	pOutlookBar->AddControl(&tree, strTemp, 2, TRUE, dwStyle);

	calendar.Create(rectDummy, &bar, 1201);
	bNameValid = strTemp.LoadString(IDS_CALENDAR);
	ASSERT(bNameValid);
	pOutlookBar->AddControl(&calendar, strTemp, 3, TRUE, dwStyle);

	bar.SetPaneStyle(bar.GetPaneStyle() | CBRS_TOOLTIPS | CBRS_FLYBY | CBRS_SIZE_DYNAMIC);

	pOutlookBar->SetImageList(theApp.m_bHiColorIcons ? IDB_PAGES_HC : IDB_PAGES, 24);
	pOutlookBar->SetToolbarImageList(theApp.m_bHiColorIcons ? IDB_PAGES_SMALL_HC : IDB_PAGES_SMALL, 16);
	pOutlookBar->RecalcLayout();

	BOOL bAnimation = theApp.GetInt(_T("OutlookAnimation"), TRUE);
	CMFCOutlookBarTabCtrl::EnableAnimation(bAnimation);

	bar.SetButtonsFont(&afxGlobalData.fontBold);

	return TRUE;
}
BOOL CMainFrame::CreateCaptionBar()
{
	if (!m_wndCaptionBar.Create(WS_CHILD | WS_VISIBLE | WS_CLIPSIBLINGS, this, ID_VIEW_CAPTION_BAR, -1, TRUE))
	{
		TRACE0("Failed to create caption bar\n");
		return FALSE;
	}

	BOOL bNameValid;

	CString strTemp, strTemp2;
	bNameValid = strTemp.LoadString(IDS_CAPTION_BUTTON);
	ASSERT(bNameValid);
	m_wndCaptionBar.SetButton(strTemp, ID_TOOLS_OPTIONS, CMFCCaptionBar::ALIGN_LEFT, FALSE);
	bNameValid = strTemp.LoadString(IDS_CAPTION_BUTTON_TIP);
	ASSERT(bNameValid);
	m_wndCaptionBar.SetButtonToolTip(strTemp);

	bNameValid = strTemp.LoadString(IDS_CAPTION_TEXT);
	ASSERT(bNameValid);
	m_wndCaptionBar.SetText(strTemp, CMFCCaptionBar::ALIGN_LEFT);

	m_wndCaptionBar.SetBitmap(IDB_INFO, RGB(255, 255, 255), FALSE, CMFCCaptionBar::ALIGN_LEFT);
	bNameValid = strTemp.LoadString(IDS_CAPTION_IMAGE_TIP);
	ASSERT(bNameValid);
	bNameValid = strTemp2.LoadString(IDS_CAPTION_IMAGE_TEXT);
	ASSERT(bNameValid);
	m_wndCaptionBar.SetImageToolTip(strTemp, strTemp2);
	return TRUE;
}
void CMainFrame::OnSlider()
    {

        bool zd = m_PrevsliderPos < m_ribbonSlider->GetPos();
        theApp.ZoomDrawing(zd, m_ribbonSlider->GetZoomIncrement());
        m_PrevsliderPos = m_ribbonSlider->GetPos();
		m_wndStatusBar.Invalidate();
		m_wndStatusBar.UpdateWindow();

    }
void CMainFrame::SetSlider(int pos, int zoomMin, int zoomMax)
    {
    if(m_ribbonSlider)
        {
          m_PrevsliderPos = pos;
          m_ribbonSlider->SetRange(zoomMin, zoomMax);
          m_ribbonSlider->SetPos(pos);
       }
    }
void CMainFrame::OnUpdateSlider(CCmdUI* pCmdUI)
    {
	m_ribbonSlider->SetPos(m_PrevsliderPos);
	m_wndStatusBar.Invalidate();
	m_wndStatusBar.UpdateWindow();
}
LRESULT CMainFrame::OnToolbarCreateNew(WPARAM wp,LPARAM lp)
{
	LRESULT lres = CMDIFrameWndEx::OnToolbarCreateNew(wp,lp);
	if (lres == 0)
	{
		return 0;
	}

	CMFCToolBar* pUserToolbar = (CMFCToolBar*)lres;
	ASSERT_VALID(pUserToolbar);

	BOOL bNameValid;
	CString strCustomize;
	bNameValid = strCustomize.LoadString(IDS_TOOLBAR_CUSTOMIZE);
	ASSERT(bNameValid);

	pUserToolbar->EnableCustomizeButton(TRUE, ID_VIEW_CUSTOMIZE, strCustomize);
	return lres;
}
void CMainFrame::UpdateMDITabs (BOOL bResetMDIChild)
{
	CMDITabInfo params;
	HWND hwndActive = NULL;

	switch (theApp.m_Options.m_nMDITabsType)
	{
	case CMDITabOptions::None:
		{
			BOOL bCascadeMDIChild = FALSE;

			if (IsMDITabbedGroup ())
			{
				EnableMDITabbedGroups (FALSE, params);
				bCascadeMDIChild = TRUE;
			}
			else if (AreMDITabs ())
			{
				EnableMDITabs (FALSE);
				bCascadeMDIChild = TRUE;
			}

			if (bCascadeMDIChild)
			{
				hwndActive = (HWND) m_wndClientArea.SendMessage (WM_MDIGETACTIVE);
				m_wndClientArea.SendMessage (WM_MDICASCADE);
				::BringWindowToTop (hwndActive);
			}
		}
		break;

	case CMDITabOptions::MDITabsStandard:
		hwndActive = (HWND) m_wndClientArea.SendMessage (WM_MDIGETACTIVE);
		m_wndClientArea.PostMessage (WM_MDIMAXIMIZE, LPARAM(hwndActive), 0L);
		::BringWindowToTop (hwndActive);

		EnableMDITabs (TRUE,theApp.m_Options.m_bMDITabsIcons, theApp.m_Options.m_bTabsOnTop ? CMFCTabCtrl::LOCATION_TOP : CMFCTabCtrl::LOCATION_BOTTOM, TRUE, theApp.m_Options.m_nTabsStyle);

		GetMDITabs().EnableAutoColor (theApp.m_Options.m_bTabsAutoColor);
		GetMDITabs().EnableTabDocumentsMenu (theApp.m_Options.m_bMDITabsDocMenu);
		GetMDITabs().EnableTabSwap (theApp.m_Options.m_bDragMDITabs);
		GetMDITabs().SetTabBorderSize (theApp.m_Options.m_nMDITabsBorderSize);
		GetMDITabs().SetFlatFrame (theApp.m_Options.m_bFlatFrame);
		GetMDITabs().EnableCustomToolTips (theApp.m_Options.m_bCustomTooltips);
		GetMDITabs().EnableCustomToolTips (theApp.m_Options.m_bCustomTooltips);
		GetMDITabs().EnableActiveTabCloseButton (theApp.m_Options.m_bActiveTabCloseButton);
		break;

	case CMDITabOptions::MDITabbedGroups:
		hwndActive = (HWND) m_wndClientArea.SendMessage (WM_MDIGETACTIVE);
		m_wndClientArea.PostMessage (WM_MDIMAXIMIZE, LPARAM(hwndActive), 0L);
		::BringWindowToTop (hwndActive);

		params.m_tabLocation = theApp.m_Options.m_bTabsOnTop ? CMFCTabCtrl::LOCATION_TOP : CMFCTabCtrl::LOCATION_BOTTOM;
		params.m_style = theApp.m_Options.m_nTabsStyle;
		params.m_bTabCloseButton = !theApp.m_Options.m_bActiveTabCloseButton;
		params.m_bActiveTabCloseButton = theApp.m_Options.m_bActiveTabCloseButton;
		params.m_bAutoColor = theApp.m_Options.m_bTabsAutoColor;
		params.m_bDocumentMenu = theApp.m_Options.m_bMDITabsDocMenu;
		params.m_bEnableTabSwap = theApp.m_Options.m_bDragMDITabs;
		params.m_nTabBorderSize = theApp.m_Options.m_nMDITabsBorderSize;
		params.m_bTabIcons = theApp.m_Options.m_bMDITabsIcons;
		params.m_bFlatFrame = theApp.m_Options.m_bFlatFrame;
		params.m_bTabCustomTooltips = theApp.m_Options.m_bCustomTooltips;

		EnableMDITabbedGroups (TRUE, params);
		break;
	}

	// Some "Windows..." commands are non-relevant when all MDI child windows are always maximized:
	CList<UINT, UINT> lstCommands;

	if (theApp.m_Options.IsMDITabsDisabled())
	{
		lstCommands.AddTail (ID_WINDOW_CASCADE);
		lstCommands.AddTail (ID_WINDOW_TILE_HORZ);
		lstCommands.AddTail (ID_WINDOW_ARRANGE);
	}

	CMFCToolBar::SetNonPermittedCommands (lstCommands);

	if (bResetMDIChild)
	{
		// Adjust MDI child windows:
		BOOL bMaximize = !theApp.m_Options.IsMDITabsDisabled();

		HWND hwndT = ::GetWindow(m_hWndMDIClient, GW_CHILD);
		while (hwndT != NULL)
		{
			CMDIChildWndEx* pFrame = DYNAMIC_DOWNCAST(CMDIChildWndEx, CWnd::FromHandle(hwndT));
			if (pFrame != NULL)
			{
				ASSERT_VALID (pFrame);
				if (bMaximize)
				{
					pFrame->ModifyStyle(WS_SYSMENU, 0);
				}
				else
				{
					pFrame->ModifyStyle(0, WS_SYSMENU);
					pFrame->ShowWindow(SW_RESTORE);

					// Force a resize to happen on all the "restored" MDI child windows
					CRect rectFrame;
					pFrame->GetWindowRect(rectFrame);
					pFrame->SetWindowPos(NULL, -1, -1, rectFrame.Width() + 1, rectFrame.Height(), SWP_NOACTIVATE | SWP_NOZORDER | SWP_NOMOVE);
					pFrame->SetWindowPos(NULL, -1, -1, rectFrame.Width(), rectFrame.Height(), SWP_NOACTIVATE | SWP_NOZORDER | SWP_NOMOVE);

					pFrame->SendMessage(AFX_WM_CHANGEVISUALMANAGER);
				}
			}

			hwndT = ::GetWindow(hwndT, GW_HWNDNEXT);
		}
		if (bMaximize)
		{
			m_wndMenuBar.SetMaximizeMode (FALSE);
		}
	}

	if (m_wndWorkSpace.IsAutoHideMode ())
	{
		m_wndWorkSpace.BringWindowToTop ();
		CPaneDivider* pSlider = m_wndWorkSpace.GetDefaultPaneDivider ();
		if (pSlider != NULL)
		{
			pSlider->BringWindowToTop ();
		}
	}
	
	CMDIFrameWndEx::m_bDisableSetRedraw = theApp.m_Options.m_bDisableMDIChildRedraw;

    PostMessage(UM_RECALCLAYOUT);
}
void CMainFrame::OnApplicationLook(UINT id)
{
	CWaitCursor wait;

	theApp.m_nAppLook = id;

	switch (theApp.m_nAppLook)
	{
	case ID_VIEW_APPLOOK_WIN_2000:
		CMFCVisualManager::SetDefaultManager(RUNTIME_CLASS(CMFCVisualManager));
		break;

	case ID_VIEW_APPLOOK_OFF_XP:
		CMFCVisualManager::SetDefaultManager(RUNTIME_CLASS(CMFCVisualManagerOfficeXP));
		break;

	case ID_VIEW_APPLOOK_WIN_XP:
		CMFCVisualManagerWindows::m_b3DTabsXPTheme = TRUE;
		CMFCVisualManager::SetDefaultManager(RUNTIME_CLASS(CMFCVisualManagerWindows));
		break;

	case ID_VIEW_APPLOOK_OFF_2003:
		CMFCVisualManager::SetDefaultManager(RUNTIME_CLASS(CMFCVisualManagerOffice2003));
		CDockingManager::SetDockingMode(DT_SMART);
		break;

	case ID_VIEW_APPLOOK_VS_2005:
		CMFCVisualManager::SetDefaultManager(RUNTIME_CLASS(CMFCVisualManagerVS2005));
		CDockingManager::SetDockingMode(DT_SMART);
		break;

	case ID_VIEW_APPLOOK_VS_2008:
		CMFCVisualManager::SetDefaultManager(RUNTIME_CLASS(CMFCVisualManagerVS2008));
		CDockingManager::SetDockingMode(DT_SMART);
		break;

	case ID_VIEW_APPLOOK_WINDOWS_7:
		CMFCVisualManager::SetDefaultManager(RUNTIME_CLASS(CMFCVisualManagerWindows7));
		CDockingManager::SetDockingMode(DT_SMART);
		break;

	default:
		switch (theApp.m_nAppLook)
		{
		case ID_VIEW_APPLOOK_OFF_2007_BLUE:
			CMFCVisualManagerOffice2007::SetStyle(CMFCVisualManagerOffice2007::Office2007_LunaBlue);
			break;

		case ID_VIEW_APPLOOK_OFF_2007_BLACK:
			CMFCVisualManagerOffice2007::SetStyle(CMFCVisualManagerOffice2007::Office2007_ObsidianBlack);
			break;

		case ID_VIEW_APPLOOK_OFF_2007_SILVER:
			CMFCVisualManagerOffice2007::SetStyle(CMFCVisualManagerOffice2007::Office2007_Silver);
			break;

		case ID_VIEW_APPLOOK_OFF_2007_AQUA:
			CMFCVisualManagerOffice2007::SetStyle(CMFCVisualManagerOffice2007::Office2007_Aqua);
			break;
		}

		CMFCVisualManager::SetDefaultManager(RUNTIME_CLASS(CMFCVisualManagerOffice2007));
		CDockingManager::SetDockingMode(DT_SMART);
	}

	RedrawWindow(NULL, NULL, RDW_ALLCHILDREN | RDW_INVALIDATE | RDW_UPDATENOW | RDW_FRAME | RDW_ERASE);

	theApp.WriteInt(_T("ApplicationLook"), theApp.m_nAppLook);
}
void CMainFrame::OnMdiTabbed() 
{
	CMDIChildWndEx* pMDIChild = DYNAMIC_DOWNCAST(CMDIChildWndEx, MDIGetActive ());
	if (pMDIChild == NULL)
	{
		ASSERT (FALSE);
		return;
	}

	TabbedDocumentToControlBar (pMDIChild);
//	AfxMessageBox(_T("OnMDITabbed"));
}
void CMainFrame::SetProgressPos(int pos) 
{
	CString status;
	m_wndProgress.SetPos(pos);
	status.Format(_T("%d %% completed"), pos);
    CMFCRibbonBaseElement* rb = m_wndStatusBar.FindElement(ID_INDICATOR_PROGRESS_PANE);
    rb->SetText(status);
	m_wndStatusBar.Invalidate();
	m_wndStatusBar.UpdateWindow();
}
void CMainFrame::OnChkTraprmousedn()
{
	m_TrapRightMouseDown = !m_TrapRightMouseDown;
	((CTopoGraphicxGISView*)GetActiveView())->m_map.put_TrapRMouseDown(m_TrapRightMouseDown);
}
void CMainFrame::OnUpdateChkTraprmousedn(CCmdUI *pCmdUI)
{
	pCmdUI->SetCheck(m_TrapRightMouseDown);
	// TODO: Add your command update UI handler code here
}
void CMainFrame::OnChkvoice()
{
	if (!m_bCheckBoxVoice)
	{
		COMRuntime runtime;

		//COMRuntime runtime;
		SpeechReco::ISpeechRecoPtr ptr;
		//ptr.CreateInstance(L"D3CE54A2-9C8D-4EA0-AB31-2A97970F469A}");
		ptr.CreateInstance(L"SpeechRecoLib.Test");
		if (ptr != nullptr)
			{
				try
				{
					ptr->raw_StartSpeech();
					//ptr->StartSpeech();
				}
				catch (_com_error const & e)
				{
					AfxMessageBox((wchar_t*)e.ErrorMessage());
				}
			}

	    m_bCheckBoxVoice = !m_bCheckBoxVoice;
	}
	else
	{
		m_bCheckBoxVoice = !m_bCheckBoxVoice;
	}
}


void CMainFrame::OnUpdateChkvoice(CCmdUI *pCmdUI)
{
	pCmdUI->SetCheck(m_bCheckBoxVoice);
}


void CMainFrame::OnChkvoiceInput()
{
	// TODO: Add your command handler code here
}


void CMainFrame::OnUpdateChkvoiceInput(CCmdUI *pCmdUI)
{
	// TODO: Add your command update UI handler code here
}
#pragma endregion
#pragma region ObjectViews
LRESULT  CMainFrame::OnSetInputComboVisibility(WPARAM wp, LPARAM lp)
{
	bool bVisible = (bool)wp;

	m_wndInputBar.m_bOpenCombo = bVisible;
	m_wndInputBar.m_Prompts.Empty();
	return 0;
}
void CMainFrame::UpdateInputView(BOOL bResetInputView)
{
	m_bUseInputView = bResetInputView;
}
void CMainFrame::OnShowWindow(BOOL bShow, UINT nStatus)
{
	CMDIFrameWndEx::OnShowWindow(bShow, nStatus);

	// TODO: Add your message handler code here
}
BOOL CMainFrame::OnShowMDITabContextMenu(CPoint point, DWORD dwAllowedItems, BOOL bTabDrop)
{
	// TODO: Add your specialized code here and/or call the base class

	return CMDIFrameWndEx::OnShowMDITabContextMenu(point, dwAllowedItems, bTabDrop);
}
void CMainFrame::OnViewFolders()
{
	ShowPane(&m_wndFoldersBar, !(m_wndFoldersBar.GetStyle() & WS_VISIBLE), FALSE, TRUE);
	RecalcLayout();
	//m_ViewFolders = !m_wndFoldersBar.IsVisible();
}
void CMainFrame::OnUpdateViewFolders(CCmdUI* pCmdUI)
{
	pCmdUI->SetCheck(m_wndFoldersBar.IsVisible());
}
void CMainFrame::OnViewProperties()
{
	m_ViewProperties = !m_ViewProperties;
	ShowPane(&m_wndPropertiesBar, m_ViewProperties, FALSE, TRUE);
	RecalcLayout();
}
void CMainFrame::OnUpdateViewProperties(CCmdUI* pCmdUI)
{
	pCmdUI->SetCheck(m_ViewProperties);
}
void CMainFrame::OnViewWorkspace() 
{
	ShowPane (&m_wndWorkSpace,	!(m_wndWorkSpace.IsVisible ()),	FALSE, TRUE);
	RecalcLayout ();
}
void CMainFrame::OnUpdateViewWorkspace(CCmdUI* pCmdUI) 
{
	pCmdUI->SetCheck (m_wndWorkSpace.IsVisible ());
}
LRESULT CMainFrame::OnViewInputbox(WPARAM wp, LPARAM lp)
{
//	m_InputBox->ShowWindow(m_InputBox->IsWindowVisible() ? SW_HIDE : SW_SHOW);
	//RecalcLayout();
	return 0;
	
}
void CMainFrame::OnUpdateViewInputbox(CCmdUI* pCmdUI) 
{
//		pCmdUI->SetCheck(m_InputBox->IsWindowVisible());
}
void CMainFrame::OnViewStartpage()
{
	// TODO: Add your command handler code here
	CTopoGraphicxGISApp* pApp = static_cast<CTopoGraphicxGISApp*>(::AfxGetApp());
	m_ViewStartPage = !m_ViewStartPage;
	pApp->OnViewStartPage();
}
void CMainFrame::OnUpdateViewStartpage(CCmdUI *pCmdUI)
{
	pCmdUI->SetCheck(m_ViewStartPage);
	// TODO: Add your command update UI handler code here
}
void CMainFrame::OnViewInputwindow()
{
	ShowPane (&m_wndInputBar, m_wndInputBar.IsVisible() ? FALSE : TRUE, FALSE, TRUE);
	RecalcLayout ();
}
void CMainFrame::OnUpdateViewInputwindow(CCmdUI *pCmdUI)
{
	pCmdUI->SetCheck(m_wndInputBar.IsVisible());
}
void CMainFrame::OnViewOutput()
{
	m_ViewOutputWindow = !m_ViewOutputWindow;
	ShowPane (&m_wndOutputView, m_ViewOutputWindow, FALSE, TRUE);
	RecalcLayout();
}
void CMainFrame::OnUpdateViewOutput(CCmdUI* pCmdUI)
{
	pCmdUI->SetCheck(m_ViewOutputWindow);
}
void CMainFrame::OnViewMapPane()
{
	//ID_VIEW_MAPPANE
	m_ViewMapPane = !m_ViewMapPane;
	ShowPane(&m_wndMapPanel, m_ViewMapPane, FALSE, TRUE);
	RecalcLayout();
	
}
void CMainFrame::OnUpdateViewMapPane(CCmdUI* pCmdUI)
{
	pCmdUI->SetCheck(m_ViewMapPane);
}
void CMainFrame::OnViewCaptionBar()
{
	m_wndCaptionBar.ShowWindow(m_wndCaptionBar.IsVisible() ? SW_HIDE : SW_SHOW);
	RecalcLayout(FALSE);
}
void CMainFrame::OnUpdateViewCaptionBar(CCmdUI* pCmdUI)
{
	pCmdUI->SetCheck(m_wndCaptionBar.IsVisible());
}
LRESULT CMainFrame::OnOpenMapPanes(WPARAM wp, LPARAM lp)
{
	BOOL flag = (BOOL)wp;
	m_wndLegendView.ShowPane(flag, flag, flag);
	m_wndMapPanel.ShowPane(flag, flag, flag);
	LRESULT lResult(0);
	return lResult;
}

void CMainFrame::OnViewMaplegend()
{
	m_ViewLegendWindow = !m_ViewLegendWindow;
	ShowPane(&m_wndLegendView, m_ViewLegendWindow, FALSE, TRUE);
	RecalcLayout();
}

void CMainFrame::OnUpdateViewMaplegend(CCmdUI *pCmdUI)
{
	pCmdUI->SetCheck(m_ViewLegendWindow);
}
#pragma endregion

#pragma region InputBar
LRESULT  CMainFrame::OnGetInput(WPARAM wp, LPARAM lp)
{
	CStringArray strPrompts;
	INPUTMSG* inputmsg = (INPUTMSG*)lp;
	CString prompts = inputmsg->prompt;
	strPrompts.Add(inputmsg->prompt);
	int * code = new int[3];
	code[0] = inputmsg->PMsg;
	code[1] = inputmsg->PMsg;
	code[2] = inputmsg->PMsg;
	UINT rmsg2 = inputmsg->RMsg;
	CWnd* pfroWnd = inputmsg->SendingWnd;

	m_wndInputBar.GetInput(strPrompts, code, WM_USER_DRAW_GEOMETRIES, this, 2);
	//m_wndInputBar.GetInput(strPrompts, rmsg, rmsg2, pfroWnd);
//	}
	return 0;
}
LRESULT  CMainFrame::OnAddStr2InputCombo(WPARAM wp, LPARAM lp)
{
	INPUTMSG* inputmsg = (INPUTMSG*)lp;
	CString str = inputmsg->prompt;

	if (str.IsEmpty())
		return 0;
//	if (!m_bUseInputView)
//	{
//		if (m_InputBox->m_CtrlInputItem.FindStringExact(-1, str) != -1)
//			return 0;
//		m_InputBox->m_CtrlInputItem.AddString(str);
//	}
//	else
//	{
		if (m_wndInputBar.m_CtrlInputItem.FindStringExact(-1, str) != -1)
			return 0;
		m_wndInputBar.m_CtrlInputItem.AddString(str);
//	}
	return 0;
}
LRESULT  CMainFrame::OnGetResponse(WPARAM wp, LPARAM lp)
{
	int index = (int)(WPARAM)wp;
	if (m_Response.GetSize() == 0)
		m_Response.SetSize(2);
	for (int i = 0; i < index; i++)
	{
			m_Response.SetAt(index, m_wndInputBar.m_Responses[i]);
//		}
	}
	return 0;
}
LRESULT  CMainFrame::OnAdd2Default(WPARAM wp, LPARAM lp)
{
	INPUTMSG* inputmsg = (INPUTMSG*)lp;
	CString str = inputmsg->prompt;

//	if (!m_bUseInputView)
//	{
//		m_InputBox->m_DefaultEntry += str + _T(" ");
//	}
//	else
//	{
		m_wndInputBar.m_DefaultEntry += str + _T(" ");
//	}
	return 0;

}
LRESULT  CMainFrame::OnMessageInput(WPARAM wp, LPARAM lp)
{
	UINT rmsg = UINT(wp);
		m_wndInputBar.SendMessage(rmsg);
//	}
	return 0;
}
LRESULT  CMainFrame::OnGetResponseSize(WPARAM wp, LPARAM lp)
{

		m_ResponseSize = m_wndInputBar.m_Responses.GetSize();
//	}
	return 0;
}
#pragma endregion

#pragma region Tools
void CMainFrame::OnToolsProjection()
{
	CMDIChildWndEx* pChild = (CMDIChildWndEx*)MDIGetActive();
	// Get the active view attached to the active MDI child window.
	CTopoGraphicxGISView* pView = (CTopoGraphicxGISView*)pChild->GetActiveView();
	if(pView != NULL)
	    pView->SendMessage(ID_TOOLS_PROJECTION);

}
void CMainFrame::OnToolsCalculator()
{
	
	CString s;
	Calculator(s, NULL);
/*
	CMDIChildWndEx* pChild = (CMDIChildWndEx*)MDIGetActive();
	// Get the active view attached to the active MDI child window.
	CTopoGraphicxGISView* pView = (CTopoGraphicxGISView*)pChild->GetActiveView();
	if (pView != NULL)
		pView->SendMessage(ID_TOOLS_CALCULATOR);
	*/
}
void CMainFrame::OnToolsTileprovider()
    {// By Ribbon Menu item
	/*
	CMFCRibbonComboBox* pComboBox = DYNAMIC_DOWNCAST(CMFCRibbonComboBox, m_wndRibbonBar.FindByID(ID_TOOLS_TILEPROVIDER));
    int nSel = pComboBox->GetCurSel();
	m_TileProvider = safe_cast<tkTileProvider>(nSel);
    GetActiveView()->SendMessage(WM_USER_TOOLS_TILESPROVIDER, (WPARAM)m_TileProvider, (LPARAM)(IDR_MENU_ITEM_1 + nSel));
*/
	
    // TODO: Add your command handler code here
    }
void CMainFrame::OnToolsGeoreferencer()
        {
        CGeoReferenceDlg geoRef;
        if(geoRef.DoModal() == IDOK)
            {
            }
        }
void CMainFrame::OnToolsProjectionSetparameters()
	{
    /*
	CProjectionControl pc;
        using namespace _MapWinGIS;

	if(pc.DoModal() == IDOK)
    {
	CString projFile = _T("ProjectionText.proj");
	VARIANT_BOOL retVal = false;
	IGeoProjectionPtr pProj; 
	pProj.CreateInstance(__uuidof(_MapWinGIS::GeoProjection));
    int epsgCode = pc.m_epsgCode;
    m_WKT = pc.m_WKT;
    bool IsLocal = m_WKT.Find(_T("UTM")) == -1? true : false;
    CString str, Name, Desc, Value;
    double CentralMeridian = s2d(GetGeoParameter(m_WKT, _T("central_meridian")));
    double FalseNorthing = s2d(GetGeoParameter(m_WKT, _T("false_northing")));
    double FalseEasting = s2d(GetGeoParameter(m_WKT, _T("false_easting")));
    double LatitudeOfOrigin = s2d(GetGeoParameter(m_WKT, _T("latitude_of_origin")));
    double ScaleFactor = s2d(GetGeoParameter(m_WKT, _T("scale_factor")));
    CString Ellipsoid = GetGeoParameter(m_WKT, _T("SPHEROID"), true);
    CString TOWGS84 = GetGeoParameter(m_WKT, _T("TOWGS84"), true);
  //  bool IsLocal = pc.IsLocal;
    CString ProjectionName = pc.ProjectionName;
    CString strName = pc.Name;
	//	if(!pProj->ReadFromFile(projFile.AllocSysString(), &retVal))
    //        pProj->TryAutoDetectEpsg(&epsgCode, &retVal);
//       BSTR name;
//       double* dValue;
//       VARIANT_BOOL *bVar;
    //pProj->get_IsLocal(bVar);
    int index;
    bool selflag = m_SelectProj[0] == _T('T');
    bool toPropMenu = m_SelectProj[0] == _T('T') || m_SelectProj[0] == _T('S');

    Name = _T("Projection Grid");

    CMFCPropertyGridProperty *pSection = CPropertiesViewBar::AddSection(m_SelectProj);
   if(toPropMenu)// change properties
        {

            Value = strName;
            Desc = m_WKT;//_T("Click to set new Local/UTM Grid");
                if(selflag)
                    theApp.m_nProjectionNameT = index = PROPDATA::Index++;
                else
                    theApp.m_nProjectionNameS = index = PROPDATA::Index++;

            if(m_wndPropertiesBar.IsDefined((DWORD_PTR)index))
                {
                    LPARAM lParam = (LPARAM)(LPTSTR)Value.AllocSysString(); 
                    WPARAM wParam = (WPARAM)(DWORD_PTR)index;
                    m_wndPropertiesBar.SendMessage(WM_USER_INSERT_PROPERTY_VALUES, wParam, lParam);
                }
            else
                CPropertiesViewBar::AddStringItem(pSection, Name, Value, Desc, index, false);
            theApp.PropertyMap.SetAt(Name, Value);

            Name = m_SelectProj + _T("ScaleFactor");
            Desc = m_SelectProj + _T(" Grid Scale Factor");
            Value.Format(_T("%f"), ScaleFactor);
                if(selflag)
                    theApp.m_nScaleFactorT = index = PROPDATA::Index++;
                else
                    theApp.m_nScaleFactorS = index = PROPDATA::Index++;
            if(m_wndPropertiesBar.IsDefined((DWORD_PTR)index))
                {
                    LPARAM lParam = (LPARAM)(LPTSTR)Value.AllocSysString(); 
                    WPARAM wParam = (WPARAM)(DWORD_PTR)index;
                    m_wndPropertiesBar.SendMessage(WM_USER_INSERT_PROPERTY_VALUES, wParam, lParam);
                }
            else
                CPropertiesViewBar::AddStringItem(pSection, Name, Value, Desc, index, false);
            theApp.PropertyMap.SetAt(Name, Value);

            Value.Format(_T("%f"), CentralMeridian);
            Name =m_SelectProj + _T("CentralMeridian");
            Desc = m_SelectProj + _T(" Grid Central Meridian");
                if(selflag)
                    theApp.m_nCentralMeridianT = index = PROPDATA::Index++;
                else
                    theApp.m_nCentralMeridianS = index = PROPDATA::Index++;
            if(m_wndPropertiesBar.IsDefined((DWORD_PTR)index))
                {
                    LPARAM lParam = (LPARAM)(LPTSTR)Value.AllocSysString(); 
                    WPARAM wParam = (WPARAM)(DWORD_PTR)index;
                    m_wndPropertiesBar.SendMessage(WM_USER_INSERT_PROPERTY_VALUES, wParam, lParam);
                }
            else
                CPropertiesViewBar::AddStringItem(pSection, Name, Value, Desc, index, false);
            theApp.PropertyMap.SetAt(Name, Value);

            Value.Format(_T("%f"), FalseNorthing);
            Name =m_SelectProj + _T("FalseNorthing");
            Desc = m_SelectProj + _T(" Local Grid False Northing");
                if(selflag)
                    theApp.m_nFalseNorthingT = index = PROPDATA::Index++;
                else
                    theApp.m_nFalseNorthingS = index = PROPDATA::Index++;
            if(m_wndPropertiesBar.IsDefined((DWORD_PTR)index))
                {
                    LPARAM lParam = (LPARAM)(LPTSTR)Value.AllocSysString(); 
                    WPARAM wParam = (WPARAM)(DWORD_PTR)index;
                    m_wndPropertiesBar.SendMessage(WM_USER_INSERT_PROPERTY_VALUES, wParam, lParam);
                }
            else
                CPropertiesViewBar::AddStringItem(pSection, Name, Value, Desc, index, false);
            theApp.PropertyMap.SetAt(Name, Value);

            Value.Format(_T("%f"), FalseEasting);
            Name =m_SelectProj + _T("FalseEasting");
            Desc = m_SelectProj + _T("Grid False Easting");
                if(selflag)
                    theApp.m_nFalseEastingT = index = PROPDATA::Index++;
                else
                    theApp.m_nFalseEastingS = index = PROPDATA::Index++;
            if(m_wndPropertiesBar.IsDefined((DWORD_PTR)index))
                {
                    LPARAM lParam = (LPARAM)(LPTSTR)Value.AllocSysString(); 
                    WPARAM wParam = (WPARAM)(DWORD_PTR)index;
                    m_wndPropertiesBar.SendMessage(WM_USER_INSERT_PROPERTY_VALUES, wParam, lParam);
                }
            else
                CPropertiesViewBar::AddStringItem(pSection, Name, Value, Desc, index, false);
            theApp.PropertyMap.SetAt(Name, Value);

            Value.Format(_T("%f"), LatitudeOfOrigin);
            Name =m_SelectProj + _T("LatitudeOfOrigin");
            Desc = m_SelectProj + _T(" Grid Latitude Of Origin");
                if(selflag)
                    theApp.m_nLatitudeOfOriginT = index = PROPDATA::Index++;
                else
                    theApp.m_nLatitudeOfOriginS = index = PROPDATA::Index++;
            if(m_wndPropertiesBar.IsDefined((DWORD_PTR)index))
                {
                    LPARAM lParam = (LPARAM)(LPTSTR)Value.AllocSysString(); 
                    WPARAM wParam = (WPARAM)(DWORD_PTR)index;
                    m_wndPropertiesBar.SendMessage(WM_USER_INSERT_PROPERTY_VALUES, wParam, lParam);
                }
            else
                CPropertiesViewBar::AddStringItem(pSection, Name, Value, Desc, index, false);
            theApp.PropertyMap.SetAt(Name, Value);
            /*
            Value.Format(_T("%f"), LongitudeOfOrigin);
            Name =_T("LocalGridLongitudeOfOrigin");
            Desc = _T("Local Grid Longitude Of Origin");
            index = PROPDATA::Index++;
            if(m_wndPropertiesBar.IsDefined((DWORD_PTR)index))
                {
                    LPARAM lParam = (LPARAM)(LPTSTR)Value.AllocSysString(); 
                    WPARAM wParam = (WPARAM)(DWORD_PTR)index;
                    m_wndPropertiesBar.SendMessage(WM_USER_INSERT_PROPERTY_VALUES, wParam, lParam);
                }
            else
                CPropertiesViewBar::AddStringItem(pSection, Name, Value, Desc, index++, false);
            theApp.PropertyMap.SetAt(Name, Value);
            
        }
    else
        {

            Value = strName;
            Desc = m_WKT;//_T("Click to set new Local/UTM Grid");
            index = PROPDATA::Index++;
            if(m_wndPropertiesBar.IsDefined((DWORD_PTR)index))
                {
                    LPARAM lParam = (LPARAM)(LPTSTR)Value.AllocSysString(); 
                    WPARAM wParam = (WPARAM)(DWORD_PTR)index;
                    m_wndPropertiesBar.SendMessage(WM_USER_INSERT_PROPERTY_VALUES, wParam, lParam);
                }
            else
                CPropertiesViewBar::AddStringItem(pSection, Name, Value, Desc, index++, false);
            theApp.PropertyMap.SetAt(Name, Value);

            Name = m_SelectProj + _T("ScaleFactor");
            Desc = m_SelectProj + _T(" Grid Scale Factor");
            Value.Format(_T("%f"), ScaleFactor);
            index = PROPDATA::Index++;
            if(m_wndPropertiesBar.IsDefined((DWORD_PTR)index))
                {
                    LPARAM lParam = (LPARAM)(LPTSTR)Value.AllocSysString(); 
                    WPARAM wParam = (WPARAM)(DWORD_PTR)index;
                    m_wndPropertiesBar.SendMessage(WM_USER_INSERT_PROPERTY_VALUES, wParam, lParam);
                }
            else
                CPropertiesViewBar::AddStringItem(pSection, Name, Value, Desc, index++, false);
            theApp.PropertyMap.SetAt(Name, Value);

            Value.Format(_T("%f"), CentralMeridian);
            Name =m_SelectProj + _T("CentralMeridian");
            Desc = m_SelectProj + _T(" Grid Central Meridian");
            index = PROPDATA::Index++;
            if(m_wndPropertiesBar.IsDefined((DWORD_PTR)index))
                {
                    LPARAM lParam = (LPARAM)(LPTSTR)Value.AllocSysString(); 
                    WPARAM wParam = (WPARAM)(DWORD_PTR)index;
                    m_wndPropertiesBar.SendMessage(WM_USER_INSERT_PROPERTY_VALUES, wParam, lParam);
                }
            else
                CPropertiesViewBar::AddStringItem(pSection, Name, Value, Desc, index++, false);
            theApp.PropertyMap.SetAt(Name, Value);

            Value.Format(_T("%f"), FalseNorthing);
            Name =m_SelectProj + _T("FalseNorthing");
            Desc = m_SelectProj + _T(" Grid False Northing");
      //      theApp.m_nFalseNorthing = index = PROPDATA::Index++;
            if(m_wndPropertiesBar.IsDefined((DWORD_PTR)index))
                {
                    LPARAM lParam = (LPARAM)(LPTSTR)Value.AllocSysString(); 
                    WPARAM wParam = (WPARAM)(DWORD_PTR)index;
                    m_wndPropertiesBar.SendMessage(WM_USER_INSERT_PROPERTY_VALUES, wParam, lParam);
                }
            else
                CPropertiesViewBar::AddStringItem(pSection, Name, Value, Desc, index++, false);
            theApp.PropertyMap.SetAt(Name, Value);

            Value.Format(_T("%f"), FalseEasting);
            Name =m_SelectProj + _T("FalseEasting");
            Desc = m_SelectProj + _T(" Grid False Easting");
        //    theApp.m_nFalseEasting = index = PROPDATA::Index++;
            if(m_wndPropertiesBar.IsDefined((DWORD_PTR)index))
                {
                    LPARAM lParam = (LPARAM)(LPTSTR)Value.AllocSysString(); 
                    WPARAM wParam = (WPARAM)(DWORD_PTR)index;
                    m_wndPropertiesBar.SendMessage(WM_USER_INSERT_PROPERTY_VALUES, wParam, lParam);
                }
            else
                CPropertiesViewBar::AddStringItem(pSection, Name, Value, Desc, index++, false);
            theApp.PropertyMap.SetAt(Name, Value);

            Value.Format(_T("%f"), LatitudeOfOrigin);
            Name =m_SelectProj + _T("LatitudeOfOrigin");
            Desc = m_SelectProj + _T(" Grid Latitude Of Origin");
            index = PROPDATA::Index++;
            if(m_wndPropertiesBar.IsDefined((DWORD_PTR)index))
                {
                    LPARAM lParam = (LPARAM)(LPTSTR)Value.AllocSysString(); 
                    WPARAM wParam = (WPARAM)(DWORD_PTR)index;
                    m_wndPropertiesBar.SendMessage(WM_USER_INSERT_PROPERTY_VALUES, wParam, lParam);
                }
            else
                CPropertiesViewBar::AddStringItem(pSection, Name, Value, Desc, index++, false);
            theApp.PropertyMap.SetAt(Name, Value);
        }

    Value = Ellipsoid;
    Name = m_SelectProj + _T("SPHEROID");
    Desc = m_SelectProj + _T("Ellipsoid");
    theApp.m_nEllipsoid = index = PROPDATA::Index++;
    if(m_wndPropertiesBar.IsDefined((DWORD_PTR)index))
        {
            LPARAM lParam = (LPARAM)(LPTSTR)Value.AllocSysString(); 
            WPARAM wParam = (WPARAM)(DWORD_PTR)index;
            m_wndPropertiesBar.SendMessage(WM_USER_INSERT_PROPERTY_VALUES, wParam, lParam);
        }
    else
        CPropertiesViewBar::AddStringItem(pSection, Name, Value, Desc, index, false);
    theApp.PropertyMap.SetAt(Name, Value);

    Value = TOWGS84;
    Name =m_SelectProj + _T("Parameters");
    Desc = m_SelectProj + _T("Transfomation Parameters");
    theApp.m_nTOWGS84 = index = PROPDATA::Index++;
    if(m_wndPropertiesBar.IsDefined((DWORD_PTR)index))
        {
            LPARAM lParam = (LPARAM)(LPTSTR)Value.AllocSysString(); 
            WPARAM wParam = (WPARAM)(DWORD_PTR)index;
            m_wndPropertiesBar.SendMessage(WM_USER_INSERT_PROPERTY_VALUES, wParam, lParam);
        }
    else
        CPropertiesViewBar::AddStringItem(pSection, Name, Value, Desc, index, false);
    theApp.PropertyMap.SetAt(Name, Value);
    m_wndPropertiesBar.SendMessage(WM_USER_ADDGROUP_PROPERTIES, 0, (LPARAM)pSection);
   };*/

}
void CMainFrame::OnToolsRtklaunch()
{

		STARTUPINFO si;
		PROCESS_INFORMATION pi;

		ZeroMemory(&si, sizeof(si));
		si.cb = sizeof(si);
		ZeroMemory(&pi, sizeof(pi));

		TCHAR szCmdline[] = _T("rtklib\\rtkLaunch.exe");

		// Start the child process. 
		if (!CreateProcess(NULL,   // No module name (use command line)
			szCmdline,        // Command line
			NULL,           // Process handle not inheritable
			NULL,           // Thread handle not inheritable
			FALSE,          // Set handle inheritance to FALSE
			0,              // No creation flags
			NULL,           // Use parent's environment block
			NULL,           // Use parent's starting directory 
			&si,            // Pointer to STARTUPINFO structure
			&pi)            // Pointer to PROCESS_INFORMATION structure
			)
		{
			AfxMessageBox(_T("CreateProcess failed (%d).\n"), GetLastError());
			return;
		}

		// Wait until child process exits.
		//WaitForSingleObject(pi.hProcess, INFINITE);

		// Close process and thread handles. 
		CloseHandle(pi.hProcess);
		CloseHandle(pi.hThread);
}
#pragma endregion

void CMainFrame::OnEditCut()
    {
    // TODO: Add your command handler code here
    }

/*
void CMainFrame::OnTimer(UINT_PTR nIDEvent)
{
	// TODO: Add your message handler code here and/or call default
	theApp.m_desktopAlert->SetValues(theApp.m_strText, theApp.m_strLink);

//	CMDIFrameWndEx::OnTimerrojection(nIDEvent);
}


void CMainFrame::OnLButtonDblClk(UINT nFlags, CPoint point)
{
//	CMDIFrameWnd *pFrame = (CMDIFrameWnd*)AfxGetApp()->GetMainWnd();

// Get the active MDI child window.
	CMDIChildWndEx *pChild = (CMDIChildWndEx *)MDIGetActive();

// Get the active view attached to the active MDI child window.
//	CMyView *pView = (CMyView*)pChild->GetActiveView();
	pChild->GetActiveView()->OnLButtonDblClk(nFlags, point);
//	CMDIFrameWndEx::OnLButtonDblClk(nFlags, point);
}

void CMainFrame::OnProjectionSetparameters()
{
	theApp.SetGrid();
	// TODO: Add your command handler code here
}
*/





void CMainFrame::ProcessMapID(UINT ID)
        {
        }

CString CMainFrame::GetGeoParameter(CString WKT, CString strParam, bool ell)
    {
      CString stReturn;
      if(!ell)
           {
                int index = WKT.Find(strParam);
                int j = strParam.GetLength() + index;
                int e = WKT.Find(']',strParam.GetLength() + index);
                stReturn = WKT.Mid(j+2, e - j - 2);
           }
       else
           {
                int index = WKT.Find(strParam);
                int j = strParam.GetLength() + index + 2;
                int e = WKT.Find('A',strParam.GetLength() + index);
                stReturn = WKT.Mid(j+2, e - j - 2);
                while (!isdigit(stReturn[stReturn.GetLength()]))// remove trailling non-digit chars
                    stReturn = stReturn.Left(stReturn.GetLength() - 1);
                while (!isdigit(stReturn[0]))// remove starting non-digit chars
                    stReturn = stReturn.Right(stReturn.GetLength() - 1);
           }
           return stReturn;
    }

#pragma region Settings
void CMainFrame::OnSettingProjectiontarget()
	{
    	m_bSettingTargetProj = false;
        m_SelectProj = _T("Target Projection");
         OnToolsProjectionSetparameters();
    }

void CMainFrame::OnUpdateSettingProjectiontarget(CCmdUI *pCmdUI)
	{
    pCmdUI->Enable(m_bSettingTargetProj);
	}

void CMainFrame::OnSettingProjectionsource()
	{
    	m_bSettingSourceProj = false;
        m_SelectProj = _T("Source Projection");
		OnToolsProjectionSetparameters();
	}

void CMainFrame::OnUpdateSettingProjectionsource(CCmdUI *pCmdUI)
	{
	pCmdUI->Enable(m_bSettingSourceProj);
	}
void CMainFrame::OnZoomSettings()
    {
        theApp.ZoomSettings();
    }
void CMainFrame::OnAppSettings()
{
	theApp.OnAppSettings();
}
#pragma endregion
/*
void CMainFrame::OnRibbonBtnVoiceInput()
{
	m_bCheckBoxVoice = !m_bCheckBoxVoice;

	//COMRuntime runtime;
	SpeechReco::ISpeechRecoPtr ptr;
	ptr.CreateInstance(L"D3CE54A2-9C8D-4EA0-AB31-2A97970F469A}");
	//ptr.CreateInstance(L"SpeechRecoLib.Test");
	if (m_bCheckBoxVoice)
	{
		if (ptr != nullptr)
		{
			try
			{
				ptr->StartSpeech();
			}
			catch (_com_error const & e)
			{
				AfxMessageBox((wchar_t*)e.ErrorMessage());
			}
		}

	}
	else
	{
		//if (ptr != nullptr)
		//	ptr->Cleaup();
	}

}

void CMainFrame::OnUpdateRibbonBtnVoiceInput(CCmdUI* pCmdUI)
{
	pCmdUI->SetCheck(m_bCheckBoxVoice);
}
*/


LRESULT CMainFrame::OnTransPlot(WPARAM wp, LPARAM lp)
{
//	int nPoints = (int)wp;
//	CArray<CTransPoint, CTransPoint &> *tpArray = (CArray<CTransPoint, CTransPoint &> *)lp;
	CMDIChildWndEx *pChild = (CMDIChildWndEx *)MDIGetActive();
	// Get the active view attached to the active MDI child window.
	CTopoGraphicxGISView *pView = (CTopoGraphicxGISView*)pChild->GetActiveView();
	SendMessage(WM_USER_TRANS_PLOT, wp, lp);
	return (LRESULT)0;
}



void CMainFrame::OnToolsEntry()
{
	// TODO: Add your command handler code here
}


