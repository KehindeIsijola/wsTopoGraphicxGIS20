// <body of your header file>
#if !defined(AFX_INPUTBOX_H__5C706EE7_72F3_11D6_808A_FA3F68E80C78__INCLUDED_)
#define AFX_INPUTBOX_H__5C706EE7_72F3_11D6_808A_FA3F68E80C78__INCLUDED_
#include "stdafx.h"
#define IDD_INPUT                       142


#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
/////////////////////////////////////////////////////////////////////////////
// CInputBox dialog
// A.H
#ifdef TPMS_IMPL
   #define CLASS_DECL_TPMS __declspec(dllexport)
#else
   #define CLASS_DECL_TPMS __declspec(dllimport)
#endif

class  CLASS_DECL_TPMS CInputBox : public CDialog
{
// Construction
public:
	void GetInput(CString& prompts, UINT msgIndex, UINT rmsg2, CWnd* pfroWnd);
	void SetPrompt(CString& prompts, UINT rmsg, UINT rmsg2, CWnd* pfroWnd = NULL );
	CStringArray m_Responses;
	BOOL m_bOpenCombo;
	BOOL m_bOpenDTP;
	LOGFONT m_logfont;
	COLORREF m_textcolor;
	CInputBox(CWnd* pParent = NULL);   // standard constructor
	CMonthCalCtrl* m_pCMCC;
	CString m_Prompts;
	CString m_DefaultEntry;

// Dialog Data
	//{{AFX_DATA(CInputBox)
	enum { IDD = IDD_INPUT };
	CDateTimeCtrl	m_DtInputCtrl;
	CComboBox	m_CtrlInputItem;
	CEdit	m_InputTextCtrl;
	CTime	m_DtInputValue;
	CString m_InputText;// to return the input text
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CInputBox)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual void PostNcDestroy();
	//}}AFX_VIRTUAL

// Implementation
protected:
	
	// Generated message map functions
	//{{AFX_MSG(CInputBox)
	virtual BOOL OnInitDialog();
	afx_msg void OnCloseupDatetimepickerInput(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnSetfocusEditInput();
	afx_msg void OnChangeEditInput();
	afx_msg void OnUserstringDatetimepickerInput(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDatetimechangeDatetimepickerInput(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnSelchangeComboInput();
	afx_msg void OnEditupdateComboInput();
	afx_msg void OnFormatFont();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg BOOL OnHelpInfo(HELPINFO* pHelpInfo);
	afx_msg void OnSetfocusDatetimepickerInput(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnButtonHelp();
	afx_msg void OnKillFocus(CWnd* pNewWnd);
	afx_msg void OnCancelMode();
	afx_msg void OnClickedOk();
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
	afx_msg void OnRadioUc();
	afx_msg void OnRadioNc();
	afx_msg void OnRadioLc();
	afx_msg void OnUpdateEditInput();
	//}}AFX_MSG
	afx_msg LRESULT OnSetResponse(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnPurge(WPARAM wParam, LPARAM lParam);
	DECLARE_MESSAGE_MAP()
private:
	int m_currentIndex;
	CString m_strItem;
	int m_ItemIndex;
//	int GetItemCount(CString s);
	CString GetCurrentText();
	int m_nSize;
	BOOL m_b1stItem;
	int m_linelength;
	UINT m_RMsg;
	UINT m_RMsg2;
	UINT m_fromControl;
	CWnd* m_pfroWnd;
	void GetPrompt();
	int m_pIndex;
	int m_nPrompts;
	CPoint m_pCaret;
	CString m_InputPrompt;// prompt
	void combochange();
	void timechange();
public:
	afx_msg void OnConversionGraphic();
	afx_msg void OnNMThemeChangedEditInput(NMHDR *pNMHDR, LRESULT *pResult);
};
#endif // !defined(AFX_INPUTBOX_H__5C706EE7_72F3_11D6_808A_FA3F68E80C78__INCLUDED_)

