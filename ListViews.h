// CListViews.h : interface of the CCListViews class
//
/////////////////////////////////////////////////////////////////////////////

#if !defined(AFX_CLISTVIEWS_H__1EECEF53_3FD0_11D6_808A_8B2CF7338D77__INCLUDED_)
#define AFX_CLISTVIEWS_H__1EECEF53_3FD0_11D6_808A_8B2CF7338D77__INCLUDED_
#include "resource.h"

//{{AFX_INCLUDES()
#include "TopoGraphicxGIS.h"
#include "tpms\TabularProcess.h"
#include "tpms\msflexgrid.h"
#include "tpms\point3d.h"
#include "tpms\geometry.h"
#include "tpms\ListTabs.h"
#include "tpms\HFString.h"
#include "tpms\DataObject.h"
#include "comResource.h"
#include "LoopProperty.h"	// Added by ClassView

#include "TpSymbols.h"
//}}AFX_INCLUDES
#include "MainFrm.h"

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
enum COLUMNS { FROPID, ANGLES, CORRNS, BEARING, DISTRAW, DISTCORS, DISTCORTED, DELTAY, SUMDELTAY, DELTAX, SUMDELTAX, NORTHING, EASTING, TOPID, COMMENTS };

class CListDoc;
class CListDataObj;
//class CSRDataBase;
class CTravObj;
class CCellState;


class CListViews : public CFormView
{
protected: // create from serialization only
	CListViews();
	DECLARE_DYNCREATE(CListViews)

public:
	//{{AFX_DATA(CListViews)
	enum { IDD = IDD_LIST_FORM };

	COLORREF m_bColorTravA;
	COLORREF  m_bColorTravB;
	COLORREF  m_bColorHeader;
	COLORREF  m_bColorReverse;
	bool m_TravObjLock;
	bool m_bf;
	long m_bColor;
	long m_fColor;
	long m_endRowOfTraverse;
	long m_TravPointIndex;//point index
	CMSFlexGrid	m_lg;
	//}}AFX_DATA
	CString	m_BlockString;

// Attributes
public:
	CListDoc* GetDocument();

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CListViews)
	public:
	void OnDraw(CDC* pDC, CPrintInfo* pInfo);
	void DrawTable(CDC* pDC, CPrintInfo* pInfo);
	void DocToClient(CRect& rect);
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
	virtual void OnPrepareDC(CDC* pDC, CPrintInfo* pInfo = NULL);
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual void OnInitialUpdate(); // called first time after construct
	virtual BOOL OnPreparePrinting(CPrintInfo* pInfo);
	virtual void OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnEndPrinting(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnPrint(CDC* pDC, CPrintInfo* pInfo);
	//}}AFX_VIRTUAL

// Implementation
protected:
	BOOL OnToolTipNotify(UINT id, NMHDR* pTTTStruct, LRESULT* pResult);
	void ClipRow();
	virtual ~CListViews();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;

#endif

public:
	void UpdateList();
	void updateTrav();
	CWordArray m_ColSel;
	CWordArray m_RowSel;	
	void GotoRow(long row);
	void PopulateCombo();
//	CStringArray m_Responses;
private:
	int WriteCell(long r, long c, CString s, BOOL editlock);
	CPropValueArray ListPropValues;
	CPropertyValues* prop;
	CPointArray m_PointArray;

	void  PropertyUpdate();
	void MakeACadDXF();
//	int GetPlotBound(int& pStart, int& pEnd, LISTTYPES ListType );
	void ViewProperties(DWORD aggregate);
	BOOL GetBPNumbers(CString& b, CString& p, CListDataObj* pListObj, BOOL inc = FALSE);
	void BeaconListing();
	int GetPlotCount(CListDataObj* pListObj);
	CString m_CurBlock;
	void SetColors(long row = -1, long col = -1);// set cell colors
	void SetBackColors(long cr, int inc);
	void movecol();
	bool GettingSpaceForAccuracyComputations;
	void CopyPoint();
	void MovePoint();
	BOOL ForbidenRows(long r1=0, long r2=0, long r3=0);
	int m_sIndex;
	void ModifyBP();
	LPCTSTR m_lpszFindWhat;
	LPCTSTR m_lpszReplaceWith;
    CFindReplaceDialog* m_Find;
    CFindReplaceDialog* m_FindReplace;
    BOOL m_bFindDialogOnly;
	BOOL m_TraverseSimulation;
	long m_rowFind, m_colFind;
	CHFString m_hfs;
	CString GetBeaconList(int index, CListDataObj* pListObj, int& nB);
	CString GetPlotArea(CString b, CString p, CString& strBeacon, CListDataObj* pListObj, int& nB);
	CString GetPlotOwner(CString b, CString p, CListDataObj* pListObj);
	BOOL GetttnPrompt(CMSFlexGrid& grid, CString& ttText, LISTTYPES listType);
	void GetStartCoordinates();
//	void GetXY(CString str, UINT msg, UINT msg2);
	int GetCoordinates(CString PointID, bool cfsPoint);// get coordinates of point
	BOOL GetCoordinates(long Index);
	BOOL GetCoordinates(CString str);
	BOOL GetCoordinatesFT(long index);
	long GetALine(int& nBlock, CString& pt1, CString& pt2);
	void SetCellStates();// Populate the table from archives
	void GetCellStates();// Store table to archives 
	LPCTSTR GetPrompt();
	double GetBackbearing();
	long GetBackbearingRow(long index);
	long GetAngleRow(long index);
	long GetBearingRow(long index);
	long GetBackbearingRow();
	long GetAngleRow();
	long GetBearingRow();
	CString AdjustY(long index);// adjust a point

	void ListTabing();
	CWordArray m_wList;
	BOOL ExtractList();
	void ParcelAnnotation(CString& block, CString& plot);
	CListTabs* m_pListTabs;
	CString m_RecomputedBlock;
	double m_dTotal;
	double SumColumn(long sr, long er, long col = 2L);
	void RemoveListObject();
	long FindStartRow(long sr = 0L, long sc = 0);
	void Heading();
	void Coordinating(bool getrow = true);
	BOOL m_EditAllowed;
	BOOL m_getPreviousbrg;
	BOOL m_bLineBearingComputed;
	BOOL m_ComputeNewBlock;
	BOOL IsControl(CString str);
	void OnAddTravrow();
	void PopList(LISTTYPES listType, int lStart, int lEnd);
	int SetColumnNumbers();
	int m_StartRow, m_inc;
    int m_SelStartRow;
	long m_livingCellRow;
	int	m_RowCount;
	int m_NumRows;
    int m_SelStartY;
    int m_SelStopY;
    int m_SelRows;
    int m_SelEndRow;
	long m_CurRow;// current row
	long m_pRow;
	long m_prRow;
    BOOL m_selection;
	CMenu m_menuPopup;
	CCellState* m_pCellState;
	CMainFrame* m_pWnd;
	CTopoGraphicxGISApp* m_pApp;
	CStdioFile* m_FileBlock;
	CStdioFile* m_RegisterFile;
 //   int selectedRange(int rStart);
	BOOL m_bRecompute;
	int m_HeaderRows;// number of header rows
	CString m_ttText;
	CMFCToolTipCtrl m_ToolTips;
	CListBox m_ListBox;
	long FindNextRow();
	double m_x0, m_y0, m_z0;
	double m_x1, m_y1, m_z1;
	double m_x2, m_y2, m_z2;
	double m_x3, m_y3, m_z3;
	double m_x5, m_y5, m_z5;
	double m_B, m_G9, m_B9, m_G;
	CDms m_dms;
	void GetUML();
	void DeleteItems(int listNo, int startindex);// for deleting entire row by elements
	void SaveItems(CPoint3d* pt3d);// for saving entire row by elements
	void CheckDuplicates(long row, BOOL pOnly = true);
	CStringArray m_gsa;
	float m_dref2;
	float m_dref1;
	float auml();
	CPoint3d m_tachyPoint;
	CPoint3d m_Instrument;
	CPoint3d m_Reference1;
	CPoint3d m_Reference2;
	CPoint3d m_Reference;
	double m_elevationAngle;// from zenith
	double m_Angle;// from triangle solution
	void Triangle();
	double m_ZenithAngle;
    double m_HeightOfInst1, m_h1;
    double m_HeightOfInst2, m_h2;
	float m_InstrumentHeight;
	float m_VerticalHeightDifference;
	float m_SlopeDistance;
	double m_distance;
	double m_bearing;
	float m_Lower;
	float m_Mid;
	float m_Upper;
	void Tachy();
	void rsd();
	double ComputeBaseLine();
	long FindColumn();
	void CopyFromPreviousEntry(CString str, long row, long nCol);
	void SetHeaderText();
	void PostProcess(long row);
	void AnnotateParcel(long row);
	long m_LastClip;
	CFont* m_oldfont;
	int HEIGHT;
	int WIDTH;
	void GetDocExtent(CDC* pDC);
	int m_PageWidth;
	int m_PageHeight;
	int m_cxCaps;
	int m_cyChar;
	int m_cxChar;
	UINT_PTR m_nWindowTimer;
	BOOL m_ColsToPrint[12];// printing columns
	int m_PrintingStart;// starting line for printing
	BOOL m_bTrilateration;
	BOOL m_bComputeArea;
	BOOL m_bCorrectTableEntry;
	BOOL m_bLockELEvents;// lock EnterCell or LeaveCell Events
	BOOL m_bMsgFromAddRow;
	BOOL m_bPlottingCommand;
	BOOL m_bPlotting;
	BOOL m_bPlottingPointPicked;
	BOOL m_bUpdating;
	BOOL m_bAlignment;
	BOOL m_bTachyometry;
	BOOL m_bListing;
	BOOL m_bParcelation;
	BOOL m_bCanUpdatePointCount;
	BOOL m_bIsLeavingCell;
	void AdjustPoint(long StartRow, long EndRow);
	BOOL LoopEnd(long StartRow, long row);
	long m_LoopRowStart;
	int m_BlockCount;
	int m_PlotCount;
	double m_northing2;
	double m_easting2;
	double m_northing1;
	double m_easting1;
	CString m_easting;
	CString m_northing;
	CString m_eastingC;
	CString m_northingC;
	CString	m_BackPointId;
	CString	m_FirstPointId;
	CString	m_LastPointId;
	CString m_ObservingPointId;
	CString m_ObservedPointId;
	CString m_ObservedDistance;
	CString m_ObservedAngle;
	CString m_ObservedBearing;
	CString m_ToPointId;
	double m_dzero;
	double m_angle;
	double m_azero;
//	double m_bearing;
	double m_closingbearing;
	double m_azimuth;
	double m_openingbearing;
	double m_slope;
	double m_Oeast1, m_Onorth1, m_Oeast2, m_Onorth2;
	double m_Ceast1, m_Cnorth1, m_Ceast2, m_Cnorth2;
	double easting1, northing1, easting2, northing2;
	double easting3, northing3;
	double easting, northing;
	BOOL bbearing;
	long m_CurrentRow;

	CString	m_BearingFromLastPoint;// ending
	CString	m_LastPointEasting;
	CString	m_LastPointNorthing;
	CString	m_LastForeNorthing;
	CString	m_LastForeEasting;

	void Process(LISTTYPES ListType);
	void TravProcess();
	void reversexy();
	void xysuvice1(long row1, long row2);
	void xysuvice(long row1, long row2);
	void bdsuvice(int index);
	double ator(CString string);
	CString atodms(CString string);//generic for dms, d, g, r 
	CString rtodms(double radian);
	void BackDistances();
	void CalculateInverse();
	double CalculateColumnSum(long index, long col, bool positiveSum=false);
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
	BOOL m_AreaCommand;
	int m_AreaPointCount;// number of point selected for area
	BOOL m_RowOneForAreaPicked;// first row picked
	long m_RowOneForArea;// table row destination
	double atob(double pbearing, double angle);
	double dfrxy(double X1, double Y1, double X2, double Y2);
	double bfrxy(double X1, double Y1, double X2, double Y2);
	double afrxy(double X1, double Y1, double X2, double Y2, double X3, double Y3);
	int m_iNumberOfList;
	BOOL RowIsEmpty(long row, LISTTYPES lt=none);
	CString m_APoint1;
	CString m_APoint2;
	CString m_GridText;
	CString m_textString;
	CString m_OnEnterCellText;
	CString m_OnLeaveCellText;
	int m_nCurrentList;
	CString m_sFixedAzim;
	CString m_PO;
	CString m_IB;
	CString	m_ClosingPointOne;// end point coordinates
	CString	m_ClosingPointTwo;
	CString	m_OpeningPointOne;
	CString	m_OpeningPointTwo;
	int	m_LinearError;// accuracy parameters
	CString	m_XError;
	CString	m_YError;
	int		m_LoopNumber;// traverse loop count
	int		m_CurrentLoop;// current loop number
	double	m_TotalAzimuthError;
	CString m_strTotalAzimuthError;
	float	m_AzimuthErrorPS;
	int	m_NumberOfStations;
	int	m_NumberOfUniqueStations;
	int m_NumberOfColumns;
	CString AdjustX(long index);//adjust a point
	CString AdjAzi(long index);// adjust one azimuth
	void GetYError();// get total northing error
	void GetXError();// get total easting error
	double GetX(CString string);// get easting at point
	double GetY(CString string);// get northing at point
	void GetAziError();
	void Simulate();
	long GetIndex(CString pointId, int start = 3, BOOL full = false);
	long GetIndex();
	int TravIndexes(int index, int& iStartIndex, int& iEndIndex, BOOL IsBearing = TRUE );

	CString	m_blockstring;
	BOOL m_TravLoopCheck;
	LISTTYPES m_ListType;
	void SetValues();
	CListDoc* m_pDoc;
	CListDataObj* m_pListObj;
	CStringArray ListNames;
	CString ListName;
	int NameIndex(CString name);
	void AddRow();
	void SetTableColWidths();
	void InitObj(LISTTYPES ListType);
	void InitGrid();
	// a CGeometry object
	CGeometry m_geometry;
	// a CTabularProcess object
	CTabularProcess m_TP;
	ADJUSTMENTTYPE m_AdjustmentType; //bowditch, transit
	void CorrectDistance();//correction operations
	void CorrectAzimuth();
	BOOL CorrectAngle();
	long m_anglerow, m_bearingrow, m_backbearingrow, m_nControls;
	long rawxyrow;
	BOOL CheckForRay(long RayCol = 13L);
	long CheckForBack(int RayCol = 13L);
	void OnChangeAzierrorPs();
	void OnChangeXerror();
	void OnChangeYerror();
	void OnStartingPoint1();
	void OnStartingPoint2();
	BOOL CheckClose();
	BOOL CheckCloseBearing();
	BOOL CheckOpeningTag();
	BOOL Getb(long index);
	BOOL m_SettingColorsOnly;
	void RunThrough(int StartIndex, int EndIndex);
	CString m_Ray;// contains "RAY"
	CStringArray m_rayStations;
	long m_lRayRow;
	BOOL m_ReCompute;
	CLoopProperty* m_pTravLoop;
	int m_endIndex;
	int m_startIndex;
	int m_sAzimuthIndex;
	int m_eAzimuthIndex;
	double m_Longitude;
	double m_Latitude;
//	BOOL Getb(long index);
	BOOL Getd(long Index);
	double eastings();
	double northings();
	double m_yerror, m_xerror;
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
	friend class CCorrections;
// Generated message map functions
protected:
	//{{AFX_MSG(CListViews)
	afx_msg void OnAdjustmentBowditch();
	afx_msg void OnAdjustmentTransit();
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

	afx_msg void OnUpdateProcessPick(CCmdUI* pCmdUI);
	afx_msg void OnProcessUndopick();
	afx_msg void OnProcessTraversesimulation();
	afx_msg void OnComputeColumns(UINT index);// Computing On Columns
	afx_msg void OnUpdateComputeColumns(CCmdUI* pCmdUI);
public:
	afx_msg void OnUpdateProcessTraversesimulation(CCmdUI *pCmdUI);
	afx_msg void OnDestroy();
	afx_msg void OnSetFocus(CWnd* pOldWnd);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnEditClearlist();
	afx_msg void OnUpdateEditClearlist(CCmdUI* pCmdUI);
	afx_msg void OnEditAddrow();
	afx_msg void OnEditCut();
	afx_msg void OnUpdateEditCut(CCmdUI* pCmdUI);
	afx_msg void OnEditInsertrow();
	afx_msg void OnUpdateEditInsertrow(CCmdUI* pCmdUI);
	afx_msg void OnEditNewAlign();
	afx_msg void OnUpdateEditNewAlign(CCmdUI* pCmdUI);
	afx_msg void OnEditNewlist();
	afx_msg void OnUpdateEditNewlist(CCmdUI* pCmdUI);
	afx_msg void OnEditNextlist();
	afx_msg void OnUpdateEditNextlist(CCmdUI* pCmdUI);
	afx_msg void OnEditPrevlist();
	afx_msg void OnEditClearloop();
	afx_msg void OnUpdateEditClearloop(CCmdUI* pCmdUI);
	afx_msg void OnEditNewloop();
	afx_msg void OnEditNextloop();
	afx_msg void OnUpdateEditNextloop(CCmdUI* pCmdUI);
	afx_msg void OnEditPreviousloop();
	afx_msg void OnUpdateEditPreviousloop(CCmdUI* pCmdUI);
	afx_msg void OnUpdateEditPrevlist(CCmdUI* pCmdUI);
	afx_msg void OnEditRemovelist();
	afx_msg void OnUpdateEditRemovelist(CCmdUI* pCmdUI);
	afx_msg void OnEditRedrow();
	afx_msg void OnUpdateEditRedrow(CCmdUI* pCmdUI);
	afx_msg void OnEditMoverow();
	afx_msg void OnUpdateEditMoverow(CCmdUI* pCmdUI);
	afx_msg void OnSettingsListing();
	afx_msg void OnSettingsPercelation();
	afx_msg void OnSettingsAlignment();
	afx_msg void OnSettings3dtachy();
	afx_msg void OnSettingsOgunListing();
	afx_msg void OnSettingsTraverse();
	afx_msg void OnSettingsRegListing();
	afx_msg void OnSettingsDocaccess();
	afx_msg void OnUpdateSettingsDocaccess(CCmdUI* pCmdUI);
	afx_msg void OnSettingsDatainputmodeNormal();
	afx_msg void OnUpdateSettingsDatainputmodeNormal(CCmdUI* pCmdUI);
	afx_msg void OnSettingsDatainputmodePredictive();
	afx_msg void OnUpdateSettingsDatainputmodePredictive(CCmdUI* pCmdUI);
	afx_msg void OnSettingsBlockNumberSystem();
	afx_msg void OnUpdateSettingsBlockNumberSystem(CCmdUI* pCmdUI);
	afx_msg void OnSettingsPlotNumberSystem();
	afx_msg void OnUpdateSettingsPlotNumberSystem(CCmdUI* pCmdUI);
	afx_msg void OnSettingsProjectionGrid();
	afx_msg void OnSettingsReferenceellipsoid();
	afx_msg void OnSettingsFontHeading();
	afx_msg void OnSettingsFontFormentries();
	afx_msg void OnSettingsFontAnnotations();
	afx_msg void OnSettingsSelectcolumns();
	afx_msg void OnSettingsDisplaytablecolumn();
	afx_msg void OnUpdateSettingsDisplaytablecolumn(CCmdUI* pCmdUI);
	//	afx_msg void OnSettingsProjectiongrid();

	afx_msg void OnToolsCalculator();
	afx_msg void OnProcessPick();
	afx_msg void OnProcessPlot();
	afx_msg void OnUpdateProcessPlot(CCmdUI* pCmdUI);
	afx_msg void OnUpdateProcessRegister(CCmdUI* pCmdUI);
	afx_msg void OnProcessRegister();
	afx_msg void OnProcessConversionsToutm();
	afx_msg void OnProcessComputedistance();
	afx_msg void OnProcessBoundarylength();
	afx_msg void OnEditFind();
	afx_msg void OnUpdateEditFind(CCmdUI* pCmdUI);
	afx_msg void OnEditFindAndReplace();
	afx_msg void OnUpdateEditFindAndReplace(CCmdUI* pCmdUI);
	afx_msg void OnMakeblockfile();
	afx_msg void OnUpdateMakeblockfile(CCmdUI* pCmdUI);
	afx_msg void OnProcessArea();
	afx_msg void OnUpdateProcessArea(CCmdUI* pCmdUI);
	afx_msg void OnEditNewblock();
	afx_msg void OnUpdateEditNewblock(CCmdUI* pCmdUI);
	afx_msg void OnEditRecompute();
	afx_msg void OnUpdateEditRecompute(CCmdUI* pCmdUI);
	afx_msg void OnEditNewplot();
	afx_msg void OnViewProperties();
	afx_msg void OnUpdateEditNewplot(CCmdUI* pCmdUI);
	afx_msg void OnSettingsOperationTrilateration();
	afx_msg void OnSettingsSetHeaderString();
	afx_msg void OnSettingsSetFooterString();
	afx_msg void OnSettingsConstants();
	afx_msg void OnUpdateSettingsConstants(CCmdUI* pCmdUI);

	afx_msg void OnHelpListhelp();
	afx_msg void OnUpdateFilePrint(CCmdUI *pCmdUI);
	afx_msg void OnAddtoreport();
	afx_msg void OnUpdateAddtoreport(CCmdUI *pCmdUI);
	afx_msg LONG OnFindReplace(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnSetListing(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnGetCoordinates(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnGetResponse(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnTableProcess(WPARAM wParam, LPARAM lParam);
//	afx_msg LRESULT CListViews::OnSetAcadaParams(WPARAM wParam, LPARAM lParam);
	afx_msg void OnProcessGrowexternaltable();
	afx_msg void OnUpdateProcessGrowexternaltable(CCmdUI *pCmdUI);
	afx_msg void OnProcessWritecsv();
	afx_msg void OnUpdateProcessWritecsv(CCmdUI *pCmdUI);
	afx_msg void OnEditDupCheck();
	afx_msg void OnUpdateEditDupCheck(CCmdUI *pCmdUI);
	afx_msg void OnEditDupsCheck();
	afx_msg void OnUpdateEditDupsCheck(CCmdUI *pCmdUI);
	afx_msg void OnEditDupsCheckReport();
	afx_msg void OnUpdateEditDupsCheckReport(CCmdUI *pCmdUI);
	afx_msg void OnProcessExporttoexcel();
	afx_msg void OnKillFocus(CWnd* pNewWnd);
	afx_msg void OnLButtonDblClk(UINT nFlags, CPoint point);
	afx_msg void OnRownumberAdd();
	afx_msg void OnRownumberRemove();
	afx_msg void OnListingHelp();
	afx_msg void OnHelpKeyboardmap();
	afx_msg void OnProcessExporttodxf();
	afx_msg void OnLstviewInputbox();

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
	DECLARE_EVENTSINK_MAP()
    void ClickCoordinateSheet();
	afx_msg void OnKeyPressCoordinateSheet(short FAR* KeyAscii);
	afx_msg void OnEnterCellCoordinateSheet();
	afx_msg void OnLeaveCellCoordinateSheet();
	afx_msg void OnDblClickCoordinateSheet();
	afx_msg void OnMouseMoveCoordinateSheet(short Button, short Shift, long x, long y);
	afx_msg void OnMouseDownCoordinateSheet(short Button, short Shift, long x, long y);
	afx_msg void OnMouseUpCoordinateSheet(short Button, short Shift, long x, long y);
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnSettingsDrawingparameters();
	afx_msg void OnBlockplotheaderAdd();
	afx_msg void OnBlockplotheaderRemove();
	afx_msg void OnUpdateBlockplotheaderAdd(CCmdUI *pCmdUI);
	afx_msg void OnUpdateBlockplotheaderRemove(CCmdUI *pCmdUI);
	afx_msg void OnSettingsOutputformats();
	afx_msg void OnProcessLineplot();
	afx_msg void OnUpdateProcessLineplot(CCmdUI *pCmdUI);
	afx_msg void OnProcessPointplot();
	afx_msg void OnUpdateProcessPointplot(CCmdUI *pCmdUI);
	afx_msg void OnProcessTranslatelist();
	afx_msg void OnUpdateProcessTranslatelist(CCmdUI *pCmdUI);
	afx_msg LRESULT OnClosingPoint1(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnClosingPoint2(WPARAM wParam, LPARAM lParam);
	afx_msg void OnImportFromcsv();
	afx_msg void OnImportFromexcel();
	afx_msg void OnUpdateImportFromexcel(CCmdUI *pCmdUI);
	afx_msg void OnUpdateImportFromcsv(CCmdUI *pCmdUI);
	afx_msg void OnExportParceltodxf();
	afx_msg void OnUpdateExportParceltodxf(CCmdUI *pCmdUI);
	afx_msg void OnExportParceltocsv();
	afx_msg void OnUpdateExportParceltocsv(CCmdUI *pCmdUI);
	afx_msg void OnExportTabletoexcelworkbook();
	afx_msg void OnUpdateExportTabletoexcelworkbook(CCmdUI *pCmdUI);
	afx_msg void OnExportTocsvforshapefileplot();
	afx_msg void OnUpdateExportTocsvforshapefileplot(CCmdUI *pCmdUI);

// Transformations Portion
	afx_msg void OnTransGrid();
	afx_msg void OnUpdateTransGrid(CCmdUI* pCmdUI);
	afx_msg void OnTransGridangle();
	afx_msg void OnUpdateTransGridangle(CCmdUI* pCmdUI);
	afx_msg void OnTransUtmntmgeo();
	afx_msg void OnUpdateTransUtmntmgeo(CCmdUI* pCmdUI);
	afx_msg void On7parametertransformations();
	afx_msg void OnUpdate7parmtransformations(CCmdUI* pCmdUI);
	//}}AFX_MSG
	void CopyToClipBoard();
	void CopyFromClipBoard();
	void PastingFromClipBoard();
	void GetUniqueRayStations(int nStart = 0);
private:
	CString GetRayStations(long i);
    void ComputeTableXY(BOOL bGridNoAngle = TRUE);
	BOOL ProcesssArea();
	void TableParms();
	int m_FirstPropertyIndex;
	BOOL TransForm(double& x, double& y, double& z);
	void GetEllipsoids();
	CArray<double, double>m_d2p;
	void ComputeGeographics(double a, double e, double& x, double& y, double& z, double& lat, double& lon, double& h);
	void SpaceXYZ(double a, double e, double p, double g, double h, double& x, double& y, double& z);
	//	void Transform(double a, double e, double phi, double g, double h, double& X, double& Y, double& Z);
	void ComputeXY(BOOL bGridNoAngle = TRUE);
    void GridParms();
	void Grid(long rw, long c);// grid to grid transformations
	void Datum(long rw, long c);// trans due to change in ellipsoid
	void GridAngle(long rw, long c);// trans due grid scale factor and rotation angle
	void Utmntm(long rw, long c);//  utm-geo-ntm mutual conversions
	void Initialise();
	void GridConstants(BOOL utm = TRUE);
	bool SetGridConstants(BOOL utm = TRUE);
	void DatumParms();
	int m_nTransNumber;
	BOOL m_Counted;
	void CountPoint();
	int m_PointCount;
	int m_NumCols;

	double m_fs, m_ft, m_f0;// source and target flattening
	double m_es, m_et, m_e0;// source and target eccentricity
	double m_as, m_at, m_a0;// source and target major axis
	double m_eps, m_ept, m_ep0;//source and target 2nd eccentricity
	double m_sf, m_cmd, m_fn, m_fe;
	double m_sn;//source northing
	double m_se;//source easting
	double m_sh;//source height
	CDms m_slat;//source latitude
	CDms m_slon;//source longitude
	double m_sgh;//source geodetic height
	double m_tn;//target northing
	double m_te;//target easting
	double m_th;//target height
	CDms m_tlat;//target latitude
	CDms m_tlon;//target longitude
	double m_tgh;//target geodetic height
	CDms m_Lonfn;
	double m_ue;// utm easting
	double m_un;// utm northing
	double m_le;// ltm easting
	double m_ln;// ltm easting
	double m_latitude;
	double m_longitude;
	// a CTabularProcess object
	CUGNconversions* m_pConversions;
	void SetProjectGrid();
	CUtmzoning m_utmzoning;
public:


	afx_msg void OnEditCopy();
	afx_msg void OnEditPaste();
	afx_msg void OnUpdateEditPaste(CCmdUI *pCmdUI);
	afx_msg void OnUpdateEditCopy(CCmdUI *pCmdUI);
	afx_msg void OnEditInsertdata();
	afx_msg void OnUpdateEditInsertdata(CCmdUI *pCmdUI);
	afx_msg void OnEditTranslatecoordinates();
	afx_msg void OnUpdateEditTranslatecoordinates(CCmdUI *pCmdUI);
    afx_msg void OnEditCorrecttabledata();
    afx_msg void OnUpdateEditCorrecttabledata(CCmdUI *pCmdUI);
	afx_msg void OnMakeShapefile();
	afx_msg void OnUpdateMakeShapefile(CCmdUI *pCmdUI);
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg void OnProcessPredictive();
	afx_msg void OnUpdateProcessPredictive(CCmdUI *pCmdUI);
	afx_msg void OnChar(UINT nChar, UINT nRepCnt, UINT nFlags);
	void KeyDownCoordinateSheet(short* KeyCode, short Shift);
	void KeyUpCoordinateSheet(short* KeyCode, short Shift);
	afx_msg void OnBtnCelltext();
	afx_msg void OnUpdateBtnCelltext(CCmdUI *pCmdUI);
};

#ifndef _DEBUG  // debug version in CListViews.cpp
inline CListDoc* CListViews::GetDocument()
   { return (CListDoc*)m_pDocument; }
#endif

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_CListViews_H__1EECEF53_3FD0_11D6_808A_8B2CF7338D77__INCLUDED_)
