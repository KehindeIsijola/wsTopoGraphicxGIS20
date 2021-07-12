#pragma once
#include "afxwin.h"
#include "afxcmn.h"
#include "afxcoll.h"

#ifdef TPMS_IMPL
   #define CLASS_DECL_TPMS   __declspec(dllexport)
#else
	#define CLASS_DECL_TPMS   __declspec(dllimport)
#endif


// CXYZCollector dialog

class  CLASS_DECL_TPMS CXYZCollector : public CDialogEx
{
	DECLARE_DYNAMIC(CXYZCollector)

public:
	CXYZCollector(CPointArray& sa, CWnd* pParent = NULL);   // standard constructor
	virtual ~CXYZCollector();

// Dialog Data
	enum { IDD = IDD_DIALOG_XYZ };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	CListCtrl m_xyzCollector2;

	CWnd* m_pParent;
	afx_msg void OnLvnHotTrackListCoordinateSelector(NMHDR *pNMHDR, LRESULT *pResult);
public:
	void InsertOneItem(CStringArray& sa, bool bInsert=true);
	void AddOneItem(CStringArray& sa);
	int m_nSizeOfItems;
	int m_nSelected;
	CString m_Northing;
	CString m_Easting;
	CString m_PointId;
	CString m_Location;
	CString m_Height;
	CPointDataObj* m_po;

	void GetXYZ(int iItem, bool bFlag=true);
	afx_msg void OnLvnKeydownListCoordinateSelector(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnNMClickListCoordinateSelector(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnNMReturnListCoordinateSelector(NMHDR *pNMHDR, LRESULT *pResult);
	virtual BOOL OnInitDialog();
	CPointArray m_pa;
	CWordArray m_rows;
	CWordArray m_lns;
	CWordArray m_cmbData;
	afx_msg void OnLvnItemchangedListXyz2(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	virtual void OnOK();
	afx_msg void OnBnClickedBtnDelete();
	afx_msg void OnEnChangeEditX();
	afx_msg void OnEnChangeEditZ();
	afx_msg void OnEnChangeEditY();
	afx_msg void OnBnClickedOk2();
	CEdit m_XEditCtrl;
	CEdit m_YEditCtrl;
	CEdit m_ZEditCtrl;
	afx_msg void OnBnClickedOk4();
	afx_msg void OnEnChangeEditItno();
	CEdit m_ItemNoCtrl;
	CString m_ItemNo;
	afx_msg void OnBnClickedOk5();
	CComboBox m_cmbShapeType;
	afx_msg void OnBnClickedButton1();
	CEdit m_PIDEditCtrl;
	afx_msg void OnEnChangeEditPID();
	CEdit m_LocEditCtrl;
	afx_msg void OnEnChangeEditLocation();
};
