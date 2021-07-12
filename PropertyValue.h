#if !defined(AFX_PROPERTYVALUE_H__AA61BEAA_A5AE_46E5_928E_9639895A22E9__INCLUDED_)
#define AFX_PROPERTYVALUE_H__AA61BEAA_A5AE_46E5_928E_9639895A22E9__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// PropertyValue.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CPropertyValue dialog

class CPropertyValue : public CDialog
{
// Construction
public:
	double GetValue();
	CPropertyValue(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CPropertyValue)
	enum { IDD = IDD_DLG_VALUE };
	CEdit	m_PropValueCtrl;
private:
	UINT	m_PropValue;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CPropertyValue)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CPropertyValue)
	afx_msg void OnChangeEditPropvalue();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_PROPERTYVALUE_H__AA61BEAA_A5AE_46E5_928E_9639895A22E9__INCLUDED_)
