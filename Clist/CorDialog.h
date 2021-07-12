#pragma once
#include "afxwin.h"


// CCorDialog dialog

#ifdef CLIST_IMPL
   #define CLASS_DECL_CLIST   __declspec(dllexport)
#else
	#define CLASS_DECL_CLIST   __declspec(dllimport)
#endif

class  CLASS_DECL_CLIST CCorDialog : public CDialogEx
{
	DECLARE_DYNAMIC(CCorDialog)

public:
	CCorDialog(CWnd* pParent = NULL);   // standard constructor
	virtual ~CCorDialog();

// Dialog Data
	enum { IDD = IDD_TRANS_DLG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	CEdit m_cvNEditCtrl;
	CEdit m_cvEEditCtrl;
	CEdit m_nvNEditCtrl;
	CEdit m_nvEEditCtrl;
	CEdit m_dNEditCtrl;
	CEdit m_dEEditCtrl;
	CString m_cvNEdit;
	CString m_cvEEdit;
	CString m_nvNEdit;
	CString m_nvEEdit;
	double m_dNEdit;
	double m_dEEdit;
	afx_msg void OnEnChangeEdit5();
	afx_msg void OnEnChangeEdit6();
	afx_msg void OnEnChangeEdit7();
	afx_msg void OnEnChangeEdit8();
	afx_msg void OnEnChangeEdit9();
	afx_msg void OnEnChangeEdit10();
	CEdit m_PIDEditCtrl;
	CString m_PIDEdit;
	afx_msg void OnEnChangeEdit1();
};
