#pragma once

#include "EditList.h"

// LayerAttribFields dialog

class CLayerAttribFields : public CDialogEx
{
	DECLARE_DYNAMIC(CLayerAttribFields)
	enum
	{
		eFieldName = 0,
		eFieldType,
		eWidth,
		ePrecision,
		eDefault
	};
protected:
	void InsertEmpty();
	void BuildList();

public:
	CLayerAttribFields(CWnd* pParent = nullptr);   // standard constructor
	virtual ~CLayerAttribFields();

// Dialog Data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DLG_LAYERATTRIB };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	void InsertItems();
	void SetCell(HWND hWnd1, CString value, int nRow, int nCol);
	void OnClickList(NMHDR* pNMHDR, LRESULT* pResult);
	CString GetItemText(HWND hWnd, int nItem, int nSubItem) const;
	afx_msg void OnAdd();
	afx_msg void OnItemchangedList(NMHDR* pNMHDR, LRESULT* pResult);

	int nItem, nSubItem, m_nSelected;
	CStringArray FieldTypes;

	afx_msg void OnEndlabeledit(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnClick(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnKeydown(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);

	DECLARE_MESSAGE_MAP()
public:
	CEditList	m_cList;
	virtual BOOL OnInitDialog();
	CStringArray m_FieldTypes;
	CStringArray m_DefaultValues;
	CStringArray m_FieldNames;
	CWordArray m_Precision;
	CWordArray m_FieldWidth;
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedClear();
	afx_msg void OnBnClickedRemove();
	afx_msg void OnBnClickedBtnAddrow();
};
