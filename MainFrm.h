//namespace TopoGraphicxGIS {

// MainFrm.h : interface of the CMainFrame class
//

#pragma once
#include "CalendarBar.h"
#include "FolderBar.h"
#include "LegendView.h"
#include "OutputView.h"
#include "InputView.h"
#include "FileView.h"
#include "MapPanel.h"
#include "WorkspaceBar.h"
#include "PropertiesViewBar.h"
#include "Resource.h"
//#include "TopoGraphicxGISView.h"
#include "tpms\msflexgrid.h"
#include "startpage.h"

#ifdef _DEBUG
#import "C:\\TopoGraphicxGIS20\\Debug\\SpeechReco.tlb"  
#elif NDEBUG
#import "C:\\TopoGraphicxGIS20\\Release\\SpeechReco.tlb"
#endif

//using namespace System::Collections;

class CMSFlexGrid;
class CTopoGraphicxGISView;

class COutlookBar : public CMFCOutlookBar
{
	virtual BOOL AllowShowOnPaneMenu() const { return TRUE; }
	virtual void GetPaneName(CString& strName) const { BOOL bNameValid = strName.LoadString(IDS_OUTLOOKBAR); ASSERT(bNameValid); if (!bNameValid) strName.Empty(); }
};
struct COMRuntime
{
	COMRuntime() { CoInitialize(NULL); }
	~COMRuntime() { CoUninitialize(); }
};
struct INPUTMSG
{
	CString prompt;
	UINT PMsg;// prompting window message
	UINT RMsg;// Replying window message
	CWnd* SendingWnd;// window sending pMsg
	int flag;// flag to interprete message
};

class CMainFrame : public CMDIFrameWndEx
{
	DECLARE_DYNAMIC(CMainFrame)
public:
	CMainFrame();

// Attributes
public:
	// handles for inter module communications
	HWND m_asHandle; // atro
	HWND m_liHandle;
	HWND m_feHandle; // fees
	HWND m_leHandle; // level
	HWND m_reHandle; // register
	HWND m_DWHandle; // drawing
	HWND m_DbHandle;// database module handle 
	HWND m_RHandle;// report module handle 

// Operations
public:
//	void ActivateByTab();
	CMSFlexGrid m_GridFile;
	CStartPage* m_pStartPage;
	CString m_XPos;
	CString m_YPos;
	CString m_strZone;
	CString m_XLat;
	CString m_YLon;
	CString m_ProjectionName;
    CString GetGeoParameter(CString WKT, CString strParam, bool ell=false);
	BOOL m_bUseInputView;
	void UpdateInputView(BOOL bResetInputView);
	void UpdateMDITabs(BOOL bResetMDIChild);
	CMDIChildWndEx* CreateDocumentWindow (LPCTSTR lpcszDocName);
	COLORREF GetColorFromColorButton(int nButtonID);


// Overrides
public:
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
	virtual BOOL LoadFrame(UINT nIDResource, DWORD dwDefaultStyle = WS_OVERLAPPEDWINDOW | FWS_ADDTOTITLE, CWnd* pParentWnd = NULL, CCreateContext* pContext = NULL);

// Implementation
	virtual ~CMainFrame();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif
	virtual BOOL OnShowMDITabContextMenu(CPoint point, DWORD dwAllowedItems, BOOL bTabDrop);
	public:
	CMFCShellTreeCtrl& GetFolders ();
    void SetCurrFolder (LPCTSTR lpszPath);

	CMFCCaptionBar    m_wndCaptionBar;
	COutputViewBar m_wndOutputView;
	CInputViewBar m_wndInputBar;
	void FillOutputWindow(CStringArray* sa);
	CLegendView        m_wndLegendView;
    CMapPanel m_wndMapPanel;
    CFileView m_wndFileView;
	CPropertiesViewBar m_wndPropertiesBar;
	CMFCRibbonButton* m_ribButton;
	BOOL m_TrapRightMouseDown;
protected:  // control bar embedded members
	CFolderBar		  m_wndFoldersBar;
	CMFCMenuBar       m_wndMenuBar;
	CMFCToolBar       m_wndToolBar;
	CMFCRibbonStatusBar  m_wndStatusBar;
	CMFCToolBarImages m_UserImages;
	COutlookBar       m_wndNavigationBar;
	CCalendarBar      m_wndCalendar;
	CWorkspaceBar	  m_wndWorkSpace;
    CEditView         m_wndAddress;
	BOOL              m_bCheckBoxVoice;
public:
	// Ribbon bar for the application
	CMFCRibbonBar  m_wndRibbonBar;
//    CWordArray m_Provider;
	void MakeCategoryActive(int nIndex);
	void GetContextMenu(int nIndex);
	// Generated message map functions
protected:
	afx_msg void OnToolsProjection();
	afx_msg LRESULT OnTransPlot(WPARAM wp, LPARAM lp);
	afx_msg LRESULT OnMessageInput(WPARAM wp, LPARAM lp);
	afx_msg LRESULT OnGetInput(WPARAM wp, LPARAM lp);
	afx_msg LRESULT OnAddStr2InputCombo(WPARAM wp, LPARAM lp);
	afx_msg LRESULT OnGetResponse(WPARAM wp, LPARAM lp);
	afx_msg LRESULT OnAdd2Default(WPARAM wp, LPARAM lp);
	afx_msg LRESULT OnGetResponseSize(WPARAM wp, LPARAM lp);
	afx_msg LRESULT OnSetInputComboVisibility(WPARAM wp, LPARAM lp);
	afx_msg LRESULT OnLoadRibbon(WPARAM wp, LPARAM lp);
	afx_msg void OnRibbonOptions(UINT id);
	afx_msg void OnUserTooling(UINT id);
    afx_msg LRESULT OnUpdatePropertyItem(WPARAM wp, LPARAM lp);
	afx_msg LRESULT OnOpenMapPanes(WPARAM wp, LPARAM lp);
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnWindowManager();
	afx_msg void OnViewCustomize();
	afx_msg void OnAppSettings();
	afx_msg LRESULT OnToolbarCreateNew(WPARAM wp, LPARAM lp);
	afx_msg LRESULT OnHelpKeyboardmap(WPARAM wp, LPARAM lp);
	afx_msg LRESULT OnViewInputbox(WPARAM wp, LPARAM lp);
	afx_msg LRESULT OnAddPropertyGroup(WPARAM wp, LPARAM lp);
	afx_msg void OnApplicationLook(UINT id);
	afx_msg void OnUpdateApplicationLook(CCmdUI* pCmdUI);
	afx_msg void OnOptions();
	afx_msg void OnMdiTabbed();
	afx_msg void OnUpdateMdiTabbed(CCmdUI* pCmdUI);
	afx_msg void OnMailMe();
	afx_msg void OnUpdateTime(CCmdUI* pCmdUI);
	afx_msg void OnUpdateDate(CCmdUI* pCmdUI);
	afx_msg void OnPos();
	afx_msg void OnUpdatePos(CCmdUI* pCmdUI);
	afx_msg void OnToolsCalculator();
	afx_msg void OnHomePage();
	void OnLink(UINT nID);

	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
//	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg void OnChildActivate();
	afx_msg void OnMDIActivate(BOOL bActivate, CWnd* pActivateWnd, CWnd* pDeactivateWnd);
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
	afx_msg BOOL OnCopyData(CWnd* pWnd, COPYDATASTRUCT* pCopyDataStruct);
    afx_msg void OnSlider();
    afx_msg void OnZoomSettings();
    afx_msg void OnUpdateSlider(CCmdUI* pCmdUI);
	DECLARE_MESSAGE_MAP()
	void ShowPanelCategory(BOOL bShow=FALSE, CString strCat= _T("Map"));
	void AddPanelToTools(CString panel=_T("Tools"));
	BOOL CreateOutlookBar(CMFCOutlookBar& bar, UINT uiID, CMFCShellTreeCtrl& tree, CCalendarBar& calendar, int nInitialWidth);
	BOOL CreateCaptionBar();
	BOOL CreateDockingBars();
    BOOL CreateStatusBar();
	void SetDockingBarsIcons(BOOL bHiColorIcons);
//	int FindFocusedOutlookWnd(CMFCOutlookBarTabCtrl** ppOutlookWnd);

	CMFCOutlookBarTabCtrl* FindOutlookParent(CWnd* pWnd);
	CMFCOutlookBarTabCtrl* m_pCurrOutlookWnd;
	CMFCOutlookBarPane*    m_pCurrOutlookPage;
	CMFCRibbonButton*  m_statusBarButtons;
//	int m_nTimer;
public:
    CMFCRibbonSlider* m_ribbonSlider;
    int m_PrevsliderPos;
    void SetSlider(int pos, int zoomMin, int zoomMax);
	CProgressCtrl	m_wndProgress;
	CStringArray m_Response;
	int m_ResponseSize;
    int m_TileProvider;
    BOOL bItemChecked;
// Operations
public:
	void SetProgressPos(int pos);
//	void CreateInputBox();
	int m_nTimePaneNo;
	int m_nDatePaneNo;
	int m_nPosPaneNo;
	int m_nScalePaneNo;
	UINT	m_nAppLook;
	UINT m_nStatusPane1ID;
	UINT m_nStatusPane1Style;
	INT  m_nStatusPane1Width;
	bool m_ViewWorkSpace;
	bool m_ViewOutputWindow;
	bool m_ViewInputWindow;
	bool m_ViewLegendWindow;
	bool m_ViewStartPage;
	bool m_ViewFolders;
	bool m_ViewCaptionBar;
	bool m_ViewProperties;
	bool m_ViewMapPane;
	CString m_Scale;
	CString m_PosString;
	long m_epsgCode;
	CString m_WKT;
    CString m_SelectProj;
	bool m_bSettingSourceProj;
	bool m_bSettingTargetProj;
	bool SetCaptionBarText(CString CaptionText);
	afx_msg void OnToolsLoadmodules();
	afx_msg void OnViewInputwindow();
	afx_msg void OnUpdateViewInputwindow(CCmdUI *pCmdUI);
	afx_msg void OnViewStartpage();
	afx_msg void OnUpdateViewStartpage(CCmdUI *pCmdUI);
	afx_msg void OnViewFolders();
	afx_msg void OnUpdateViewFolders(CCmdUI* pCmdUI);
	afx_msg void OnViewCaptionBar();
	afx_msg void OnUpdateViewCaptionBar(CCmdUI* pCmdUI);
	afx_msg void OnViewOutput();
	afx_msg void OnUpdateViewOutput(CCmdUI* pCmdUI);
	afx_msg void OnViewWorkspace();
	afx_msg void OnUpdateViewWorkspace(CCmdUI* pCmdUI);
	afx_msg void OnUpdateViewInputbox(CCmdUI* pCmdUI);
	afx_msg void OnViewProperties();
	afx_msg void OnUpdateViewProperties(CCmdUI* pCmdUI);
	afx_msg void OnViewMapPane();
	afx_msg void OnUpdateViewMapPane(CCmdUI* pCmdUI);
    afx_msg void OnEditCut();
    afx_msg void OnToolsTileprovider();
    void OnToolsProjectionSetparameters();
	afx_msg void OnSettingProjectiontarget();
	afx_msg void OnUpdateSettingProjectiontarget(CCmdUI *pCmdUI);
	afx_msg void OnSettingProjectionsource();
	afx_msg void OnUpdateSettingProjectionsource(CCmdUI *pCmdUI);
    afx_msg void OnToolsGeoreferencer();

    void ProcessMapID(UINT ID);
	afx_msg void OnToolsRtklaunch();
	afx_msg void OnViewMaplegend();
	afx_msg void OnChkvoice();
	afx_msg void OnUpdateChkvoice(CCmdUI *pCmdUI);
	afx_msg void OnChkvoiceInput();
	afx_msg void OnUpdateChkvoiceInput(CCmdUI *pCmdUI);
	afx_msg void OnUpdateViewMaplegend(CCmdUI *pCmdUI);
	afx_msg void OnHelpTopographicxhelp();
	afx_msg void OnToolsEntry();
	afx_msg void OnExternalTools();
	afx_msg void OnChkTraprmousedn();
	afx_msg void OnUpdateChkTraprmousedn(CCmdUI *pCmdUI);
};

