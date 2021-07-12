//{{AFX_INCLUDES()
#include "..\tpms\TabularProcess.h"
#include "..\tpms\msflexgrid.h"
#include "..\tpms\point3d.h"
//}}AFX_INCLUDES
#if !defined(AFX_TRAVVIEW_H__2D423DA1_773B_11D6_808A_BBD9B080A073__INCLUDED_)
#define AFX_TRAVVIEW_H__2D423DA1_773B_11D6_808A_BBD9B080A073__INCLUDED_

#include "..\comResource.h"
#include "resource.h"

#include "..\TpSymbols.h"
#include "..\MainFrm.h"
#include "..\TopoGraphicxGIS.h"

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "travdoc.h"

// TravView.h : header file
//
/////////////////////////////////////////////////////////////////////////////
// CTravView form view
#ifndef __AFXEXT_H__
#include <afxext.h>
#endif
#include "..\tpms\geometry.h"

//class CTravDoc;
class CTravObj;
class CCellState;

#ifdef TRAV_IMPL
   #define CLASS_DECL_TRAV   __declspec(dllexport)
#else
   #define CLASS_DECL_TRAV   __declspec(dllimport)
#endif


#include "LoopProperty.h"	// Added by ClassView
class CLASS_DECL_TRAV CTravView : public CFormView
{
protected:
	CTravView();           // protected constructor used by dynamic creation
	DECLARE_DYNCREATE(CTravView)
// Form Data
public:
	EData m_topoflags;
	//{{AFX_DATA(CTravView)
	enum { IDD = IDD_TRAVTABLE };
	CMSFlexGrid	m_ts;
	COLORREF m_bColorTravA;
	COLORREF  m_bColorTravB;
	COLORREF  m_bColorHeader;
	COLORREF  m_bColorReverse;
	bool m_TravObjLock;
	bool m_bf;
	long m_bColor;
	long m_fColor;
	long m_endRowOfTraverse;
//}}AFX_DATA

// Attributes
public:
	CPropertyValues* prop;
	CPropValueArray TravPropValues;
	void ViewProperties(DWORD aggregate);

// Operations
public:
	virtual void OnEndPrinting(CDC* pDC, CPrintInfo* pInfo);
	virtual BOOL OnPreparePrinting(CPrintInfo* pInfo);
// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CTravView)
	public:
	virtual void OnInitialUpdate();
	virtual void OnPrepareDC(CDC* pDC, CPrintInfo* pInfo = NULL);
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual void OnActivateView(BOOL bActivate, CView* pActivateView, CView* pDeactiveView);
	virtual void OnPrint(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo);
	//}}AFX_VIRTUAL

// Implementation
protected:
	BOOL OnToolTipNotify(UINT id, NMHDR* pTTTStruct, LRESULT* pResult);
	virtual ~CTravView();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

	// Generated message map functions
	//{{AFX_MSG(CTravView)
	afx_msg void OnAdjustmentBowditch();
	afx_msg void OnAdjustmentTransit();
	afx_msg void OnClickMsflexgridTrav();
	afx_msg void OnEnterCellMsflexgridTrav();
	afx_msg void OnLeaveCellMsflexgridTrav();
	afx_msg void OnKeyPressMsflexgridTrav(short FAR* KeyAscii);
	afx_msg void OnUpdateCorrectionsDistanceSlope(CCmdUI* pCmdUI);
	afx_msg void OnUpdateCorrectionsDistanceMeansealevel(CCmdUI* pCmdUI);
	afx_msg void OnUpdateCorrectionsDistanceCombinedcurvture(CCmdUI* pCmdUI);
	afx_msg void OnUpdateCorrectionsAzimuthTt(CCmdUI* pCmdUI);
	afx_msg void OnUpdateCorrectionsAzimuthConvegence(CCmdUI* pCmdUI);
	afx_msg void OnUpdateCorrectionsAngleZeroconstant(CCmdUI* pCmdUI);
	afx_msg void OnUpdateCorrectionsAngleTt(CCmdUI* pCmdUI);
	afx_msg void OnUpdateAdjustmentBowditch(CCmdUI* pCmdUI);
	afx_msg void OnUpdateAdjustmentTransit(CCmdUI* pCmdUI);
	afx_msg void OnUpdateCorrectionsDistanceZeroconstant(CCmdUI* pCmdUI);
	afx_msg void OnCorrectionsDistanceSlope();
	afx_msg void OnCorrectionsDistanceMeansealevel();
	afx_msg void OnCorrectionsDistanceCombinedcurvture();
	afx_msg void OnCorrectionsAzimuthTt();
	afx_msg void OnCorrectionsAzimuthConvegence();
	afx_msg void OnCorrectionsAngleZeroconstant();
	afx_msg void OnCorrectionsAngleTt();
	afx_msg void OnCorrectionsDistanceZeroconstant();
	afx_msg void OnToolsCalculator();
	afx_msg void OnSettingsProjectiongrid();
	afx_msg void OnSettingsDatainputmodePredictive();
	afx_msg void OnSettingsFontHeading();
	afx_msg void OnSettingsFontFormentries();
	afx_msg void OnSettingsFontAnnotations();
	afx_msg void OnSettingsSelectcolumns();
	afx_msg void OnUpdateSettingsDatainputmodePredictive(CCmdUI* pCmdUI);
	afx_msg void OnSettingsDatainputmodeNormal();
	afx_msg void OnSettingsDisplaytablecolumn();
	afx_msg void OnUpdateSettingsDatainputmodeNormal(CCmdUI* pCmdUI);
	afx_msg void OnUpdateProcessPick(CCmdUI* pCmdUI);
	afx_msg void OnProcessUndopick();
	afx_msg void OnMouseDownMsflexgridTrav(short Button, short Shift, long x, long y);
	afx_msg void OnProcessPick();
	afx_msg void OnProcessPlot();
	afx_msg void OnDestroy();
	afx_msg void OnEditClearloop();
	afx_msg void OnUpdateEditClearloop(CCmdUI* pCmdUI);
	afx_msg void OnEditNewloop();
	afx_msg void OnEditNextloop();
	afx_msg void OnUpdateEditNextloop(CCmdUI* pCmdUI);
	afx_msg void OnEditPreviousloop();
	afx_msg void OnUpdateEditPreviousloop(CCmdUI* pCmdUI);
	afx_msg void OnEditCopy();
	afx_msg void OnUpdateEditCopy(CCmdUI* pCmdUI);
	afx_msg void OnEditPaste();
	afx_msg void OnUpdateEditPaste(CCmdUI* pCmdUI);
	afx_msg void OnEditCut();
	afx_msg void OnEditFind();
	afx_msg void OnUpdateEditFind(CCmdUI* pCmdUI);
	afx_msg void OnEditFindAndReplace();
	afx_msg void OnUpdateEditFindAndReplace(CCmdUI* pCmdUI);
	afx_msg void OnUpdateEditCut(CCmdUI* pCmdUI);
	afx_msg void OnProcessConversionsDocumentstoltm();
	afx_msg void OnProcessConversionsDocumenttoutm();
	afx_msg void OnProcessConversionsToutm();
	afx_msg void OnUpdateProcessConversionsDocumentstoltm(CCmdUI* pCmdUI);
	afx_msg void OnUpdateProcessConversionsDocumenttoutm(CCmdUI* pCmdUI);
	afx_msg void OnUpdateProcessConversionsToutm(CCmdUI* pCmdUI);
	afx_msg void OnMouseMoveMsflexgridTrav(short Button, short Shift, long x, long y);
	afx_msg void OnMouseUpMsflexgridTrav(short Button, short Shift, long x, long y);
	afx_msg void OnProcessAreaInverse();
	afx_msg void OnUpdateProcessAreaInverse(CCmdUI* pCmdUI);
	afx_msg void OnProcessRegister();
	afx_msg void OnEditRedrow();
	afx_msg void OnUpdateEditRedrow(CCmdUI* pCmdUI);
	afx_msg void OnEditAddrow();
	afx_msg void OnUpdateEditAddrow(CCmdUI* pCmdUI);
	afx_msg void OnUpdateEditNewLoop(CCmdUI* pCmdUI);
	afx_msg void OnMakeblockfile();
	afx_msg void OnUpdateMakeblockfile(CCmdUI* pCmdUI);
	afx_msg void OnProcessComputedistance();
	afx_msg void OnUpdateProcessComputedistance(CCmdUI* pCmdUI);
	afx_msg void OnProcessBoundarylength();
	afx_msg void OnUpdateProcessBoundarylength(CCmdUI* pCmdUI);
	afx_msg void OnUpdateProcessRegister(CCmdUI* pCmdUI);
	afx_msg void OnHelpTraversehelp();
	afx_msg void OnChar(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg void OnViewProperties();
	afx_msg void OnUpdateViewTraverseproperties(CCmdUI* pCmdUI);
	afx_msg void OnRowColChangeMsflexgridTrav();
	afx_msg void OnViewBottomleft();
	afx_msg void OnUpdateViewBottomleft(CCmdUI* pCmdUI);
	afx_msg void OnViewBottomright();
	afx_msg void OnUpdateViewBottomright(CCmdUI* pCmdUI);
	afx_msg void OnViewTopleft();
	afx_msg void OnUpdateViewTopleft(CCmdUI* pCmdUI);
	afx_msg void OnViewTopright();
	afx_msg void OnUpdateViewTopright(CCmdUI* pCmdUI);
	afx_msg void OnEditRemoverow();
	afx_msg void OnUpdateEditRemoverow(CCmdUI* pCmdUI);
	afx_msg void OnEditMoverowup();
	afx_msg void OnUpdateEditMoverowup(CCmdUI* pCmdUI);
	afx_msg void OnEditMoverowdown();
	afx_msg void OnUpdateEditMoverowdown(CCmdUI* pCmdUI);
	afx_msg void OnSettingsDocaccess();
	DECLARE_EVENTSINK_MAP()
	//}}AFX_MSG
	afx_msg void OnSetFocus(CWnd* pOldWnd);
	afx_msg void OnFilePrint(CDC* pDC, CPrintInfo* pInfo);
	afx_msg void OnUpdateFilePrint(CCmdUI *pCmdUI);
	afx_msg LONG OnFindReplace(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnClosingPoint1(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnClosingPoint2(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnGetResponse(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnPropUpdate(WPARAM wParam, LPARAM lParam);
	afx_msg BOOL OnCopyData(CWnd* pWnd, COPYDATASTRUCT* pCopyDataStruct);
	afx_msg void OnAddtoreport();
	afx_msg void OnUpdateAddtoreport(CCmdUI *pCmdUI);
	DECLARE_MESSAGE_MAP()

private:
	int m_FirstPropertyIndex;
	CStringArray m_CaptionArray;// display table culumn texts
	BOOL m_bRedundant;
	LPCTSTR m_lpszFindWhat;
	LPCTSTR m_lpszReplaceWith;
    CFindReplaceDialog* m_Find;
    CFindReplaceDialog* m_FindReplace;
    BOOL m_bFindDialogOnly;
    long m_rowFind, m_colFind;
	CWordArray m_RowSel;	
	CWordArray m_ColSel;
	bool GettingSpaceForAccuracyComputations;
	void CopyPoint();
	void MovePoint();
	CString m_sFixedAzim;
	CString m_PO;
	CString m_IB;
	long m_CurrentRow;
	BOOL m_SettingColorsOnly;
	void RunThrough(int StartIndex, int EndIndex);
//	void Coloring(const unsigned fcolor, const unsigned bcolor, BOOL f = FALSE);
	void OnChangeAzierrorPs();
	void OnChangeXerror();
	void OnChangeYerror();
	void OnStartingPoint1();
	void OnStartingPoint2();
	BOOL CheckClose();
	BOOL CheckOpeningTag();
	BOOL Getb(long index);
	CString	m_ClosingPointOne;// end point coordinates
	CString	m_ClosingPointTwo;
	CString	m_OpeningPointOne;
	CString	m_OpeningPointTwo;
	int	m_LinearError;// accuracy parameters
	CString	m_XError;
	CString	m_YError;
	int		m_LoopNumber;// traverse loop count
	int		m_CurrentLoop;// current loop number
	float		m_TotalAzimuthError;
	float		m_AzimuthErrorPS;
	int		m_NumberOfStations;
	CString	m_blockstring;
	BOOL m_TravLoopCheck;
	BOOL m_ReCompute;
	CLoopProperty* m_pTravLoop;
	BOOL m_NoClipping;
	void SetCellStates();
	void GetCellStates();
	CCellState* m_pCellState;
	CString GetPointSerialCount();
	void PopulateBox();
	CTopoGraphicxGISApp* m_pApp;
	CMainFrame* m_pWnd;
	BOOL m_InitialiseColWidth;
	CString GetName(long col = 0);
	CToolTipCtrl m_ToolTips;
	long m_pRow;
	long m_prRow;
	CMenu m_menuPopup;
	CStdioFile* m_FileBlock;
	CStdioFile* m_RegisterFile;
	int m_StartRow;
	void CalculateInverse();
	double CalculateColumnSum(long index, long col);
	double PartialSumNorthingToPoint(long index);
	double PartialSumEastingToPoint(long index);
	double TotalDistanceToPoint(long index, BOOL raw = TRUE);
	BOOL m_BoundaryCommand;
	BOOL m_DistanceCommand;
	BOOL m_ToCalculateArea;
	BOOL m_RegisterCmd;
	BOOL m_ParcelCmd;
	BOOL m_UpdatingCommand;
	BOOL m_AreaPointPicked;
	BOOL m_TraverseSimulation;
	BOOL m_AreaCommand;
	int m_AreaPointCount;// number of point selected for area
	BOOL m_RowOneForAreaPicked;// first row picked
	long m_RowOneForArea;// table row destination
	CFont* m_oldfont;
	int m_cxChar, m_cxCaps, m_cyChar;
	void GetDocExtent(CDC* pDC);
	BOOL m_ColsToPrint[12];// printing columns
	int WIDTH;
	int HEIGHT;
	int m_PageWidth;
	int m_PageHeight;
	int m_NumRows;
	int m_NumCols;
	CTravObj* m_pTravObj;
	void updateTrav();
	long CheckForRay();
	CString m_Ray;// contains "RAY"
	void SetColors(long row = -1, long col = -1);// set cell colorss
	void SetValues();
	void SetTableColWidths();
	void OnPick();
	void movecol();
//	CInputBox m_inputbox;
	BOOL Getd(long Index);
	BOOL GetCoordinates(long Index);
	BOOL GetCoordinates(CString str);
	double GetBackbearing();

	//DATAENTRYMODE m_demPredictive;
	long m_endIndex;
	long m_startIndex;
	CTravDoc* m_pDoc;
	long m_sAzimuthIndex;
	long m_eAzimuthIndex;
	double m_Longitude;
	double m_Latitude;

	CString	m_BackPointId;
	CString	m_FirstPointId;
	CString	m_LastPointId;
	CString m_ObservingPointId;
	CString m_ObservedPointId;
	CString m_ToPointId;

	CString	m_BearingFromLastPoint;// ending
	CString	m_LastPointEasting;
	CString	m_LastPointNorthing;
	CString	m_LastForeNorthing;
	CString	m_LastForeEasting;
	
	CString m_easting;
	CString m_northing;
	CString m_ObservedDistance;
	CString m_ObservedAngle;
	CString m_ObservedBearing;

	CString m_textString;
	CString m_promptString;

	ADJUSTMENTTYPE m_AdjustmentType; //bowditch, transit
	long m_TravPointIndex;//point index
	long m_anglerow, m_bearingrow, m_backbearingrow, m_nControls;
	long rawxyrow;
	CString m_GridText;

	CTravDoc* GetDocument();
	void CorrectDistance();//correction operations
	void CorrectAzimuth();
	BOOL CorrectAngle();
	void PropertyUpdate();
	// rows
	long GetBackbearingRow(long index);
	long GetAngleRow(long index);
	long GetBearingRow(long index);
	long GetBackbearingRow();
	long GetAngleRow();
	long GetBearingRow();
	double GetX(CString string);// get easting at point
	double GetY(CString string);// get northing at point
	CString AdjustY(long index);// adjust a point
	CString AdjustX(long index);//adjust a point
	void GetYError();// get total northing error
	void GetXError();// get total easting error
	CString AdjAzi(long index);// adjust one azimuth
	void GetAziError();
	void InitGrid ();
	void ClipRow();//of a point
	long GetIndex(CString pointId, int start = 3, BOOL full = false);
	long GetIndex();
	void Simulate();
	// simulation process
	void Process();
	LPCTSTR travprompt();
	double eastings();
	double northings();
	double ator(CString string);
	CString atodms(CString string);//generic for dms, d, g, r 
	CString rtodms(double radian);
	void reversexy();
	void xysuvice1(long row1, long row2);
	void xysuvice(long row1, long row2);
	void bdsuvice(int index);
	double atob(double pbearing, double angle);
	double dfrxy(double X1, double Y1, double X2, double Y2);
	double bfrxy(double X1, double Y1, double X2, double Y2);
	double afrxy(double X1, double Y1, double X2, double Y2, double X3, double Y3);

	double m_distance;
//	double m_distances;// total
	double m_dzero;
	double m_angle;
	double m_azero;
	double m_bearing;
	double m_closingbearing;
	double m_azimuth;
	double m_openingbearing;
	double m_slope;
	double m_Oeast1, m_Onorth1, m_Oeast2, m_Onorth2;
	double m_Ceast1, m_Cnorth1, m_Ceast2, m_Cnorth2;
	double easting1, northing1, easting2, northing2;
	double easting3,northing3;
	double easting, northing;
	BOOL bbearing;
//	double m_eastings, m_northings; // totals
	double m_yerror, m_xerror;
//	BOOL m_NewEandN;
	//corrections to distance, azimuth, angle
	BOOL m_Slope, m_MeanSeaLevel, m_CombinedCorrection, m_ZeroToDistance;
	BOOL m_TmtAzimuth, m_Convergence;
	BOOL m_TmtAngle, m_ZeroToAngle;
	BOOL m_Bowditch, m_Transit;
	//distance factor for curvature
	BOOL m_closed, m_UpdatingPointPicked;
	CPoint3d m_end;// 3d coordinates of both ends of a line
	CPoint3d m_start;
	CPoint3d m_next;
	CTabularProcess m_TP;
	friend class CCorrections;
	// a CGeometry object
	CGeometry m_geometry;
public:
	afx_msg void OnProcessGrowexternaltable();
	afx_msg void OnUpdateProcessGrowexternaltable(CCmdUI *pCmdUI);
public:
	void DblClickMsflexgridTrav();
public:
	void ClickMsflexgridTrav();
public:
	afx_msg void OnEditExchangecontrols();
public:
	afx_msg void OnUpdateEditExchangecontrols(CCmdUI *pCmdUI);
public:
	void SelChangeMsflexgridTrav();
public:
	afx_msg void OnProcessTraversesimulation();
public:
	afx_msg void OnUpdateProcessTraversesimulation(CCmdUI *pCmdUI);
public:
	afx_msg void OnEditSelectrows();
public:
	afx_msg void OnUpdateEditSelectrows(CCmdUI *pCmdUI);
public:
	void MouseMoveMsflexgridTrav(short Button, short Shift, long x, long y);
public:
	afx_msg void OnProcessAreaandinversebyselection();
public:
	afx_msg void OnColourTraversecoloura();
public:
	afx_msg void OnColourTraversecolourb();
public:
	afx_msg void OnColourHeaderrows();
public:
	afx_msg void OnColourReversecomputation();
public:
	afx_msg void OnProcessLockthistraverse();
public:
	afx_msg void OnUpdateProcessLockthistraverse(CCmdUI *pCmdUI);
public:
	afx_msg void OnExportPtidxyz();
public:
	afx_msg void OnExportPtidyxz();
public:
	afx_msg void OnExportXyzptid();
public:
	afx_msg void OnExportYxzptid();
public:
	afx_msg void OnExportPtidxyzc();
public:
	afx_msg void OnExportPtidyxzc();
public:
	afx_msg void OnUpdateExportPtidxyz(CCmdUI *pCmdUI);
public:
	afx_msg void OnUpdateExportPtidyxz(CCmdUI *pCmdUI);
public:
	afx_msg void OnUpdateExportXyzptid(CCmdUI *pCmdUI);
public:
	afx_msg void OnUpdateExportYxzptid(CCmdUI *pCmdUI);
public:
	afx_msg void OnUpdateExportPtidxyzc(CCmdUI *pCmdUI);
public:
	afx_msg void OnUpdateExportPtidyxzc(CCmdUI *pCmdUI);
public:
	afx_msg void OnEditTagasray();
public:
	afx_msg void OnUpdateEditTagasray(CCmdUI *pCmdUI);
public:
	afx_msg void OnProcessComputefinaltraverse();
public:
	afx_msg void OnUpdateProcessComputefinaltraverse(CCmdUI *pCmdUI);
	afx_msg void OnProcessWritecsv();
	afx_msg void OnUpdateProcessWritecsv(CCmdUI *pCmdUI);
	afx_msg void OnProcessExporttoexcel();
	afx_msg void OnKillFocus(CWnd* pNewWnd);
	afx_msg void OnSettingsOutputformats();
};

#undef AFX_DATA
#define AFX_DATA
/////////////////////////////////////////////////////////////////////////////


#endif // !defined(AFX_TRAVVIEW_H__2D423DA1_773B_11D6_808A_BBD9B080A073__INCLUDED_)
