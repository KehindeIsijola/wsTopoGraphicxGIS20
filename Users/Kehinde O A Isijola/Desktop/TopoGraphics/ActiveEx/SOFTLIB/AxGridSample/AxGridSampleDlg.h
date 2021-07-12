// AxGridSampleDlg.h : header file
//

#if !defined(AFX_AXGRIDSAMPLEDLG_H__2CC6C847_1D69_11D4_8CE6_ACFA9C000000__INCLUDED_)
#define AFX_AXGRIDSAMPLEDLG_H__2CC6C847_1D69_11D4_8CE6_ACFA9C000000__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

/////////////////////////////////////////////////////////////////////////////
// CAxGridSampleDlg dialog

class CAxGridSampleDlg : public CDialog
{
// Construction
public:
	CAxGridSampleDlg(CWnd* pParent = NULL);	// standard constructor

// Dialog Data
	//{{AFX_DATA(CAxGridSampleDlg)
	enum { IDD = IDD_AXGRIDSAMPLE_DIALOG };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA

	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CAxGridSampleDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	HICON m_hIcon;

	// Generated message map functions
	//{{AFX_MSG(CAxGridSampleDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_AXGRIDSAMPLEDLG_H__2CC6C847_1D69_11D4_8CE6_ACFA9C000000__INCLUDED_)
