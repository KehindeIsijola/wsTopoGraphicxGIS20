#if !defined(AFX_HFSTRING_H__528ECB84_00A4_415F_820D_3BD5013F988B__INCLUDED_)
#define AFX_HFSTRING_H__528ECB84_00A4_415F_820D_3BD5013F988B__INCLUDED_
#include "HeaderFooterSelectors.h"	// Added by ClassView
#include "afxcmn.h"

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// HFString.h : header file
//
#ifdef TPMS_IMPL
   #define CLASS_DECL_TPMS   __declspec(dllexport)
#else
   #define CLASS_DECL_TPMS   __declspec(dllimport)
#endif

/////////////////////////////////////////////////////////////////////////////
// CHFString dialog

class CLASS_DECL_TPMS CHFString : public CDialog
{
// Construction
public:
	void SetHFItems(CStringArray& strHFItems);
	BOOL m_bHeader;
	CStringArray m_strHFItems;
	CHFString(CWnd* pParent = NULL);   // standard constructor
	virtual ~CHFString();
//	CWordArray m_HFItem;

// Dialog Data
	//{{AFX_DATA(CHFString)
	enum { IDD = IDD_DIALOG_HEADER };
	CEdit	m_EditLiCtrl;
	CButton	m_StaHFCtrl;
	CButton	m_StaSListCtrl;
	CEdit	m_EditHFCtrl;
	CButton	m_HFBtnCtrl;
	CStatic	m_staPreviewCtrl;
	CSpinButtonCtrl	m_HFSpinCtrl;
	CEdit	m_strPreviewCtrl;
	CString	m_strPreview;
	CString	m_staPreview;
	CString	m_keyEntry;
	int		m_EditHF;
	int		m_EditLi;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CHFString)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CHFString)
	afx_msg void OnChangeEditPreview();
	afx_msg void OnButtonHf();
	afx_msg void OnChangeEditHf();
	virtual BOOL OnInitDialog();
	afx_msg void OnChangeEditLi();
	afx_msg void OnButtonDel();
	afx_msg void OnButtonDelall();
	afx_msg void OnButtonHelp();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
private:
	CHeaderFooterSelectors m_hf;
public:
	CListCtrl m_HListCtrl;
	CListCtrl m_FListCtrl;
	afx_msg void OnLvnKeydownListHf2(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnLvnKeydownListHf(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnNMHoverListHf2(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnNMHoverListHf(NMHDR *pNMHDR, LRESULT *pResult);
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_HFSTRING_H__528ECB84_00A4_415F_820D_3BD5013F988B__INCLUDED_)
