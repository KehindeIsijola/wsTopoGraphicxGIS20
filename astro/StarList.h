#if !defined(AFX_STARLIST_H__8A5B8610_754C_463C_8835_C8A8D90FFE7E__INCLUDED_)
#define AFX_STARLIST_H__8A5B8610_754C_463C_8835_C8A8D90FFE7E__INCLUDED_
#include "Resource.h"

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// StarList.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CStarList dialog

class CStarList : public CDialog
{
// Construction
public:
	CStarList(CWnd* pParent = NULL);   // standard constructor
	static CStringArray m_Stars;

// Dialog Data
	//{{AFX_DATA(CStarList)
	enum { IDD = IDD_DLG_STARLIST };
	CComboBox	m_StarListCtrl;
	CString	m_StarList;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CStarList)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CStarList)
	afx_msg void OnSelchangeComboStarlist();
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
private:
	int m_nStars;
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_STARLIST_H__8A5B8610_754C_463C_8835_C8A8D90FFE7E__INCLUDED_)
