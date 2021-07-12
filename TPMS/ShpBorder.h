#pragma once
#include "afxwin.h"
#include "afxcmn.h"

#ifdef TPMS_IMPL
   #define CLASS_DECL_TPMS   __declspec(dllexport)
#else
   #define CLASS_DECL_TPMS   __declspec(dllimport)
#endif


// CShpBorder dialog

class CLASS_DECL_TPMS CShpBorder : public CDialogEx
{
	DECLARE_DYNAMIC(CShpBorder)

public:
	CShpBorder(CWnd* pParent = NULL);   // standard constructor
	virtual ~CShpBorder();

// Dialog Data
	enum { IDD = IDD_DLG_BORDERGAP };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnEnChangeEditTop();
	afx_msg void OnEnChangeEditBottom();
	afx_msg void OnEnChangeEditRight();
	afx_msg void OnEnChangeEditLeft();
	CEdit m_CtrlTop;
	CEdit m_CtrlBottom;
	CEdit m_CtrlRight;
	CEdit m_CtrlLeft;
	CButton m_CtrlSetBorder;
	CSpinButtonCtrl m_spinTop;
	CSpinButtonCtrl m_spinBottom;
	CSpinButtonCtrl m_spinRight;
	CSpinButtonCtrl m_spinLeft;
	virtual BOOL OnInitDialog();
	double m_tGap;
	double m_bGap;
	double m_lGap;
	double m_rGap;
	bool m_SetBorder;
	afx_msg void OnBnClickedCheck1();
};
