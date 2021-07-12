#if !defined(AFX_CONTROLPROPERTY_H__FBF05795_7D3A_445D_AC55_1D4123234366__INCLUDED_)
#define AFX_CONTROLPROPERTY_H__FBF05795_7D3A_445D_AC55_1D4123234366__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// ControlProperty.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CControlProperty dialog

class CControlProperty : public CDialog
{
// Construction
public:
	int GetControlTypeNo();
	int GetControlOrderNo();
	void SetPrompt(CString& str);
	CString GetType();
	CString GetOrder();
	CControlProperty(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CControlProperty)
	enum { IDD = IDD_DIALOG_CONTROLPROP };
	CEdit	m_ControlDistanceCtrl;
	CStatic	m_StaticLengthCtrl;
	int		m_ControlDistance;
	CString	m_StaticLength;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CControlProperty)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CControlProperty)
	afx_msg void OnCheckFirstoder();
	afx_msg void OnCheckHorizontal();
	afx_msg void OnCheckHorver();
	afx_msg void OnCheckSecond();
	afx_msg void OnCheckThird();
	afx_msg void OnCheckVertical();
	afx_msg void OnChangeEditControlDist();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
private:
	int m_ControlTypeNo;
	int m_ControlOrderNo;
	CString m_ControlOrder;
	CString m_ControlType;
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_CONTROLPROPERTY_H__FBF05795_7D3A_445D_AC55_1D4123234366__INCLUDED_)
