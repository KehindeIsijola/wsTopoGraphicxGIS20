#pragma once

//{{AFX_INCLUDES()
#include "..\tpms\tpms.h"
#include "..\tpms\TabularProcess.h"
#include "..\tpms\ListTabs.h"
//}}AFX_INCLUDES
#include "..\comResource.h"
#include "Resource.h"
// AstroView.h : header file
//
#include "..\MainFrm.h"
#include "..\TopoGraphicxGIS.h"

/////////////////////////////////////////////////////////////////////////////
// CAstroView form view

#ifndef __AFXEXT_H__
#include <afxext.h>
#endif

#ifdef ASTRO_IMPL
   #define CLASS_DECL_ASTRO   __declspec(dllexport)
#else
	#define CLASS_DECL_ASTRO   __declspec(dllimport)
#endif

#include "StarPrediction.h"	// Added by ClassView
class CLASS_DECL_ASTRO CAstroView : public CFormView
{
protected:
	CAstroView();           // protected constructor used by dynamic creation
	DECLARE_DYNCREATE(CAstroView)
	BOOL m_bRedundant;

// Form Data
public:
	//{{AFX_DATA(CAstroView)
	enum { IDD = IDD_ASTRO_FORM };
	CStatic	m_StaticTitleCtrl;
	CMSFlexGrid	m_astro;
	CString	m_StaticAstroTitle;
	//}}AFX_DATA

// Attributes
public:

// Operations

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CAstroView)
	public:
	virtual void OnInitialUpdate();
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual void OnPrepareDC(CDC* pDC, CPrintInfo* pInfo = NULL);
	virtual void OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo);
	virtual BOOL OnPreparePrinting(CPrintInfo* pInfo);
	virtual void OnPrint(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnEndPrinting(CDC* pDC, CPrintInfo* pInfo);
	//}}AFX_VIRTUAL

// Implementation
protected:
	BOOL OnToolTipNotify(UINT id, NMHDR* pTTTStruct, LRESULT* pResult);
	virtual ~CAstroView();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

	// Generated message map functions
	//{{AFX_MSG(CAstroView)
	afx_msg void OnKeyPressAstrogrid(short FAR* KeyAscii);
	afx_msg void OnEnterCellAstrogrid();
	afx_msg void OnLeaveCellAstrogrid();
	afx_msg void OnDblClickAstrogrid();
	afx_msg void OnMouseMoveAstrogrid(short Button, short Shift, long x, long y);
	afx_msg void OnAstronomyStarPositioning();
	afx_msg void OnAstronomyStarAzimuthofro();
	afx_msg void OnAstronomyStarAlmanacs();
	afx_msg void OnAstronomySolarAzimuthofro();
	afx_msg void OnAstronomySolarAlmanacs();
	afx_msg void OnAstronomyAutoGenerate();
	afx_msg void OnAstronomyStarIdentification();
	afx_msg void OnEditClears();
	afx_msg void OnEditAddRow();
	afx_msg void OnEditAddCol();
	afx_msg void OnEditNew();
	afx_msg void OnEditNext();
	afx_msg void OnEditCopy();
	afx_msg void OnUpdateEditCopy(CCmdUI* pCmdUI);
	afx_msg void OnEditCut();
	afx_msg void OnUpdateEditCut(CCmdUI* pCmdUI);
	afx_msg void OnEditPaste();
	afx_msg void OnUpdateEditPaste(CCmdUI* pCmdUI);
	afx_msg void OnEditPrevious();
	afx_msg void OnEditFind();
	afx_msg void OnUpdateEditFind(CCmdUI* pCmdUI);
	afx_msg void OnEditFindAndReplace();
	afx_msg void OnUpdateEditFindAndReplace(CCmdUI* pCmdUI);
	afx_msg void OnSettingsGrid();
	afx_msg void OnSettingsSunquadrant();
	afx_msg void OnSettingsDatainputmodeNormal();
	afx_msg void OnSettingsDatainputmodePredictive();
	afx_msg void OnSettingsDisplaytablecolumn();
	afx_msg void OnSettingsSelectcolumns();
	afx_msg void OnToolsCalculator();
	afx_msg void OnUpdateAstronomySolarAlmanacs(CCmdUI* pCmdUI);
	afx_msg void OnUpdateAstronomySolarAzimuthofro(CCmdUI* pCmdUI);
	afx_msg void OnUpdateAstronomyStarAlmanacs(CCmdUI* pCmdUI);
	afx_msg void OnUpdateAstronomyStarAzimuthofro(CCmdUI* pCmdUI);
	afx_msg void OnUpdateAstronomyStarPositioning(CCmdUI* pCmdUI);
	afx_msg void OnUpdateAstronomyStarIdentification(CCmdUI* pCmdUI);
	afx_msg void OnUpdateAstronomyAutoGenerate(CCmdUI* pCmdUI);
	afx_msg void OnUpdateEditClears(CCmdUI* pCmdUI);
	afx_msg void OnUpdateEditAddRow(CCmdUI* pCmdUI);
	afx_msg void OnUpdateEditAddCol(CCmdUI* pCmdUI);
	afx_msg void OnUpdateEditNew(CCmdUI* pCmdUI);
	afx_msg void OnUpdateEditNext(CCmdUI* pCmdUI);
	afx_msg void OnUpdateEditPrevious(CCmdUI* pCmdUI);
	afx_msg void OnHelpAstrohelp();
	afx_msg void OnUpdateSettingsDatainputmodeNormal(CCmdUI* pCmdUI);
	afx_msg void OnUpdateSettingsDatainputmodePredictive(CCmdUI* pCmdUI);
	afx_msg void OnUpdateSettingsSunquadrant(CCmdUI* pCmdUI);
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnMouseDownAstrogrid(short Button, short Shift, long x, long y);
	afx_msg void OnSettingsDocaccess();
	DECLARE_EVENTSINK_MAP()
	//}}AFX_MSG
	afx_msg void OnUpdateFilePrint(CCmdUI *pCmdUI);
	afx_msg LONG OnFindReplace(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnSetListing(WPARAM wParam, LPARAM lParam);
	afx_msg void OnSetFocus(CWnd* pOldWnd);
	afx_msg void OnAddtoreport();
	afx_msg void OnUpdateAddtoreport(CCmdUI *pCmdUI);
	DECLARE_MESSAGE_MAP()
private:
	LPCTSTR m_lpszFindWhat;
	LPCTSTR m_lpszReplaceWith;
    CFindReplaceDialog* m_Find;
    CFindReplaceDialog* m_FindReplace;
    BOOL m_bFindDialogOnly;
    long m_rowFind, m_colFind;

	void ListTabing();
	CMainFrame* m_pWnd;
	CTopoGraphicxGISApp* m_pApp;
	CWordArray m_wList;
	CWordArray m_ColSel;
	CWordArray m_RowSel;	
	CMenu m_menuPopup;
	void SetCellStates();
	void GetCellStates();
	CStringArray m_sList;
	BOOL ExtractList();
	CListTabs* m_pListTabs;
	CCellState* m_pCellState;
	void AstroTableParm(ASTROTYPES at);
	double Pressure(CString str);
	double Temperature(CString str);
	double m_oAltObj;
	long m_utRow;
	void Star();
	long m_daterow;
	void TickMenu(ASTROTYPES astrotype);
	int m_nStarNumber;
	int m_nObjects;
	int m_nObj;
	void meanAzimuth(long azimRow);
	float m_PrimeVerticalDeviation;
	double m_MeridianConvergence;
	double m_GeodeticAzim;
	double m_Bearing;
	double m_ilatitude;
	void Convergence(long meanRow);
	double Azimuth(double w, double d, double t);
	double Altitude(double w, double p, double t);
	BOOL m_bGrid;
	CDms m_dms;
	float m_second;
	float m_minute;
	float m_hour;
	int m_year;
	int m_month;
	int m_day;
	double m_dValue;
	double m_R;
	BOOL m_computing;
	double m_meanUT;
	double m_finalUT;
	BOOL m_bPredictive;
	BOOL m_bNormal;
	CString m_ttText;
	int m_stardirection;
	CString m_message;
	CString m_msgCaption;
	float m_radius;
	CStarPrediction m_sp;
	double m_RA;
	BOOL m_bCurvature;
	CToolTipCtrl m_ToolTips;
	int m_nAltUT;
	float m_Readingface;
	CString m_StarName;
	double m_f;// ellipsoidal flattening
	double m_a;// semi-major axis
	long m_cRow;// current row
	long m_cCol;// current column
	CRefEllipsoid m_refelp;
	double m_sf, m_cmd, m_fn, m_fe;
	CDms m_lon;// longitude of point in dms
	CDms m_lat;// latitude of point in dms
	CDms m_dec;// declination
	CDms m_alt; // altitude in dms
	CDms m_ut;// universal time
	CDms m_ra;//
	double m_UT;
	double m_longitude;// longitude of point in radian
	double m_latitude;// latitude of point radian 
	double m_northing;
	double m_easting;
	int m_PR;
	BOOL m_bSD;
	double m_jc;// julian centuries from 1900
	double m_QE;// quantity E
	double m_SD;// semi-diameter of the sun
	double m_MeanAltitude;// mean altitude of object in radian
	double m_AzimRO;
	double m_AltObj;// object altitude
	double m_cAltObj;
	double m_Curvature;
	double m_Refraction;
	double m_Parallax;
	double m_HourAngle;
	double m_RAObj;// object right ascension
	double m_DECLObj;// object declination
	double m_GHAObj;// object greenwich hour angle
	double m_AzimObj;
	float m_timeStep;
	long m_eTime;
	long m_sTime;
	int m_nStartCols;
	int m_nStartRows;
	int m_FixedCols;
	int m_FixedRows;
	BOOL m_bIdentification;
	int m_TotalAstro;
	CTabularProcess m_TP;
	CAstroDoc* m_pDoc;
	CString m_String;
	CString m_textString;
	CString m_GridText;
	BOOL m_bSunalmanac;
	BOOL m_bStaralmanac;
	BOOL m_bSunro;
	BOOL m_bStarro;
	BOOL m_bPositioning;
	ASTROTYPES m_AstroType;
	int m_nPointCount;
	int m_nCurrentAstro;
	CAstroObj* m_pAstroObj;// astro object instance
	CUGNconversions m_griding;
	double m_jdTime;

	void GetTime(long timerow);
	void GetDate(long daterow);
	BOOL CanAutoGenerate();
	void RAtoAZ(double H3, long cr);
	CString TimeToHms(double hour, BOOL Angular = FALSE);
	void Almanacs(ASTROTYPES at);
	LPCTSTR GetPrompt();
	void ClipRows();
	void ProcessTableString(UINT nStartID);
	void AddCol();
	void AddRow();
	void SunPosition();
	void dateClicked(long rw);
	void timeClicked(long rw, long c = -1);
	void Projection(long rw, long c = 5);
	void PosLine();
	double sadays();
	void SetProjectGrid();
	void Sun(long daterow = 5L, long timerow = 7L);
	BOOL IsDates(long dr);
	double GST(double juliancenturies, double UT);
	int nrs();
	double DaysFrom2000J112hUT();
	double Quant(double Qu, double Q);
	double JulianCent(float time = 0.0);
	void AzimObj(long utr,long altr, long cr, long tempr, long prer, double sd = 0.0);
	void AzimRO(long ObjRow, double sd = 0.0);
	void SunParms(double jd, float hours, float minutes, float seconds);
	void SunParms();
	void SetTableColWidths();
	void SetValues();
	void UpdateAstro();
	void InitGrid();
// PRINTING PROCESS
	BOOL m_ColsToPrint[12];// printing columns
	int m_PrintingStart;
	int m_StartRow;
	CFont* m_oldfont;
	int m_cxChar, m_cxCaps, m_cyChar;
	void GetDocExtent(CDC* pDC);
	int WIDTH;
	int HEIGHT;
	int m_PageWidth;
	int m_PageHeight;
	int m_nRows, m_NumRows;
	int m_nCols, m_NumCols;
};

