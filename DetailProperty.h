#if !defined(AFX_DETAILPROPERTY_H__392C2E23_24C1_4639_A26E_5D41621A4D71__INCLUDED_)
#define AFX_DETAILPROPERTY_H__392C2E23_24C1_4639_A26E_5D41621A4D71__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DetailProperty.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CDetailProperty dialog

class CDetailProperty : public CDialog
{
// Construction
public:
	int GetDetailNo();
	void SetPrompt(CString& str);
	CString GetType();
	CDetailProperty(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CDetailProperty)
	enum { IDD = IDD_DLG_DENSITY };
	CStatic	m_StaticDensityCtrl;
	CString	m_StaticDensity;
	int		m_AreaValue;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDetailProperty)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CDetailProperty)
	afx_msg void OnCheckMedium();
	afx_msg void OnCheckLow();
	afx_msg void OnCheckHigh();
	afx_msg void OnChangeEditArea();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
private:
	int m_DetailNo;
	CString m_DetailType;
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DETAILPROPERTY_H__392C2E23_24C1_4639_A26E_5D41621A4D71__INCLUDED_)
