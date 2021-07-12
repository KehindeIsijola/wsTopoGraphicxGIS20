#if !defined(AFX_LOOPPROPERTY_H__27B1D0D1_499A_4F6B_A7D4_C0BA87BE6C06__INCLUDED_)
#define AFX_LOOPPROPERTY_H__27B1D0D1_499A_4F6B_A7D4_C0BA87BE6C06__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// LoopProperty.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CLoopProperty dialog

class CLoopProperty : public CDialog
{
// Construction
public:
	void UpdateCtrl();
	CLoopProperty(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CLoopProperty)
	enum { IDD = IDD_DIALOG_TRAV };
	CEdit	m_xErrorCtrl;
	CEdit	m_yErrorCtrl;
	CEdit	m_SPTwoCtrl;
	CEdit	m_SPOneCtrl;
	CEdit	m_nStationsCtrl;
	CEdit	m_LinearErrorCtrl;
	CEdit	m_nLoopCtrl;
	CEdit	m_CurrentLoopCtrl;
	CEdit	m_BlockStringCtrl;
	CEdit	m_CPTwoCtrl;
	CEdit	m_CPOneCtrl;
	CEdit	m_AzimErrorCtrl;
	CEdit	m_AzimEPSCtrl;
	CString		m_AzimEPS;
	CString 	m_AzimError;
	CString	m_CPOne;
	CString	m_CPTwo;
	CString	m_BlockString;
	int		m_CurrentLoop;
	int		m_nLoop;
	int		m_LinearError;
	int		m_nStations;
	CString	m_SPOne;
	CString	m_SPTwo;
	CString	m_xError;
	CString	m_yError;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CLoopProperty)
	public:
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual void PostNcDestroy();
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CLoopProperty)
	afx_msg void OnContextHelp();
	afx_msg void OnUpdateEditCloop();
	afx_msg void OnUpdateEditBlockstring();
	afx_msg void OnUpdateClosingPoint2();
	afx_msg void OnUpdateClosingPoint1();
	afx_msg void OnUpdateAzimuthError();
	afx_msg void OnUpdateAzierrorPs();
	afx_msg void OnUpdateEditLoop();
	afx_msg void OnUpdateLinearError();
	afx_msg void OnUpdateNumberStations();
	afx_msg void OnUpdateStartingPoint1();
	afx_msg void OnUpdateStartingPoint2();
	afx_msg void OnUpdateXerror();
	afx_msg void OnUpdateYerror();
	afx_msg BOOL OnHelpInfo(HELPINFO* pHelpInfo);
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	virtual BOOL OnInitDialog();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnButtonTp();
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
	afx_msg void OnCancelMode();
	virtual void OnOK();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
private:
	CToolTipCtrl m_ToolTips;
	CWnd* m_pParent;
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_LOOPPROPERTY_H__27B1D0D1_499A_4F6B_A7D4_C0BA87BE6C06__INCLUDED_)
