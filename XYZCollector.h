#pragma once
#include "afxwin.h"
#include "afxcmn.h"
#include "afxcoll.h"
using namespace System;
using namespace System::Runtime::InteropServices;



// CXYZCollector dialog

class CXYZCollector : public CDialogEx
{
	DECLARE_DYNAMIC(CXYZCollector)

public:
	CXYZCollector(CPointArray& sa, int UseList = 0,  CWnd* pParent = NULL);   // standard constructor
	virtual ~CXYZCollector();

// Dialog Data
	enum { IDD = IDD_DIALOG_XYZ };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	CListCtrl m_xyzCollector2;

	CWnd* m_pParent;
// map points collector (array of point object)
	CPointArray m_pa;
	int m_UseList;
//	CString GetItemText(HWND hWnd, int nItem, int nSubItem) const;
	void SetCel(HWND hWndl, CString value, int nRow, int nCol);
	long m_enumNumber;// will return Shapefile Type
	long GetenumNumber();
	CString GCStr(CString s1, CString s2, bool StringOnly = true);
	void SetViewMode(bool ViewOnly = true);
	bool m_viewOnly;
	int m_nItem, m_nSubItem;
public:
	void SetWindowTitle(CString strTitle);
//	int AddNamesFromEnum(gcroot<Type^> myenum, CComboBox& box);
	void InsertOneItem(CStringArray& sa, bool bInsert=true);
	int m_nSizeOfItems;
	int m_nSelected;
	CString m_Northing;
	CString m_Easting;
	CString m_PointId;
	CString m_Location;
	CString m_Height;
	CPointDataObj* m_po;

	void GetXYZ(int iItem, bool bFlag=true);
	afx_msg void OnNMClickListCoordinateSelector(NMHDR *pNMHDR, LRESULT *pResult);
	virtual BOOL OnInitDialog();
	CWordArray m_rows;
	CWordArray m_lns;
	CWordArray m_cmbData;
	afx_msg void OnLvnItemchangedListXyz2(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnOK();
	afx_msg void OnBnClickedBtnDelete();
	afx_msg void OnEnChangeEditX();
	afx_msg void OnEnChangeEditZ();
	afx_msg void OnEnChangeEditY();
	afx_msg void OnBnClickedUpdate();
	CEdit m_XEditCtrl;
	CEdit m_YEditCtrl;
	CEdit m_ZEditCtrl;
	CEdit m_PIDEditCtrl;
	CEdit m_LocEditCtrl;
	CEdit m_ItemNoCtrl;
	afx_msg void OnBnClickedUpdateAll();
	afx_msg void OnEnChangeEditItno();
	CString m_ItemNo;
	afx_msg void OnBnClickedChangeAll();
	CComboBox m_cmbShapeType;
	afx_msg void OnBnClickedAddRow();
	afx_msg void OnEnChangeEditPID();
	afx_msg void OnEnChangeEditData();
	afx_msg void OnEnChangeEditLocation();
	afx_msg void OnBnClickedButtonHelp();
	afx_msg void OnLvnBeginlabeleditListXyz2(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnLvnEndlabeleditListXyz2(NMHDR *pNMHDR, LRESULT *pResult);
	CEdit m_ExDataEditCtrl;
	CString m_Notes;
	afx_msg void OnBnClickedBtnSaveastext();
};
