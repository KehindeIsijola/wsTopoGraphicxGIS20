#if !defined(AFX_FEESVIEW_H__E6F4EBF3_4B5F_4DBF_8C2B_83E30D8B0DD1__INCLUDED_)
#define AFX_FEESVIEW_H__E6F4EBF3_4B5F_4DBF_8C2B_83E30D8B0DD1__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// FeesView.h : header file
//
// Added by ClassView
#include "TpSymbols.h"
#include "tpms\msflexgrid.h"
#include "tpms\TabularProcess.h"
#include "tpms\ListTabs.h"
#include "tpms\CellState.h"
#include "TopoGraphicxGIS.h"
#include "MainFrm.h"
/////////////////////////////////////////////////////////////////////////////
// CFeesView form view

#ifndef __AFXEXT_H__
#include <afxext.h>
#endif
#include "ConsultancyComponents.h"	// Added by ClassView
#include "DFCComponents.h"	// Added by ClassView
#include "ProjectComponents.h"	// Added by ClassView
#include "ProjectPersonnels.h"	// Added by ClassView


class CFeesView : public CFormView
{
protected:
	CFeesView();           // protected constructor used by dynamic creation
	DECLARE_DYNCREATE(CFeesView)
	BOOL m_bRedundant;
// Form Data
public:
	//{{AFX_DATA(CFees)
	enum { IDD = IDD_FEES_FORM };
	CStatic m_StaticTitleCtrl;
	CString m_StaticFeeTitle;
	CMSFlexGrid m_fees;
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA

// Attributes
public:
	CFeesDoc* GetDocument();

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CFeesView)
	public:
	virtual void OnInitialUpdate();
	virtual void OnPrepareDC(CDC* pDC, CPrintInfo* pInfo = NULL);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual void OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo);
	virtual BOOL OnPreparePrinting(CPrintInfo* pInfo);
	virtual void OnPrint(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnEndPrinting(CDC* pDC, CPrintInfo* pInfo);
	//}}AFX_VIRTUAL

// Implementation
protected:
	virtual ~CFeesView();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

	// Generated message map functions
	//{{AFX_MSG(CFeesView)
	afx_msg void OnKeyPressFeesgrid(short FAR* KeyAscii);
	afx_msg void OnEnterCellFeesgrid();
	afx_msg void OnLeaveCellFeesgrid();
	afx_msg void OnFeesSummary();
	afx_msg void OnFeesConsultancy();
	afx_msg void OnFeesDfc();
	afx_msg void OnFeesDfcbypc();
	afx_msg void OnUpdateFeesDfc(CCmdUI* pCmdUI);
	afx_msg void OnUpdateFeesConsultancy(CCmdUI* pCmdUI);
	afx_msg void OnUpdateFeesDfcbypc(CCmdUI* pCmdUI);
	afx_msg void OnUpdateFeesSummary(CCmdUI* pCmdUI);
	afx_msg void OnFeesManmonthrates();
	afx_msg void OnUpdateFeesManmonthrates(CCmdUI* pCmdUI);
	afx_msg void OnDblClickFeesgrid();
	afx_msg void OnEditAddrow();
	afx_msg void OnEditClears();
	afx_msg void OnEditInsertrow();
	afx_msg void OnEditNext();
	afx_msg void OnEditPrevious();
	afx_msg void OnEditRedrow();
	afx_msg void OnEditFind();
	afx_msg void OnUpdateEditFind(CCmdUI* pCmdUI);
	afx_msg void OnEditFindAndReplace();
	afx_msg void OnUpdateEditFindAndReplace(CCmdUI* pCmdUI);
	afx_msg void OnToolsCalculator();
	afx_msg void OnSettingsDatainputmodeNormal();
	afx_msg void OnSettingsDatainputmodePredictive();
	afx_msg void OnSettingsDisplaytablecolumn();
	afx_msg void OnSettingsFontAnnotations();
	afx_msg void OnSettingsFontFormentries();
	afx_msg void OnSettingsFontHeading();
	afx_msg void OnSettingsProjectDetails();
	afx_msg void OnSettingsSelectcolumns();
	afx_msg void OnEditNew();
	afx_msg void OnUpdateEditNew(CCmdUI* pCmdUI);
	afx_msg void OnUpdateEditNext(CCmdUI* pCmdUI);
	afx_msg void OnUpdateEditPrevious(CCmdUI* pCmdUI);
	afx_msg void OnUpdateEditRedrow(CCmdUI* pCmdUI);
	afx_msg void OnUpdateEditInsertrow(CCmdUI* pCmdUI);
	afx_msg void OnUpdateEditClears(CCmdUI* pCmdUI);
	afx_msg void OnMouseDownFeesgrid(short Button, short Shift, long x, long y);
	afx_msg void OnHelpFeeshelp();
	afx_msg void OnSettingsDocaccess();
	DECLARE_EVENTSINK_MAP()
	//}}AFX_MSG
	afx_msg void OnAddtoreport();
	afx_msg void OnUpdateAddtoreport(CCmdUI *pCmdUI);
	afx_msg LONG OnFindReplace(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnSetListing(WPARAM wParam, LPARAM lParam);
	afx_msg void OnSetFocus(CWnd* pOldWnd);
	afx_msg void OnUpdateFilePrint(CCmdUI *pCmdUI);
	DECLARE_MESSAGE_MAP()
private:
//	double oldValue;
	LPCTSTR m_lpszFindWhat;
	LPCTSTR m_lpszReplaceWith;
    CFindReplaceDialog* m_Find;
    CFindReplaceDialog* m_FindReplace;
    BOOL m_bFindDialogOnly;
    long m_rowFind, m_colFind;

	void ListTabing();
	CWordArray m_wList;
	CWordArray m_ColSel;
	CWordArray m_RowSel;	
	CMainFrame* m_pWnd;
	CTopoGraphicxGISApp* m_pApp;
	BOOL ExtractList();
	CListTabs* m_pListTabs;
	void InitialiseFees();
	void RemoveFeesObject();
	void SetCellStates();
	void GetCellStates();
	CCellState* m_pCellState;
	CMenu m_menuPopup;
	double SumRow(long col = 1, long startrow = 1, long endrow = 1);
	double m_TotalFees;
	double CalculateFee();
	long m_pRow;
	double m_value;
	double m_pvalue;
	CProjectPersonnels m_pp;
	CProjectComponents m_pc;
	CDFCComponents m_dfc;
	CConsultancyComponents m_consultancy;
	CFeesDoc* m_pDoc;
	CString m_textString;
	void SetTableColWidths();
	CTabularProcess m_TP;
	CString m_GridText;
	BOOL m_bSummary;
	BOOL m_bDfcbyPC;
	BOOL m_bDfc;
	BOOL m_bConsultancy;
	BOOL m_bRates;
	FEESTYPES m_FeesType;
	void InitGrid();
	int m_nPointCount;
	int m_nFeesCount;
	int m_nCurrentFees;
	CFeesObj* m_pFeesObj;// fees object instance
	void UpdateFees();// update object values
	void SetValues();// retreive values from fees object
	void ClipRow(long rowstart, long rowend);
// PRINTING PROCESS
	BOOL m_ColsToPrint[12];// printing columns
	int m_PrintingStart;
	CFont* m_oldfont;
	int m_cxChar, m_cxCaps, m_cyChar;
	void GetDocExtent(CDC* pDC);
	int m_StartRow;
	int WIDTH;
	int HEIGHT;
	int m_PageWidth;
	int m_PageHeight;
	int m_NumRows;
	int m_NumCols;
};

/////////////////////////////////////////////////////////////////////////////
#ifndef _DEBUG  // debug version in CListViews.cpp
inline CFeesDoc* CFeesView::GetDocument()
   { return (CFeesDoc*)m_pDocument; }
#endif

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_FEESVIEW_H__E6F4EBF3_4B5F_4DBF_8C2B_83E30D8B0DD1__INCLUDED_)
