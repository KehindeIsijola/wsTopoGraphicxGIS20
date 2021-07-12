#if !defined(AFX_TABLEWIDTHS_H__AA34C798_B591_46B3_9C05_999EB6FDB716__INCLUDED_)
#define AFX_TABLEWIDTHS_H__AA34C798_B591_46B3_9C05_999EB6FDB716__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// TableWidths.h : header file
//
#ifdef TPMS_IMPL
   #define CLASS_DECL_TPMS __declspec(dllexport)
#else
   #define CLASS_DECL_TPMS __declspec(dllimport)
#endif

/////////////////////////////////////////////////////////////////////////////
// CTableWidths dialog

class CLASS_DECL_TPMS CTableWidths : public CDialog
{
// Construction
public:
	CTableWidths(CStringArray& strArray, CWordArray& dwArray, CWnd* pParent = NULL );   // standard constructor

// Dialog Data
	//{{AFX_DATA(CTableWidths)
	enum { IDD = IDD_DLG_TABLEFMT };
	CSliderCtrl	m_sld9Ctrl;
	CSliderCtrl	m_sld8Ctrl;
	CSliderCtrl	m_sld7Ctrl;
	CSliderCtrl	m_sld6Ctrl;
	CSliderCtrl	m_sld5Ctrl;
	CSliderCtrl	m_sld4Ctrl;
	CSliderCtrl	m_sld3Ctrl;
	CSliderCtrl	m_sld2Ctrl;
	CSliderCtrl	m_sld15Ctrl;
	CSliderCtrl	m_sld14Ctrl;
	CSliderCtrl	m_sld13Ctrl;
	CSliderCtrl	m_sld12Ctrl;
	CSliderCtrl	m_sld11Ctrl;
	CSliderCtrl	m_sld10Ctrl;
	CSliderCtrl	m_sld1Ctrl;
	int		m_sld1;
	int		m_sld10;
	int		m_sld11;
	int		m_sld12;
	int		m_sld13;
	int		m_sld14;
	int		m_sld15;
	int		m_sld2;
	int		m_sld3;
	int		m_sld4;
	int		m_sld5;
	int		m_sld6;
	int		m_sld8;
	int		m_sld9;
	//}}AFX_DATA
	CWordArray m_SldWidths;


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CTableWidths)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CTableWidths)
	virtual BOOL OnInitDialog();
	afx_msg BOOL OnHelpInfo(HELPINFO* pHelpInfo);
	afx_msg void OnContextMenu(CWnd* pWnd, CPoint point);
	//}}AFX_MSG
	afx_msg void OnThumbTrack( UINT nID, NMHDR * pNotifyStruct, LRESULT * result );
	DECLARE_MESSAGE_MAP()
private:
	CStringArray m_SldCaption;
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_TABLEWIDTHS_H__AA34C798_B591_46B3_9C05_999EB6FDB716__INCLUDED_)
