#if !defined(AFX_BLOCKPLOT_H__36C5E857_0365_456A_BF90_7B3169AD7C3D__INCLUDED_)
#define AFX_BLOCKPLOT_H__36C5E857_0365_456A_BF90_7B3169AD7C3D__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// BlockPlot.h : header file
//

#ifdef TPMS_IMPL
   #define CLASS_DECL_TPMS   __declspec(dllexport)
#else
   #define CLASS_DECL_TPMS   __declspec(dllimport)
#endif


/////////////////////////////////////////////////////////////////////////////
// CBlockPlot dialog

class CLASS_DECL_TPMS CBlockPlot : public CDialog
{
// Construction
public:
	CBlockPlot(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CBlockPlot)
	enum { IDD = IDD_DIALOG_BP };
	CStatic	m_StaPlotCtrl;
	CStatic	m_StaBlockCtrl;
	CEdit	m_EditPlotCtrl;
	CEdit	m_EditBlockCtrl;
	CString	m_EditBlock;
	CString	m_EdliPlot;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CBlockPlot)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CBlockPlot)
	afx_msg void OnChangeEditBlock();
	afx_msg void OnChangeEditPlot();
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_BLOCKPLOT_H__36C5E857_0365_456A_BF90_7B3169AD7C3D__INCLUDED_)
