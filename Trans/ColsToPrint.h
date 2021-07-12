#if !defined(AFX_COLSTOPRINT_H__07365EBE_2D8D_41F5_B25E_E58544A2D101__INCLUDED_)
#define AFX_COLSTOPRINT_H__07365EBE_2D8D_41F5_B25E_E58544A2D101__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// ColsToPrint.h : header file
//
#ifdef TRANS_IMPL
   #define CLASS_DECL_TRAV __declspec(dllexport)
#else
   #define CLASS_DECL_TRAV __declspec(dllimport)
#endif
#include "resource.h"
/////////////////////////////////////////////////////////////////////////////
// CColsToPrint dialog

class CColsToPrint : public CDialog
{
// Construction
public:
	CColsToPrint(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CColsToPrint)
	enum { IDD = IDD_DIALOG_TRANSCOLSEL };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CColsToPrint)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
public:
	void SetCaption(int id, CString Caption);
	void SetCols(int numCols);
	BOOL m_colsels[12];
	int* m_header1;
	int* m_header2;
	int* m_footer1;
	int* m_footer2;
	int m_nheader1;
	int m_nheader2;
	int m_nfooter1;
	int m_nfooter2;

protected:

	// Generated message map functions
	//{{AFX_MSG(CColsToPrint)
	afx_msg void OnButtonFp1();
	afx_msg void OnButtonFtall();
	afx_msg void OnButtonHdall();
	afx_msg void OnButtonHp1();
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
	afx_msg void OnButtonClicked( UINT nID );
private:
	int m_numCols;
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_COLSTOPRINT_H__07365EBE_2D8D_41F5_B25E_E58544A2D101__INCLUDED_)
