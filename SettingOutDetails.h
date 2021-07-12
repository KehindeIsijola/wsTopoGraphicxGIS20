#if !defined(AFX_SETTINGOUTDETAILS_H__2609222D_B7F1_49CD_8D20_565602D0676B__INCLUDED_)
#define AFX_SETTINGOUTDETAILS_H__2609222D_B7F1_49CD_8D20_565602D0676B__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// SettingOutDetails.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CSettingOutDetails dialog

class CSettingOutDetails : public CDialog
{
// Construction
public:
	int GetTypeNo();
	CString GetType();
	double GetLength();
	void SetPrompt(CString& str);
	CSettingOutDetails(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CSettingOutDetails)
	enum { IDD = IDD_DIALOG_SETOUT };
	CStatic	m_SettingOutPromptCtrl;
	CEdit	m_SettingOutLengthCtrl;
	int		m_SettingOutLength;
	CString	m_SettingOutPrompt;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CSettingOutDetails)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CSettingOutDetails)
	afx_msg void OnChangeEditSettingout();
	afx_msg void OnCheckCentre();
	afx_msg void OnCheckCurve();
	afx_msg void OnCheckLprofiling();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
private:
	int m_SettingOutTypeNo;
	CString m_SettingOutType;
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_SETTINGOUTDETAILS_H__2609222D_B7F1_49CD_8D20_565602D0676B__INCLUDED_)
