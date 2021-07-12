#pragma once
#include "afxcmn.h"
#include "afxwin.h"
#include "afxdialogex.h"


// CAutoCadParms dialog

#ifdef TPMS_IMPL
   #define CLASS_DECL_TPMS   __declspec(dllexport)
#else
   #define CLASS_DECL_TPMS   __declspec(dllimport)
#endif

// CAngleFormats dialog

class CLASS_DECL_TPMS CAutoCadParms : public CDialogEx
{
	DECLARE_DYNAMIC(CAutoCadParms)

public:
	CAutoCadParms(CWnd* pParent = NULL);   // standard constructor
	virtual ~CAutoCadParms();

// Dialog Data
	enum { IDD = IDD_DLG_ACADPARAMS };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	CListCtrl m_AnoScalesListBox;
	CEdit m_DwgScaleEditCtrl;
	CEdit m_PlanNoEditCtrl;
	CEdit m_SurvNameEditCtrl;
	CEdit m_TitleEditCtrl;
	CEdit m_LocalityEditCtrl;
	CEdit m_LGAEditCtrl;
	CString m_PlanNo;
	CString m_SurName;
	CString m_TitleOfSurvey;
	CString m_Locality;
	CString m_LGA;
	float m_Scale;
	CString m_ScaleText;
	void InitParameters(float Scale = 500.);
	void SetParameters(float Scale = 500.);
	void InsertOneItem(CStringArray& sa);
	void SetOneItem(CString CurrentValue, int iItem, int iSubItem=1);
	float m_dbTextSize;
	float m_beaconIdTextSize;
	float m_coordTextSize;
	float m_PlanNoTextSize;
	float m_SurNameTextSize;
	float m_DateTextSize;
	float m_TitleTextSize;
	float m_TitleBuddyTextSize;
	float m_PointStyle;
	float m_OrientTextSize;
	float m_ScaleTextSize;
	float m_OrPlanItemsTextSize;
	float m_AreaListingTextSize;
	float m_AreaTextSize;
    float m_BlockPlotTextSize;
	float m_BorderGap;
	CEdit m_ValueEditCtrl;
	CEdit m_SprEditCtrl;
	CEdit m_DateEditCtrl;
	CEdit m_RefPlanEditCtrl;
	CEdit m_DesignationEditCtrl;
	CString m_RefPlanNo;
	CString m_Designation;
	CString m_DistanceUnit;
	CString m_Spr;// state, province or region
	CString m_DateOfSurvey;
	CString m_CurrentValue;
	CString m_CurrentValue2;
	int m_iSelected;
	afx_msg void OnEnUpdateEditValue();
	afx_msg void OnNMHoverListAnotscales(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnLvnItemchangedListAnotscales(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnLvnHotTrackListAnotscales(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnNMClickListAnotscales(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnBnClickedDxfhelp();
	afx_msg void OnEnChangeEditBorder();
	CEdit m_BorderEditCtrl;
	afx_msg void OnEnChangeEditRefPlan();
	afx_msg void OnEnChangeEditDesignate();
	afx_msg void OnEnChangeEditValue2();
	afx_msg void OnEnChangeEditPlanno();
	afx_msg void OnEnChangeEditSurvname();
	afx_msg void OnEnChangeEditTitle();
	afx_msg void OnEnChangeEditLocality();
	afx_msg void OnEnChangeEditLga();
	afx_msg void OnEnChangeEditSpr();
	afx_msg void OnEnChangeEditDate();
    CButton m_ShowAreaBtn;
    int m_iShowArea;
    bool m_ShowArea;
    afx_msg void OnBnClickedChkshowarea();
    afx_msg void OnEnChangeEditGridY();
    afx_msg void OnEnChangeEditGridX();
    CEdit m_EditGridX;
    CEdit m_EditGridY;
    float m_GridIntervalY;
    float m_GridIntervalX;
public:
    afx_msg void OnCbnSelchangeCombo2();
    afx_msg void OnCbnEditchangeCombo2();
    CComboBox m_ScaleComboCtrl;
    CComboBox m_UnitComboCtrl;
    afx_msg void OnCbnSelchangeCombo1();
    afx_msg void OnCbnEditchangeCombo1();
    };
