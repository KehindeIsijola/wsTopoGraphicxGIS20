
// TopoGraphicxGIS.h : main header file for the TopoGraphicxGIS application
//
#pragma once

#ifndef __AFXWIN_H__
#error "include 'stdafx.h' before including this file for PCH"
#endif


#include "comResource.h"
#include "resource.h"       // main symbols
#include "aboutbox.h"
#include "StartPage.h"
#include "TipDlg.h"
#include "tpms/urlfileDlg.h"//for url downloading
#include "DesktopAlertDlg.h"// for desktop alert system
#include "tpms/PropValues.h"//for propertyValues def
#include "TpSymbols.h"
#include "CDMap.h"
#include "pageset.h"
#pragma warning(disable : 4005) /* Ignore warnings for types that are duplicated in win32 header files */

class CMapData;
#ifdef _DEBUG
#import "C:\\TopoGraphicxGIS20\\bin\Win32\\Debug\\MapWinGIS.ocx"  raw_native_types, named_guids, exclude("OLE_COLOR", "OLE_HANDLE", "VARTYPE"), auto_rename,  rename_namespace("_MapWinGIS")
#elif NDEBUG
#import "C:\\TopoGraphicxGIS20\\bin\Win32\\Release\\MapWinGIS.ocx"  raw_native_types, named_guids, exclude("OLE_COLOR", "OLE_HANDLE", "VARTYPE"), auto_rename,  rename_namespace("_MapWinGIS")
#endif


//#ifdef NDEBUG  


//#endif





#pragma warning(disable : 4005) /* Ignore warnings for types macro redefinition */

class CTopoGraphicxGISView;
class CMDITabOptions
{
public:
	CMDITabOptions();

	enum MDITabsType
	{
		None,
		MDITabsStandard,
		MDITabbedGroups
	};




	MDITabsType			m_nMDITabsType;
	BOOL				m_bTabsOnTop;
	BOOL				m_bActiveTabCloseButton;
	CMFCTabCtrl::Style	m_nTabsStyle;
	BOOL				m_bTabsAutoColor;
	BOOL				m_bMDITabsIcons;
	BOOL				m_bMDITabsDocMenu;
	BOOL				m_bDragMDITabs;
	BOOL				m_bMDITabsContextMenu;
	int					m_nMDITabsBorderSize;
	BOOL				m_bDisableMDIChildRedraw;
	BOOL				m_bFlatFrame;
	BOOL				m_bCustomTooltips;
	BOOL				m_bOutputWindowPointsOnly;
	BOOL				m_bOutputWindowSort;
	BOOL				m_bUseInputPane;

	void Load ();
	void Save ();

	BOOL IsMDITabsDisabled () const {return m_nMDITabsType == CMDITabOptions::None;}
};

	enum PROPERTYVALUESTYPE
	{
		p_header=0,
		p_boolean,
		p_options,
		p_option,
		p_spin,
		p_font,
		p_color
	};
    
	/// <summary>
	/// A index to properties 
	/// </summary>
enum PropertyIndexer
{
#pragma region MainApp

	nStatus = 0,
    nUsage,
	nAccessCode,
	nRegisteredOwner,
	nCompanyName,
	nProductId,
	nProductCode,
    nVersionNo,
    nDocumentFolder,
	nHTMLHelpPath,
	nTipsFrequency,
    nDocFolder,
    nWorkingFolder,
#pragma endregion

#pragma region Projection
    nLocalGrid,
    nUTMZone,
    nNTMBelt,
    nWKTIndexT,
    nWKTIndexS,
    nWKTIndex,
    nScaleFactorS,
    nScaleFactorT,
    nLtmScaleFactor,
    nUtmScaleFactor,
    nScaleFactor,
    nLtmCentralMeridian,
    nUtmCentralMeridian,
    nCentralMeridianT,
    nCentralMeridianS,
    nCentralMeridian,
    nLtmFalseNorthing,
    nUtmFalseNorthing,
    nFalseNorthingT,
    nFalseNorthingS,
    nFalseNorthing,
    nLtmFalseEasting,
    nUtmFalseEasting,
    nFalseEastingT,
    nFalseEastingS,
    nFalseEasting,
    nLtmLatitudeOfOrigin,
    nUtmLatitudeOfOrigin,
    nLatitudeOfOriginT,
    nLatitudeOfOriginS,
    nLatitudeOfOrigin,
    nEPSGCodeT,
    nEPSGCodeS,
    nEPSGCode,
    nEllipsoidT,
    nEllipsoidS,
    nEllipsoid,
    nTOWGS84T,
    nTOWGS84S,
    nTOWGS84,
    nMajorAxisT,
    nMajorAxisS,
    nMajorAxis,
    nFlatteningT,
    nFlatteningS,
    nFlattening,
#pragma endregion

#pragma region AutoCad Settings
	nBorderGap,
	nPlanNo,
    nSurName,
	nRefPlanNo,
    nDesignation,
    nTitleOfSurvey,
    nLocality,
    nLGA,
    nStateProvinceRegion,
    nDateOfSurvey,
    nScale,
    ndbTextSize,
    nbeaconIdTextSize,
    ncoordTextSize,
    nPlanNoTextSize,
    nSurNameTextSize,
    nDateTextSize,
    nTitleTextSize,
    nTitleBuddyTextSize,
    nOrientTextSize,
    nScaleTextSize,
    nBlockPlotTextSize,
    nOrPlanItemsTextSize,
    nAreaListingTextSize,
    nAreaTextSize,
    nGridIntervalY,
    nGridIntervalX,
    nPointStyle,
    nDistanceUnit,
    nVergePlot,
    nVergeGap
#pragma endregion

};
// CTopoGraphicxGISApp:
// See TopoGraphicxGIS.cpp for the implementation of this class
//
	class  CMSFlexGrid;
class CTopoGraphicxGISApp : public CWinAppEx
{
public:
	CTopoGraphicxGISApp();
	virtual ~CTopoGraphicxGISApp();
	CString m_InstalledDate;
	CString m_ProductId;
	CString m_RegisteredCompany;
	CString m_RegisteredOwner;
	CString m_SerialNumber;
	CString m_Usage;
    CString m_helpPath;
    CString m_docFolder;
    CString m_workFolder;
    CString m_VersionNumber;
    CString m_ProductCode;
	CString m_strText, m_strLink, m_myCmdLine;
	DWORD m_UsageCount;
    BOOL m_Legal;
	CStringArray m_AllowedUsers;
    CMapStringToString PropertyMap;
    typedef CMap<char, char, int, int> CMyMap;
    CMyMap myMap;
	int nFileInsert;// shapefile file distinguitor
public:
	CMapData* m_pMapData;
	void ZoomSettings();
    void ZoomDrawing(bool flag, int zoomIncreament = 3);
	void UpdateMDITabs (BOOL bResetMDIChild);
	void UpdateInputView(BOOL bResetInputView);
	void PropertyUpdate();
	void SetGrid();
	//	void SetPlanEls();
    CString ArabicToRoman(int arabic);
    CString IndexToColumn(int index, bool Cap=true);
    int RomanToArabic(CString roman);
	int ColumnToIndex(CString s);

	CMDITabOptions	m_Options;
	CPropValueArray myPropValues;
	CPropValueArray LevelPropValues;
	CPropValueArray AstroPropValues;
	CPropValueArray ListPropValues;
	CPropValueArray FeesPropValues;
	CPropValueArray RegPropValues;
	CPropValueArray RepPropValues;
	CPropValueArray TopoPropValues;
	CPropValueArray TransPropValues;
	CPropValueArray TravPropValues;
	CStringArray GOptions;

	void initProps();
	void UpdateProperties(CString Name, CString Value, CString Desc, int vt = 0);
	CString GetPV(CPropValueArray& pva, CString Name);
	virtual BOOL InitInstance();
	virtual int ExitInstance();
// Operations
	BOOL PromptForFileName(CString& fileName, UINT nIDSTitle, DWORD dwFlags,
	BOOL bOpenFileDialog/*, int* pType = NULL*/);
	int m_nFilterIndex;
	int m_nNewDocType;
	BOOL IsIdleMessage(MSG* pMsg);
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	virtual BOOL OnIdle(LONG lCount);

// Implementation
	COleTemplateServer m_server;
	COleTemplateServer m_serverTXT;
	UINT  m_nAppLook;
	BOOL  m_bHiColorIcons;

	virtual void PreLoadState();
	virtual void LoadCustomState();
	virtual void SaveCustomState();
public:
	CWordArray m_Doc_DetailsIDs;
	CWordArray m_Doc_IconIDs;
	CWordArray m_Doc_TypeIDs;
	CStringArray m_Doc_Names;
protected:
	afx_msg void OnAppAbout();
	afx_msg void OnInteroption();
	afx_msg void OnFileNew();
	afx_msg void OnFileOpen();
	DECLARE_MESSAGE_MAP()
	void ReadRegistry(void);

public:
	CMultiDocTemplate* m_pTopoTemplate;
	CMultiDocTemplate* m_pMapTemplate;
	CMultiDocTemplate* m_pDocTemplate;
	CMultiDocTemplate* m_pWaferTemplate;
	CMultiDocTemplate* m_pContourTemplate;
	CMultiDocTemplate* m_p3DContourTemplate;
	CMultiDocTemplate* m_pContourConrecTemplate;
	CMultiDocTemplate* m_pListTemplate;
	CMultiDocTemplate* m_pLoutTemplate;
	CMultiDocTemplate* m_pHomeieTemplate;
	CMultiDocTemplate* m_pReportTemplate;
	CMultiDocTemplate* m_pLevelTemplate;
	CMultiDocTemplate* m_pAstroTemplate;
	CMultiDocTemplate* m_pFeesTemplate;
	CMultiDocTemplate* m_pPadDocTemplate;

	int		m_nDiameter;
	int		m_nInterpolater;
	int m_EditLock;
	int m_ViewLock;//m_DocOpenWithPassWord
	int m_PrintLock;
    int m_ViewType;
	CString m_Ellipsoid;
	double	m_MajorAxis;
	double m_MinorAxis;
	double m_Flattening;
	double m_MeanRadius;
    DWORD m_nDocFolder;
    DWORD m_nWorkingFolder;
    DWORD m_nLocalGrid;
    DWORD m_nUTMGrid;
    DWORD m_nEllipsoid;
    DWORD m_nWKTIndex;
    DWORD m_nScaleFactorS;
    DWORD m_nScaleFactorT;
    DWORD m_nCentralMeridianT;
    DWORD m_nCentralMeridianS;
    DWORD m_nFalseNorthingT;
    DWORD m_nFalseEastingT;
    DWORD m_nFalseNorthingS;
    DWORD m_nFalseEastingS;
    DWORD m_nLatitudeOfOriginT;
    DWORD m_nLatitudeOfOriginS;
    DWORD m_nTOWGS84;
    DWORD m_nProjectionNameT;
    DWORD m_nProjectionNameS;
    CTopoGraphicxGISView* m_pDrawingView; 

	CString m_strAppPath;
	void GetHtmlHelpPath();
	void OnHtmlHelp();
	void ShowTipAtStartup(void);
	void ShowTipOfTheDay(void);
	DWORD m_dwSplashTime;
	CSplashWnd m_splash;
	CPtrList* m_pList;
	bool CodeValidate(CString& code);
    bool SumDivisibleBy(CString str, int num);

	void CreateACADDXF(CMSFlexGrid* grid, int iStart, int iEnd, BOOL csvFormat = FALSE);
	void UpdateRtfFile(CMSFlexGrid* grid, int iStart, int iEnd);
	void UpdateRtfFile(CStringArray strTexts);
	CString GetRtfFile();
public:
	CStartPage* m_pStartPage;
//	CInternetSession* m_iSession;
    bool m_bItsMapView;
	afx_msg void OnAppSettings();
	afx_msg void OnUpdateOnAppSettings(CCmdUI* pCmdUI);
	afx_msg void OnViewStartPage();
	afx_msg void OnUpdateOnViewStartPage(CCmdUI* pCmdUI);
	afx_msg void OnHelpProductvalidation();
	afx_msg void OnUpdateHelpProductvalidation(CCmdUI *pCmdUI);
	afx_msg void OnHelpTopographicxhelp();
	afx_msg void OnDocCoordlisting();
	afx_msg void OnDocDrawing();
	afx_msg void OnDocReport();
	afx_msg void OnDocAstronomy();
	afx_msg void OnDocHeighting();
	afx_msg void OnDocFees();
	afx_msg void OnDocSurface();
	afx_msg void OnDocPrint();
	afx_msg void OnDocInternet();
	afx_msg void OnUpdateDocPrint(CCmdUI* pCmdUI);
    afx_msg void OnSettingsReglisting();
 	afx_msg void OnSettingsReferenceellipsoid();
public:
	/* Database object*/
	CDatabase *m_db;
  // void OnProjectionSetparameters( );
	void UpdateCaption(CString str);
	void ReadServerRD(void);
	void DownloadUsersFile();
	void ShowAlert();
	void TipMessage();
	CUrlFileDlg* m_urldownloading;
	CDesktopAlertDlg* m_desktopAlert;
	CTipDlg* m_dlg;
	BOOL m_bShowTipOftheDay;
	CString DocFolder();
	CString WorkingFolder();
	int CurrentView();
    void SetWProj(void);
	void OpenMapLayout(CDMap *map);
    afx_msg void OnDialogMa();
	void CompressFile(CString fn, CString zipFile);
	afx_msg void OnUpdateIdsTipoftheday(CCmdUI *pCmdUI);
};

extern CPageSetupDlg NEAR dlgPageSetup;
extern CTopoGraphicxGISApp theApp;