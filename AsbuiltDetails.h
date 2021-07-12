#if !defined(AFX_ASBUILTDETAILS_H__21321856_029E_4B9B_9861_81A29AF3A451__INCLUDED_)
#define AFX_ASBUILTDETAILS_H__21321856_029E_4B9B_9861_81A29AF3A451__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// AsbuiltDetails.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CAsbuiltDetails dialog

class CAsbuiltDetails : public CDialog
{
// Construction
public:
	int GetNo();
	CString GetType();
	CAsbuiltDetails(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CAsbuiltDetails)
	enum { IDD = IDD_DLG_ASBUILT };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CAsbuiltDetails)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CAsbuiltDetails)
	afx_msg void OnCheckCline();
	afx_msg void OnCheckCsp();
	afx_msg void OnCheckLp();
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
private:
	int m_AsBuiltNo;
	CString m_AsBuiltType;
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_ASBUILTDETAILS_H__21321856_029E_4B9B_9861_81A29AF3A451__INCLUDED_)
