#pragma once
#include "afxwin.h"
#include "tpms\point3d.h"
#include "CDMap.h"


// CPointDataInput dialog
#define WM_USER_POINTPLOTTING (WM_USER + 12)
using namespace _MapWinGIS;

class CPointDataInput : public CDialogEx
{
	DECLARE_DYNAMIC(CPointDataInput)

public:
	CPointDataInput(CDMap *map = NULL, long ShapefileType = 0, CWnd* pParent =NULL);   // standard constructor
	virtual ~CPointDataInput();

// Dialog Data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DLG_PTINPUT };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	UINT m_Message;
	// 0 = none
	// 1 = geographic
	// 2 = non geographic
	int m_nProjectionType;
	CDMap *_map;
	CArray<CPoint3d, CPoint3d&> ArrayP3d;
	long m_ShapefileType;

	DECLARE_MESSAGE_MAP()
public:
	BOOL m_bPickPonit;
	void SetMessage(UINT message);
	void SetValues(CPoint3d &p3d);
	CButton m_ZoomToCtrl;
	int m_bZoomTo;
	CEdit m_editEastCtrl;
	CString m_XLonEast;
	CEdit m_editNorthCtrl;
	CString m_YLatNorth;
	CStatic m_Serial;
	CEdit m_editExtentsCtrl;
	double m_dblExtents;
	CSpinButtonCtrl m_spinExtentsCtrl;
	afx_msg void OnEnChangeEditEast();
	afx_msg void OnEnChangeEditNorth();
	afx_msg void OnEnChangeEditExtents();
	afx_msg void OnBnClickedChkZoomto();
	afx_msg void OnBnClickedBtnAdd();
	afx_msg void OnBnClickedBtnHide();
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedApplyNow();
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	virtual void OnCancel();
	virtual void PostNcDestroy();
	afx_msg void OnCancelMode();
	afx_msg void OnDestroy();
//	afx_msg void OnSetFocus(CWnd* pOldWnd);
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
};
