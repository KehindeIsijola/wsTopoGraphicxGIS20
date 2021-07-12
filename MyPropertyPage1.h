#pragma once
#include "resource.h"
#include "LineComboBox.h"
#include "afxcmn.h"
#include "afxwin.h"

/////////////////////////////////////////////////////////////////////////////
// CMyPropertyPage1 dialog

class CMyPropertyPage1 : public CMFCPropertyPage
{
	DECLARE_DYNCREATE(CMyPropertyPage1)

// Construction
public:
	CMyPropertyPage1();
	~CMyPropertyPage1();

// Dialog Data
	enum { IDD = IDD_PROPPAGE1 };

// Overrides
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

// Implementation
protected:
	DECLARE_MESSAGE_MAP()
public:
	CButton chkShowBearing;
	CButton chkShowLength;
	CButton chkShowTotalLength;
	CEdit edAreaPrecision;
	CEdit edLengthPrecision;
	CComboBox cmbAreaDisplayMode;
	CComboBox cmbBearingType;
	CEdit edBearingPrecision;
	CComboBox cmbAngleFormat;
	afx_msg void OnEnChangeEditBearingPrecision();
	afx_msg void OnEnChangeEditAreaPrecision();
	afx_msg void OnEnChangeEditLengthPrecision();
	afx_msg void OnCbnSelAreaDisplayMode();
	afx_msg void OnCbnSelBearingType();
	afx_msg void OnCbnSelAngleFormat();
	afx_msg void OnColourBtnClicked(UINT nCmdID);
	int m_edBearingPrecision;
	int m_edAreaPrecision;
	int m_edLengthPrecision;
	BOOL m_chkShowBearing;
	BOOL m_chkShowLength;
	BOOL m_chkShowTotalLength;
	CComboBox cmbLengthDisplayMode;
	virtual BOOL OnInitDialog();
	virtual BOOL OnSetActive();
	CButton chkShowArea;
	BOOL m_chkShowArea;
	CString m_cmbAngleFormat;
	CString m_cmbAreaDisplayMode;
//	CButton chk_ShowPoints;
//	BOOL m_chkShowPoint;
//	CButton chkShowPonitLabels;
//	BOOL m_chkShowPointLabels;
	CSpinButtonCtrl spinAreaPrecision;
	CSpinButtonCtrl spinBearingPrecision;
	CSpinButtonCtrl spinDistancePrecision;
//	CMFCButton m_wndToolbar;
//	CStatic StyleGroup;

	CButton chkShowPointLabels;
	CButton chkShowPoints;
	BOOL m_chkShowPointLabels;
	BOOL m_chkShowPoints;
};


/////////////////////////////////////////////////////////////////////////////
// CMyPropertyPage2 dialog

class CMyPropertyPage2 : public CMFCPropertyPage
{
	DECLARE_DYNCREATE(CMyPropertyPage2)

// Construction
public:
	CMyPropertyPage2();
	~CMyPropertyPage2();

// Dialog Data
	enum { IDD = IDD_PROPPAGE2 };

// Overrides
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

// Implementation
protected:
	DECLARE_MESSAGE_MAP()
public:
	CRect m_SampleRect;
	int         m_nHorizontalMargin;
	int         m_nBottomMargin;
	int         m_nSepWidth;
	int         m_nPenStyle;
	COLORREF    m_crColor;

	CButton chkShowPoints;
	BOOL m_chkShowPoints;
	CButton chkShowPointLabels;
	BOOL m_chkShowPointLabels;
	CPalette m_palSys;
	CMFCColorButton clpLineColor;
	COLORREF m_clpLineColor;
	CMFCColorButton clpFillColor;
	COLORREF m_clpFillColor;
	afx_msg void OnClickedLineColor();
	afx_msg void OnClickedFillColor();
	afx_msg void OnColorPalette();
	afx_msg void OnLum();
	afx_msg void OnCbnSelLineWidth();
	afx_msg void OnCbnSelLineStyle();
	afx_msg void OnColourBtnClicked(UINT nCmdID);
	afx_msg LRESULT OnApplyLineStyles(WPARAM wParam, LPARAM lParam);
	afx_msg void OnPaint();
	virtual BOOL OnInitDialog();
	virtual BOOL OnSetActive();
	CMFCColorPickerCtrl m_wndLum;
	CMFCColorPickerCtrl m_wndColorPalette;
	CStatic staticLineSample;
	CString m_strRGBColorPalette;
	CLineComboBox cmbLineStyle;
	CLineComboBox cmbLineWidth;
};


/////////////////////////////////////////////////////////////////////////////
// CMyPropertyPage3 dialog

class CMyPropertyPage3 : public CMFCPropertyPage
{
	DECLARE_DYNCREATE(CMyPropertyPage3)

// Construction
public:
	CMyPropertyPage3();
	~CMyPropertyPage3();

// Dialog Data
	enum { IDD = IDD_PROPPAGE3 };

// Overrides
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

// Implementation
protected:
	DECLARE_MESSAGE_MAP()
public:
	CMFCColorButton cmbBackColour;
	CComboBox cmbZoomBoxStyle;
	CComboBox cmbResizeBehaviour;
	CComboBox cmbZoomBehaviour;
	CComboBox cmbMouseWheelDirection;
	CComboBox cmbAnimationOnZooming;
	CComboBox cmbInertiaOnPanning;
	CButton chkReuseTileBuffer;
	COLORREF m_cmbBackColour;
	CString m_cmbZoomBoxStyle;
	CString m_cmbResizeBehaviour;
	CString m_cmbZoomBehaviour;
	CString m_cmbMouseWheelDirection;
	CString m_cmbAnimationOnZooming;
	CString m_cmbInertiaOnPanning;
	BOOL m_chkReuseTileBuffer;
	virtual BOOL OnInitDialog();
	virtual BOOL OnSetActive();
	afx_msg void OnCbnSelZoomBoxStyle();
	afx_msg void OnCbnSelResizeBehaviour();
	afx_msg void OnCbnSelZoomBehaviour();
	afx_msg void OnCbnSelMouseWheelDirection();
	afx_msg void OnCbnSelAnimationOnZooming();
	afx_msg void OnCbnSelInertiaOnPanning();
	afx_msg void OnColourBtnClicked();
};


/////////////////////////////////////////////////////////////////////////////
// CMyPropertyPage4 dialog

class CMyPropertyPage4 : public CMFCPropertyPage
{
	DECLARE_DYNCREATE(CMyPropertyPage4)

// Construction
public:
	CMyPropertyPage4();
	~CMyPropertyPage4();

// Dialog Data
	enum { IDD = IDD_PROPPAGE4 };

// Overrides
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

// Implementation
protected:
	DECLARE_MESSAGE_MAP()
	virtual BOOL OnInitDialog();
	virtual BOOL OnSetActive();
	afx_msg void OnEnChangeEditInfoPrecision();
	afx_msg void OnCbnSelZoomBarVerbosity();
	afx_msg void OnCbnSelScalebarUnits();
	afx_msg void OnCbnSelCoordinatesType();
	afx_msg void OnCbnSeInfoAngleFormat();
public:
	CComboBox cmbZoomBarVerbosity;
	CComboBox cmbScalebarUnits;
	CComboBox cmbInfoAngleFormat;
	CEdit edit_MapAnglePrecision;
	int m_edit_MapAnglePrecision;
	CButton chkShowRedrawTime;
	BOOL m_chkShowRedrawTime;
	CButton chkShowMouseCoordinates;
	CButton chkShowScalebar;
	BOOL m_chkShowScalebar;
	CButton chkShowZoombar;
	BOOL m_chkShowZoombar;
	BOOL m_chkShowMouseCoordinates;
	CComboBox cmbCoordinatesDisplayFormat;
};

/////////////////////////////////////////////////////////////////////////////
// CMyPropertyPage dialog

class CMyPropertyPage5 : public CMFCPropertyPage
{
	DECLARE_DYNCREATE(CMyPropertyPage5)

// Construction
public:
	CMyPropertyPage5();
	~CMyPropertyPage5();

// Dialog Data
	enum { IDD = IDD_PROPPAGE5 };

// Overrides
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

// Implementation
protected:
	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
	virtual BOOL OnSetActive();

	afx_msg void OnEnChangeEditBingAPI();
	afx_msg void OnEnChangeEditTooOldFile();
	afx_msg void OnEnChangeEditMaxFileSize();
	afx_msg void OnEnChangeEditMinFileSize();
	afx_msg void OnEnChangeEditProxyUserName();
	afx_msg void OnEnChangeEditProxyPassword();
	afx_msg void OnEnChangeEditDBname();
   	afx_msg void OnOpenBtnClicked();
   	afx_msg void OnCreateBtnClicked();
   	afx_msg void OnClearBtnClicked();
   	afx_msg void OnUseProxyBtnClicked();
   	afx_msg void OnUseDskCacheBtnClicked();
	afx_msg void OnAutoDetectProxyBtnClicked();
	CButton m_chkAutoDetectProxy;
	CButton m_chkUseDiskChache;
	CButton m_chkUseProxy;
	CEdit m_editBingKeyCtrl;
	CString m_editBingKeyStr;
	CEdit m_editDbnameCtrl;
	CString m_editDbnameStr;
	CEdit m_editMaxFileSizeCtrl;
	CString m_editMaxFileSizeStr;
	CEdit m_editMinFileSizeCtrl;
	CString m_editMinFileSizeStr;
	CEdit m_editProxyPswCtrl;
	CString m_editProxyPswStr;
	CEdit m_editProxyUser;
	CString m_editProxyUserStr;
	CEdit m_editTooOldFileCtrl;
	CString m_editTooOldFileStr;
	CIPAddressCtrl m_IpAddressOfProxyCtrl;
	DWORD m_IpAddressOfProxy;
	BOOL m_bProxyAutodetect;
	BOOL m_bUseDiskChache;
	BOOL m_bUseProxy;
	afx_msg void OnChangeEditPortaddress();
	CEdit m_editPortAddressCtrl;
	DWORD m_editPortAddress;
};

class CMyPropertyPage6 : public CMFCPropertyPage
{
	DECLARE_DYNCREATE(CMyPropertyPage6)

	// Construction
public:
	CMyPropertyPage6();
	~CMyPropertyPage6();

	// Dialog Data
	enum { IDD = IDD_PROPPAGE6 };

	// Overrides
protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

// Implementation
protected:
	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
	virtual BOOL OnSetActive();
	CButton m_chkShowProjAbsDlg;
	BOOL m_bShowProjAbsDlg;
	CButton m_chkShoProjMMDlg;
	BOOL m_bShoProjMMDlg;
	CComboBox m_cmbShowProjMMDlg;
	CComboBox m_cmbShowProjAbsDlg;
	int m_ProjAbs;
	int m_ProjMisMatch;
	afx_msg void OnCbnSelchangeCmbShowprojabsdlg();
	afx_msg void OnCbnSelchangeCmbShowmmdlg();
};
