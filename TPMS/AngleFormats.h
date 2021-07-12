#pragma once
#include "afxwin.h"

#ifdef TPMS_IMPL
   #define CLASS_DECL_TPMS   __declspec(dllexport)
#else
   #define CLASS_DECL_TPMS   __declspec(dllimport)
#endif

// CAngleFormats dialog

class CLASS_DECL_TPMS CAngleFormats : public CPropertyPage
{
	DECLARE_DYNCREATE(CAngleFormats)

public:
	CAngleFormats();
	virtual ~CAngleFormats();

// Dialog Data
	enum { IDD = IDD_PROPPAGE_AO };
//	CComboBox m_comboBox;
protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
public:
	// angle (grad) format string 
	CString GFORMAT(int dp) {
			CString s;
			s.Format(_T("%s%d%s%d%s"), _T("%"), 12+ dp, _T("."), dp, _T("fg"));
			s.Trim();
			return s;
			};
	CString RFORMAT(int dp) {
			CString s;
			s.Format(_T("%s%d%s%d%s"), _T("%"), 12+ dp, _T("."), dp, _T("fr"));
			s.Trim();
			return s;
			};
	CString DFORMAT(int dp) {
			CString s;
			s.Format(_T("%s%d%s%d%s"), _T("%"), 12+ dp, _T("."), dp, _T("f°"));
			s.Trim();
			return s;
			};
	CString m_angFormat;
	CString m_Format;
	CStringArray m_strFormats;
	CStatic m_ExplanationCtrl;
	CComboBox m_ComboBox;
	afx_msg void OnEnChangeEditdd();
	afx_msg void OnEnChangeEditrad();
	afx_msg void OnEnChangeEditgrad();
	CEdit m_dpddEditCtrl;
	CEdit m_radEditCtrl;
	CEdit m_gradEditCtrl;
	int m_dmsdp;
	int m_dddp;
	int m_raddp;
	int m_graddp;
	int m_dp;
	afx_msg void OnBnClickedRadiodms();
	afx_msg void OnBnClickedRadiodd();
	afx_msg void OnBnClickedRadiorad();
	afx_msg void OnBnClickedRadiograd();
	afx_msg void OnCbnSelchangeComboDms();
	afx_msg void OnCbnDblclkComboDms();
	afx_msg void OnBnClickedButtonHelp();
	afx_msg void OnEnChangeEditformat();
	CEdit m_FormatStrCtrl;
	int m_dms;
	int m_dd;
	int m_radian;
	int m_grad;
	int m_AngleType;
	CButton m_dmsCtrl;
	CButton m_ddCtrl;
	CButton m_radianCtrl;
	CButton m_gradCtrl;
};
