#if !defined(AFX_MOVETABLEITEMS_H__47C31162_EB83_4587_B668_E6070F3C9DBF__INCLUDED_)
#define AFX_MOVETABLEITEMS_H__47C31162_EB83_4587_B668_E6070F3C9DBF__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// MoveTableItems.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CMoveTableItems dialog

#ifdef TPMS_IMPL
   #define CLASS_DECL_TPMS __declspec(dllexport)
#else
   #define CLASS_DECL_TPMS __declspec(dllimport)
#endif

class  CLASS_DECL_TPMS  CMoveTableItems : public CDialog
{
// Construction
public:
	CMoveTableItems(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CMoveTableItems)
	enum { IDD = IDD_DIALOG_MOVE };
	CStatic	m_staERow;
	CEdit	m_RowEndCtrl;
	CStatic	m_staTRow;
	CStatic	m_staFRow;
	CEdit	m_RowToCtrl;
	CEdit	m_RowFroCtrl;
	long	m_RowFro;
	long	m_RowEnd;
	long	m_MoveRowTo;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CMoveTableItems)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CMoveTableItems)
	virtual BOOL OnInitDialog();
	afx_msg void OnButtonHelp();
	afx_msg void OnChangeEditRowEnd();
	afx_msg void OnChangeEditRowFro();
	afx_msg void OnChangeEditRowTo();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_MOVETABLEITEMS_H__47C31162_EB83_4587_B668_E6070F3C9DBF__INCLUDED_)
