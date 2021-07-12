//{{AFX_INCLUDES()
#include "..\tpms\TabularProcess.h"
#include "..\tpms\msflexgrid.h"
#include "..\tpms\CellState.h"
#include "..\tpms\ListTabs.h"
//}}AFX_INCLUDES
#if !defined(AFX_LEVELVIEW_H__C59F221C_6CA1_4096_8132_A79858C5AA90__INCLUDED_)
#define AFX_LEVELVIEW_H__C59F221C_6CA1_4096_8132_A79858C5AA90__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// LevelView.h : header file
//
#include "resource.h"
#include "..\TpSymbols.h"
#include <afxtempl.h>
#include "..\TopoGraphicxGIS.h"
#include "..\MainFrm.h"
#include "LevelFrame.h"


/////////////////////////////////////////////////////////////////////////////
// CLevelView form view
//#include <Afxtempl.h>
#ifndef __AFXEXT_H__
#include <afxext.h>
#endif
class CLevelDoc;
class CLevelsObj;

#ifdef LEVEL_IMPL
   #define CLASS_DECL_LEVEL   __declspec(dllexport)
#else
	#define CLASS_DECL_LEVEL   __declspec(dllimport)
#endif

class CLASS_DECL_LEVEL CLevelView : public CFormView
{
protected:
	CLevelView();           // protected constructor used by dynamic creation
	DECLARE_DYNCREATE(CLevelView)
	BOOL m_bRedundant;
// Form Data
public:
	//{{AFX_DATA(CLevelView)
	enum { IDD = IDD_LEVEL_FORM };
	CMSFlexGrid	m_level;
	BOOL bPropertyUpdated;
//}}AFX_DATA

// Attributes
public:
	CLevelDoc* GetDocument();

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CLevelView)
	public:
	BOOL OnToolTipNotify(UINT id, NMHDR* pTTTStruct, LRESULT* pResult);
	virtual void OnInitialUpdate();
	virtual void OnPrepareDC(CDC* pDC, CPrintInfo* pInfo = NULL);
	virtual BOOL Create(LPCTSTR lpszClassName, LPCTSTR lpszWindowName, DWORD dwStyle, const RECT& rect, CWnd* pParentWnd, UINT nID, CCreateContext* pContext = NULL);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual void OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnDraw(CDC* pDC);
	virtual void OnEndPrinting(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnEndPrintPreview(CDC* pDC, CPrintInfo* pInfo, POINT point, CPreviewView* pView);
	virtual BOOL OnPreparePrinting(CPrintInfo* pInfo);
	virtual void OnPrint(CDC* pDC, CPrintInfo* pInfo);
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	//}}AFX_VIRTUAL

// Implementation
protected:
	virtual ~CLevelView();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

	// Generated message map functions
	//{{AFX_MSG(CLevelView)
	afx_msg void OnKeyPressHeightgrid(short FAR* KeyAscii);
	afx_msg void OnEnterCellHeightgrid();
	afx_msg void OnLeaveCellHeightgrid();
	afx_msg void OnSettingsSelectcolumns();
	afx_msg void OnSettingsDisplaytablecolumn();
	afx_msg void OnSettingsDatainputmodePredictive();
	afx_msg void OnUpdateSettingsDatainputmodePredictive(CCmdUI* pCmdUI);
	afx_msg void OnSettingsDatainputmodeNormal();
	afx_msg void OnToolsCalculator();
	afx_msg void OnUpdateSettingsDatainputmodeNormal(CCmdUI* pCmdUI);
	afx_msg void OnProcessUndopick();
	afx_msg void OnUpdateProcessUndopick(CCmdUI* pCmdUI);
	afx_msg void OnProcessRegister();
	afx_msg void OnUpdateProcessRegister(CCmdUI* pCmdUI);
	afx_msg void OnProcessPick();
	afx_msg void OnUpdateProcessPick(CCmdUI* pCmdUI);
	afx_msg void OnMakeblockfile();
	afx_msg void OnUpdateMakeblockfile(CCmdUI* pCmdUI);
	afx_msg void OnLevellingRiseandfall();
	afx_msg void OnUpdateLevellingRiseandfall(CCmdUI* pCmdUI);
	afx_msg void OnLevellingHeightofinstrument();
	afx_msg void OnUpdateLevellingHeightofinstrument(CCmdUI* pCmdUI);
	afx_msg void OnEditPrevious();
	afx_msg void OnUpdateEditPrevious(CCmdUI* pCmdUI);
	afx_msg void OnEditRedrow();
	afx_msg void OnUpdateEditRedrow(CCmdUI* pCmdUI);
	afx_msg void OnEditPaste();
	afx_msg void OnUpdateEditPaste(CCmdUI* pCmdUI);
	afx_msg void OnEditNext();
	afx_msg void OnUpdateEditNext(CCmdUI* pCmdUI);
	afx_msg void OnEditNew();
	afx_msg void OnUpdateEditNew(CCmdUI* pCmdUI);
	afx_msg void OnEditInsertrow();
	afx_msg void OnUpdateEditInsertrow(CCmdUI* pCmdUI);
	afx_msg void OnEditClears();
	afx_msg void OnUpdateEditClears(CCmdUI* pCmdUI);
	afx_msg void OnEditAddrow();
	afx_msg void OnUpdateEditAddrow(CCmdUI* pCmdUI);
	afx_msg void OnEditFind();
	afx_msg void OnUpdateEditFind(CCmdUI* pCmdUI);
	afx_msg void OnEditFindAndReplace();
	afx_msg void OnUpdateEditFindAndReplace(CCmdUI* pCmdUI);
	afx_msg void OnCancelMode();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	//afx_msg void OnUpdateProcessNextstatus(CCmdUI* pCmdUI);
	afx_msg void OnHelpLevelhelp();
	afx_msg void OnSettingsDocaccess();
	afx_msg void OnUpdateFilePrint(CCmdUI *pCmdUI);
	afx_msg void OnAddtoreport();
	afx_msg void OnUpdateAddtoreport(CCmdUI *pCmdUI);
	afx_msg LONG OnFindReplace(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnSetListing(WPARAM wParam, LPARAM lParam);
	void OnMouseMoveHeightgrid(short Button, short Shift, long x, long y);
	void OnMouseDownHeightgrid(short Button, short Shift, long x, long y);
	afx_msg void OnSetFocus(CWnd* pOldWnd);
	afx_msg void OnViewProperties();
	afx_msg void OnUpdateViewProperties(CCmdUI* pCmdUI);
	DECLARE_MESSAGE_MAP()

	DECLARE_EVENTSINK_MAP()
	//}}AFX_MSG
private:
	LPCTSTR m_lpszFindWhat;
	LPCTSTR m_lpszReplaceWith;
    CFindReplaceDialog* m_Find;
    CFindReplaceDialog* m_FindReplace;
    BOOL m_bFindDialogOnly;
    long m_rowFind, m_colFind;
	void InitGrid();

	CLevelFrame *m_pChild;

	CMenu m_menuPopup;
	CTopoGraphicxGISApp* m_pApp;
	CMainFrame* m_pWnd;
	void ListTabing();
	CWordArray m_wList;
	CWordArray m_ColSel;
	CWordArray m_RowSel;	
	int ExtractList();
	CListTabs* m_pListTabs;
	CCellState* m_pCellState;
	void RemoveLevelObject();
	void GetCellStates();
	void SetCellStates();
	int m_StartRow;
	CStdioFile* m_FileBlock;
	BOOL m_bNormal;
	BOOL m_bPredictive;
	int m_StatusTextIndex;
	int m_nParts;
	long m_pRow;
	CArray<double,double> m_statusData;
	CString	m_StaticTitle;
	CString m_ttText;
	LPCTSTR GetPrompt();
	CToolTipCtrl m_ToolTips;

	void Summing();
	double m_dSumCs;
	double m_dSumRLs;
	double m_dSumRises;
	double m_dSumfs;
	double m_dSumis;
	double m_dSumFalls;
	double m_dSumbs;
	double m_cRL;
	double m_iRL;
	double RedLevel(BOOL is = TRUE);
	double m_colheight;
	double Rise(BOOL is = TRUE);
	double m_bs;
	double m_is;
	double m_fs;
	double m_rise;
	double m_RL;
	CLevelDoc* m_pDoc;
	CString m_textString;
	void SetTableColWidths();
	CTabularProcess m_TP;
	CString m_GridText;
	BOOL m_bRandF;
	BOOL m_bCollimation;
	LEVELTYPES m_levelType;
	int m_nPointCount;
	int m_nLevelsCount;
	int m_nCurrentLevel;
	int m_pIndex;
	CLevelsObj* m_pLevelObj;// levels object instance
	void ViewProperties(DWORD aggregate);
	void UpdateLevels();// update object values
	void SetValues();// retreive values from fees object
	void ClipRow(long rowstart, long rowend);
// PRINTING PROCESS
	int m_PrintingStart;
	BOOL m_ColsToPrint[12];// printing columns
	CFont* m_oldfont;
	int m_cxChar, m_cxCaps, m_cyChar;
	void GetDocExtent(CDC* pDC);
	int WIDTH;
	int HEIGHT;
	int m_PageWidth;
	int m_PageHeight;
	int m_NumRows;
	int m_NumCols;
public:
	afx_msg void OnProcessGrowexternaltable();
	afx_msg void OnUpdateProcessGrowexternaltable(CCmdUI *pCmdUI);
	afx_msg void OnKillFocus(CWnd* pNewWnd);
};

/////////////////////////////////////////////////////////////////////////////
#ifndef _DEBUG  // debug version in CListViews.cpp
inline CLevelDoc* CLevelView::GetDocument()
   { return (CLevelDoc*)m_pDocument; }
#endif
//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_LEVELVIEW_H__C59F221C_6CA1_4096_8132_A79858C5AA90__INCLUDED_)
