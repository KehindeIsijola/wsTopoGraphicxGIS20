#if !defined(AFX_ALINEADJUST_H__81D1933B_D7D1_477F_9D66_ED8C8A48D575__INCLUDED_)
#define AFX_ALINEADJUST_H__81D1933B_D7D1_477F_9D66_ED8C8A48D575__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// AlineAdjust.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CAlineAdjust dialog

class CAlineAdjust : public CDialog
{
// Construction
public:
	void SetText(CString);
	CAlineAdjust(/*CStringArray& strArray, */CWnd* pParent = NULL);   // standard constructor

	BOOL	m_Distribute;
// Dialog Data
	//{{AFX_DATA(CAlineAdjust)
	enum { IDD = IDD_DLG_ALIGNMENT };
	CButton	m_AmCtrl;
	CStatic	m_MisclosureCtrl;
	CString	m_Misclosure;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CAlineAdjust)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
	protected:

	// Generated message map functions
	//{{AFX_MSG(CAlineAdjust)
	afx_msg void OnRadioDistribute();
	afx_msg void OnRadioLastleg();
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnUpdateProcessGrowexternaltable(CCmdUI *pCmdUI);
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_ALINEADJUST_H__81D1933B_D7D1_477F_9D66_ED8C8A48D575__INCLUDED_)
