#if !defined(AFX_PRINTINGCOLUMNS_H__A3F00498_2B03_4AE4_80B0_A611CF988EBA__INCLUDED_)
#define AFX_PRINTINGCOLUMNS_H__A3F00498_2B03_4AE4_80B0_A611CF988EBA__INCLUDED_

#include "Afxtempl.h"
#include "HeaderFooterSelectors.h"	// Added by ClassView
#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// PrintingColumns.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CPrintingColumns dialog

#ifdef TPMS_IMPL
   #define CLASS_DECL_TPMS   __declspec(dllexport)
#else
   #define CLASS_DECL_TPMS   __declspec(dllimport)
#endif

class  CLASS_DECL_TPMS  CPrintingColumns : public CDialog
{
// Construction
public:
	CPrintingColumns(CStringArray& Caption, CWordArray& ColSel, CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CPrintingColumns)
	enum { IDD = IDD_DIALOG_COLSTOPRINT };
	CStatic	m_StaTop;
	CButton	m_StaPrintingFormatCtrl;
	CStatic	m_StaNchars;
	CStatic	m_StaLeft;
	CStatic	m_StaGap;
	CEdit	m_EditLeftCtrl;
	CEdit	m_EditGapCtrl;
	CEdit	m_EditRowsPerPageCtrl;
	CStatic	m_StaRowsPerPage;
	CString	m_RowsPerPage;
	int		m_EditGap;
	int		m_EditLeft;
	int		m_EditTop;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CPrintingColumns)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
public:
	CArray<BOOL, BOOL> m_colsels;
	static int RowsPerPage;
	static int StartRow;
	static int RowsToPrint;
	static int Gap;
	static int Left;
	static int Top;
protected:

	// Generated message map functions
	//{{AFX_MSG(CPrintingColumns)
	virtual BOOL OnInitDialog();
	afx_msg void OnContextMenu(CWnd* pWnd, CPoint point);
	afx_msg BOOL OnHelpInfo(HELPINFO* pHelpInfo);
	afx_msg void OnChangeEditRpp();
	afx_msg void OnChangeEditGap();
	afx_msg void OnChangeEditLeft();
	afx_msg void OnChangeEditTop();
	afx_msg void OnButtonPhelp();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
	afx_msg void OnButtonClicked( UINT nID );
private:
	CStringArray m_Captions;
	int m_nCols;
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_PRINTINGCOLUMNS_H__A3F00498_2B03_4AE4_80B0_A611CF988EBA__INCLUDED_)
