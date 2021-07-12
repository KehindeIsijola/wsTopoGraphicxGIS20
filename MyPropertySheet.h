#pragma once
#include "MapData.h"
#include "CDMap.h"
#include "MyPropertyPage1.h"

/////////////////////////////////////////////////////////////////////////////
// CMyPropertySheet
// CMyPropertySheet

class CMyPropertySheet : public CMFCPropertySheet
{
	DECLARE_DYNAMIC(CMyPropertySheet)

// Construction
public:
	CMyPropertySheet(CMFCPropertySheet::PropSheetLook look, CDMap* map = NULL, CMapData* pMapData = NULL,
					UINT uiIconsResID = 0, int cxIcon = 0, int nSelectPage=0);

// Attributes
public:
	CMyPropertyPage1 m_Page1;
	CMyPropertyPage2 m_Page2;
	CMyPropertyPage3 m_Page3;
	CMyPropertyPage4 m_Page4;
	CMyPropertyPage5 m_Page5;
	CMyPropertyPage6 m_Page6;

// Operations
public:

// Overrides
	virtual void OnDrawPageHeader (CDC* pDC, int nPage, CRect rectHeader);

// Implementation
public:
	virtual ~CMyPropertySheet();
	bool ModelToUi(int nPage);
	void UiToModel(CMapData* pMapData, int nPage=0);
	void AddNamesFromEnum(CMapData* pMapData, int count, int nStart, CComboBox& box);
	void AddItemsToComboEx(CMapData* pMapData, int count, int nStart, CComboBoxEx& box);
	void AddItemsToLineCombo(CMapData* pMapData, int count, int nStart, CLineComboBox& box, bool isLineWidth = true);
	bool m_bPage1, m_bPage2, m_bPage3, m_bPage4, m_bPage5, m_bPage6, m_bPage7, m_bPage8;
	CString pStr;
protected:
	CMapData* m_pMapData;
	CDMap* m_map;
	afx_msg void OnApplyNow();
	DECLARE_MESSAGE_MAP()
public:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
};

