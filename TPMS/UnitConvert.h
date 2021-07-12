#pragma once
#include "afxcmn.h"
#include "afxcoll.h"
#include "afxwin.h"


// CUnitConvert dialog

#ifdef TPMS_IMPL
#define CLASS_DECL_TPMS   __declspec(dllexport)
#else
#define CLASS_DECL_TPMS   __declspec(dllimport)
#endif

class  CLASS_DECL_TPMS CUnitConvert : public CDialog
{
	DECLARE_DYNAMIC(CUnitConvert)

public:
	CUnitConvert(CWnd* pParent = NULL);   // standard constructor
	virtual ~CUnitConvert();

// Dialog Data
	enum { IDD = IDD_DLG_CONVERSION };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
	// list control variable
	CListCtrl m_listConversion;
	// To insert items into a list
	void InsertItems(CStringArray& Unit, CStringArray& Value);
	CStringArray m_Area;
	CStringArray m_Length;
	CStringArray m_Weight;
	CStringArray m_Volume;
	void Convert(CString& Type, CString& Unit, double Value);
	CStringArray m_Results;
	CString m_Unit;
	CString m_Type;
	CString m_Result;
	afx_msg void OnCbnSelchangeComboConvert();
	CComboBox m_TypeComboCtrl;
	CComboBox m_UnitComboCtrl;
	afx_msg void OnCbnSelchangeComboUnits();
	double m_Value;
	afx_msg void OnEnChangeEdit1();
	CEdit m_ValueCtrl;
	afx_msg void OnNMClickListConversion(NMHDR *pNMHDR, LRESULT *pResult);
};
