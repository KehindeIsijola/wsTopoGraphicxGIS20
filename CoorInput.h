#pragma once
#include "afxwin.h"
#include "tpms\point3d.h"
#include "CDMap.h"

#define WM_USER_POINTPLOTTING (WM_USER + 12)
using namespace _MapWinGIS;

// CCoorInput dialog

class CCoorInput : public CDialogEx
{
	DECLARE_DYNAMIC(CCoorInput)

public:
	CCoorInput(CDMap *map = NULL, long ShapefileType = 0, CWnd* pParent = NULL);   // standard constructor
	virtual ~CCoorInput();

// Dialog Data
	enum { IDD = IDD_DIALOG_XYINPUT };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual void PostNcDestroy();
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
    CStatic CoordTitleCtrl;
    void SetMessage(UINT message);
    void SetValues(CPoint3d &p3d);
	afx_msg void OnCancelMode();
    afx_msg void OnEnChangeEditNorth();
    afx_msg void OnEnChangeEditEast();
	afx_msg void OnKillFocus(CWnd* pNewWnd);
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
    afx_msg void OnApplyNow();
    afx_msg void OnBnClickedZoomTo();
	afx_msg void OnBnClickedPickPoint();
	CSpinButtonCtrl m_spinExtents;
	virtual BOOL OnInitDialog();
	afx_msg void OnEnChangeEditExtents();
	afx_msg void OnBnClickedBtnAdd();
	CStatic m_Serial;
	CEdit m_XorLonCtrl;
	CString m_XorLon;
	CEdit m_YorLatCtrl;
	CString m_YorLat;
	CButton m_ZoomToCtrl;
	BOOL m_ZoomTo;
	CEdit m_intExtentsCtrl;
	double m_intExtents;
};
