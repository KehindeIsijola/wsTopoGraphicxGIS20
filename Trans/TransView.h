//{{AFX_INCLUDES()
//}}AFX_INCLUDES
#if !defined(AFX_TRANSVIEW_H__2F1D94C4_8C6D_11D6_808A_A1A8A5C4937E__INCLUDED_)
#define AFX_TRANSVIEW_H__2F1D94C4_8C6D_11D6_808A_A1A8A5C4937E__INCLUDED_
#include "resource.h"
#include "..\comResource.h"
#include "..\TopoGraphicxGIS.h"
#include "..\MainFrm.h"
#include "..\tpms\tpms.h"
#include "..\tpms\Geometry.h"
#include "..\tpms\TabularProcess.h"
#include "..\tpms\msflexgrid.h"
#include "..\tpms\utmzoning.h"
#include "..\tpms\point3d.h"
#include "..\tpms\ListTabs.h"
#include "..\tpms\CellState.h"

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
class CTransObj;
/////////////////////////////////////////////////////////////////////////////
// CTransView form view

#ifndef __AFXEXT_H__
#include <afxext.h>
#endif
class CTransDoc;
class CUtmzoning;

class CLASS_DECL_TRANS CTransView : public CFormView
{
protected:
	CTransView();           // protected constructor used by dynamic creation
	DECLARE_DYNCREATE(CTransView)
	BOOL m_bRedundant;
// Form Data
public:
	//{{AFX_DATA(CTransView)
	enum { IDD = IDD_TRANS_FORM };
	CMSFlexGrid	m_trans;
	//}}AFX_DATA

// Attributes

// Operations

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CTransView)
	public:
	virtual void OnInitialUpdate();
	virtual void OnPrepareDC(CDC* pDC, CPrintInfo* pInfo = NULL);
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual void OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnEndPrinting(CDC* pDC, CPrintInfo* pInfo);
	virtual BOOL OnPreparePrinting(CPrintInfo* pInfo);
	virtual void OnPrint(CDC* pDC, CPrintInfo* pInfo);
	//}}AFX_VIRTUAL

// Implementation
protected:
	BOOL OnToolTipNotify(UINT id, NMHDR* pTTTStruct, LRESULT* pResult);
	virtual ~CTransView();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

	// Generated message map functions
	//{{AFX_MSG(CTransView)
	afx_msg void OnTransGrid();
	afx_msg void OnUpdateTransGrid(CCmdUI* pCmdUI);
	afx_msg void OnTransGridangle();
	afx_msg void OnUpdateTransGridangle(CCmdUI* pCmdUI);
	afx_msg void OnTransUtmntmgeo();
	afx_msg void OnUpdateTransUtmntmgeo(CCmdUI* pCmdUI);
	afx_msg void OnKeyPressTransGrid(short FAR* KeyAscii);
	afx_msg void OnEnterCellTransGrid();
	afx_msg void OnLeaveCellTransGrid();
	afx_msg void OnSettingsSelectcolumns();
	afx_msg void OnSettingsDisplaytablecolumn();
	afx_msg void OnSettingsDatainputmodeNormal();
	afx_msg void OnSettingsDatainputmodePredictive();
	afx_msg void OnToolsCalculator();
	afx_msg void OnEditClears();
	afx_msg void OnEditNew();
	afx_msg void OnEditNext();
	afx_msg void OnEditPrevious();
	afx_msg void OnEditAddrow();
	afx_msg void OnEditRedrow();
	afx_msg void OnEditInsertrow();
	afx_msg void OnEditFind();
	afx_msg void OnUpdateEditFind(CCmdUI* pCmdUI);
	afx_msg void OnEditFindAndReplace();
	afx_msg void OnUpdateEditFindAndReplace(CCmdUI* pCmdUI);
	afx_msg void OnProcessPick();
	afx_msg void OnUpdateProcessPick(CCmdUI* pCmdUI);
	afx_msg void OnMakeblockfile();
	afx_msg void OnUpdateMakeblockfile(CCmdUI* pCmdUI);
	afx_msg void OnProcessAreaInverse();
	afx_msg void OnProcessBoundarylength();
	afx_msg void OnProcessRegister();
	afx_msg void OnUpdateProcessRegister(CCmdUI* pCmdUI);
	afx_msg void OnProcessComputedistance();
	afx_msg void OnMouseDownTransGrid(short Button, short Shift, long x, long y);
	afx_msg void OnMouseMoveTransGrid(short Button, short Shift, long x, long y);
	afx_msg void OnSettingsProjectiongrid();
	afx_msg void OnUpdateSettingsProjectiongrid(CCmdUI* pCmdUI);
	afx_msg void On7parametertransformations();
	afx_msg void OnUpdate7parmtransformations(CCmdUI* pCmdUI);
	afx_msg void OnHelpTransformationhelp();
	afx_msg void OnSettingsDocaccess();
	DECLARE_EVENTSINK_MAP()
	//}}AFX_MSG
	afx_msg void OnSetFocus(CWnd* pOldWnd);
//	afx_msg void OnFilePrint(CDC* pDC, CPrintInfo* pInfo);
	afx_msg void OnUpdateFilePrint(CCmdUI *pCmdUI);
	afx_msg void OnAddtoreport();
	afx_msg void OnUpdateAddtoreport(CCmdUI *pCmdUI);
	afx_msg LONG OnFindReplace(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnGetResponse(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnSetListing(WPARAM wParam, LPARAM lParam);
	DECLARE_MESSAGE_MAP()
private:
	CToolTipCtrl m_ToolTips;
	LPCTSTR GetPrompt();
	CString m_ttText;
	LPCTSTR m_lpszFindWhat;
	LPCTSTR m_lpszReplaceWith;
    CFindReplaceDialog* m_Find;
    CFindReplaceDialog* m_FindReplace;
    BOOL m_bFindDialogOnly;
    long m_rowFind, m_colFind;
	int m_FirstPropertyIndex;

	CString m_BlockString;// block header
	BOOL TransForm(double& x , double& y, double& z);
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
	void SetHeaderText();
	void ListTabing();
	void SetCellStates();
	void GetCellStates();
	CWordArray m_ColSel;
	CWordArray m_RowSel;	
	CWordArray m_wList;
	BOOL ExtractList();
	CListTabs* m_pListTabs;
	CCellState* m_pCellState;
	CTopoGraphicxGISApp* m_pApp;
	CMainFrame* m_pWnd;
	CMenu m_menuPopup;
	long m_pRow;
	long m_prRow;
	CStdioFile* m_FileBlock;
	CStdioFile* m_RegisterFile;
	void DatumParms();
	int m_nTransNumber;
	int m_nCurrentTrans;
	CTransObj* m_pTransObj;
	void UpdateTrans();
	void SetValues();
	void AddRow();
	void ClipRow(long rowstart, long rowend);
	BOOL m_Counted;
	void CountPoint();
	int m_PointCount;
	CFont* m_oldfont;
	int m_cxChar, m_cxCaps, m_cyChar;
	void GetDocExtent(CDC* pDC);
	BOOL m_ColsToPrint[15];// printing columns
	int WIDTH;
	int HEIGHT;
	int m_StartRow;// start of page printing row
//	CStdioFile* m_FileBlock;
	int m_PageWidth;
	int m_PageHeight;
	int m_NumRows;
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
	// a CGeometry object
	CGeometry m_geometry;
	// a CTabularProcess object
	CTabularProcess m_TP;
	CUGNconversions* m_pConversions;
	void SetProjectGrid();
	CUtmzoning m_utmzoning;
	CTransDoc* m_pDoc;
	void SetTableColWidths();
	CString m_textString;
	CString m_GridText;
	TRANSTYPES m_transType;
	void InitGrid();
public:
	CPropValueArray ListPropValues;
	CPropertyValues* prop;
	void  PropertyUpdate();
	void ViewProperties(DWORD aggregate);

	afx_msg void OnProcessGrowexternaltable();
	afx_msg void OnUpdateProcessGrowexternaltable(CCmdUI *pCmdUI);
	afx_msg void OnProcessWritecsv();
	afx_msg void OnUpdateProcessWritecsv(CCmdUI *pCmdUI);
	afx_msg void OnProcessExporttoexcel();
	afx_msg void OnSettingsOutputformats();
	afx_msg void OnViewProperties();
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_TRANSVIEW_H__2F1D94C4_8C6D_11D6_808A_A1A8A5C4937E__INCLUDED_)
