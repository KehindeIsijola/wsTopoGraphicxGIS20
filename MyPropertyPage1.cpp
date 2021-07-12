#include "stdafx.h"
#include "MyPropertyPage1.h"
#include "MyPropertySheet.h"

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

#define WM_USER_APPLY_LINESTYLES (WM_USER + 59)

IMPLEMENT_DYNCREATE(CMyPropertyPage1, CMFCPropertyPage)
IMPLEMENT_DYNCREATE(CMyPropertyPage2, CMFCPropertyPage)
IMPLEMENT_DYNCREATE(CMyPropertyPage3, CMFCPropertyPage)
IMPLEMENT_DYNCREATE(CMyPropertyPage4, CMFCPropertyPage)
IMPLEMENT_DYNCREATE(CMyPropertyPage5, CMFCPropertyPage)
IMPLEMENT_DYNCREATE(CMyPropertyPage6, CMFCPropertyPage)


/////////////////////////////////////////////////////////////////////////////
// CMyPropertyPage1 property page
const int nHorzMargin = 2;

CMyPropertyPage1::CMyPropertyPage1() : CMFCPropertyPage(CMyPropertyPage1::IDD)
, m_edBearingPrecision(0)
, m_edAreaPrecision(0)
, m_edLengthPrecision(0)
, m_chkShowBearing(FALSE)
, m_chkShowLength(FALSE)
, m_chkShowTotalLength(FALSE)
, m_cmbAngleFormat(_T(""))
, m_cmbAreaDisplayMode(_T(""))
, m_chkShowArea(FALSE)
, m_chkShowPointLabels(FALSE)
, m_chkShowPoints(FALSE)
{

}

CMyPropertyPage1::~CMyPropertyPage1()
{
}

void CMyPropertyPage1::DoDataExchange(CDataExchange* pDX)
{
	CMFCPropertyPage::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_CHK_SHOWBEARING, chkShowBearing);
	DDX_Control(pDX, IDC_CHK_SHOWLENGTH, chkShowLength);
	DDX_Control(pDX, IDC_CHK_SHOWTOTALLENGTH, chkShowTotalLength);
	DDX_Control(pDX, IDC_CMB_LENGTHUNIT, cmbLengthDisplayMode);
	DDX_Control(pDX, IDC_EDIT_AREAPRECISION, edAreaPrecision);
	DDX_Control(pDX, IDC_EDIT_LENGTHPRECISION, edLengthPrecision);
	DDX_Control(pDX, IDC_CMB_AREAUNIT, cmbAreaDisplayMode);
	DDX_Control(pDX, IDC_CMB_BEARINGTYPE, cmbBearingType);
	DDX_Control(pDX, IDC_EDIT_BEARINGPRECISION, edBearingPrecision);
	DDX_Control(pDX, IDC_CMB_ANGLEFORMAT, cmbAngleFormat);
	DDX_Text(pDX, IDC_EDIT_BEARINGPRECISION, m_edBearingPrecision);
	DDV_MinMaxInt(pDX, m_edBearingPrecision, 0, 100);
	DDX_Text(pDX, IDC_EDIT_AREAPRECISION, m_edAreaPrecision);
	DDV_MinMaxInt(pDX, m_edAreaPrecision, 0, 100);
	DDX_Text(pDX, IDC_EDIT_LENGTHPRECISION, m_edLengthPrecision);
	DDV_MinMaxInt(pDX, m_edLengthPrecision, 0, 100);
	DDX_Check(pDX, IDC_CHK_SHOWBEARING, m_chkShowBearing);
	DDX_Check(pDX, IDC_CHK_SHOWLENGTH, m_chkShowLength);
	DDX_Check(pDX, IDC_CHK_SHOWTOTALLENGTH, m_chkShowTotalLength);
	DDX_Control(pDX, IDC_CHK_SHOWAREA, chkShowArea);
	DDX_Check(pDX, IDC_CHK_SHOWAREA, m_chkShowArea);
	DDX_CBString(pDX, IDC_CMB_ANGLEFORMAT, m_cmbAngleFormat);
	DDX_CBString(pDX, IDC_CMB_AREAUNIT, m_cmbAreaDisplayMode);
	DDX_Control(pDX, IDC_SPINAREAPREC, spinAreaPrecision);
	DDX_Control(pDX, IDC_SPINBRGPREC, spinBearingPrecision);
	DDX_Control(pDX, IDC_SPINDISTPREC, spinDistancePrecision);
	DDX_Control(pDX, IDC_CHK_SHOWPOINTLABELS, chkShowPointLabels);
	DDX_Control(pDX, IDC_CHK_SHOWPOINTS, chkShowPoints);
	DDX_Check(pDX, IDC_CHK_SHOWPOINTLABELS, m_chkShowPointLabels);
	DDX_Check(pDX, IDC_CHK_SHOWPOINTS, m_chkShowPoints);
}


BEGIN_MESSAGE_MAP(CMyPropertyPage1, CMFCPropertyPage)
	ON_WM_CONTEXTMENU()
	ON_EN_CHANGE(IDC_EDIT_BEARINGPRECISION, &CMyPropertyPage1::OnEnChangeEditBearingPrecision)
	ON_EN_CHANGE(IDC_EDIT_AREAPRECISION, &CMyPropertyPage1::OnEnChangeEditAreaPrecision)
	ON_EN_CHANGE(IDC_EDIT_LENGTHPRECISION, &CMyPropertyPage1::OnEnChangeEditLengthPrecision)
	ON_CBN_SELCHANGE(IDC_CMB_AREAUNIT, &CMyPropertyPage1::OnCbnSelAreaDisplayMode)
	ON_CBN_SELCHANGE(IDC_CMB_BEARINGTYPE, &CMyPropertyPage1::OnCbnSelBearingType)
	ON_CBN_SELCHANGE(IDC_CMB_ANGLEFORMAT, &CMyPropertyPage1::OnCbnSelAngleFormat)
END_MESSAGE_MAP()

void CMyPropertyPage1::OnCbnSelAreaDisplayMode()
{
	SetModified();
}
void CMyPropertyPage1::OnCbnSelBearingType()
{
	SetModified();
}
void CMyPropertyPage1::OnCbnSelAngleFormat()
{

	SetModified();
}
void CMyPropertyPage1::OnEnChangeEditBearingPrecision()
{
//	UpdateData();
	SetModified();
	// TODO:  If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CMFCPropertyPage::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.

	// TODO:  Add your control notification handler code here
}
void CMyPropertyPage1::OnEnChangeEditAreaPrecision()
{
	//UpdateData();
	SetModified();
	// TODO:  If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CMFCPropertyPage::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.

	// TODO:  Add your control notification handler code here
}
void CMyPropertyPage1::OnEnChangeEditLengthPrecision()
{
	//UpdateData();
	SetModified();
	// TODO:  If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CMFCPropertyPage::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.

	// TODO:  Add your control notification handler code here
}
void CMyPropertyPage1::OnColourBtnClicked(UINT nCmdID)
{
	SetModified();

}
BOOL CMyPropertyPage1::OnInitDialog()
{
	CMFCPropertyPage::OnInitDialog();

	// TODO:  Add extra initialization here
	CPropertySheet* pSheet = STATIC_DOWNCAST(CPropertySheet, GetParent());
	CMyPropertySheet* pmySheet = DYNAMIC_DOWNCAST(CMyPropertySheet, pSheet);


	// Create system palette:
	spinAreaPrecision.SetPos(3);
	spinBearingPrecision.SetPos(3);
	spinDistancePrecision.SetPos(3);

	pmySheet->m_bPage1 = pmySheet->ModelToUi(1);

	return TRUE;  // return TRUE unless you set the focus to a control
				  // EXCEPTION: OCX Property Pages should return FALSE
}
BOOL CMyPropertyPage1::OnSetActive()
{
	CPropertySheet* pSheet = STATIC_DOWNCAST(CPropertySheet, GetParent());
	CMyPropertySheet* pmySheet = DYNAMIC_DOWNCAST(CMyPropertySheet, pSheet);
	GetWindowText(pmySheet->pStr);

	return CPropertyPage::OnSetActive();
}



// DoItemCallback - Processes CBEN_GETDISPINFO by providing item
// attributes for a given callback item.

/////////////////////////////////////////////////////////////////////////////
// CMyPropertyPage2 property page

CMyPropertyPage2::CMyPropertyPage2() : CMFCPropertyPage(CMyPropertyPage2::IDD)
, m_chkShowPoints(FALSE)
, m_chkShowPointLabels(FALSE)
, m_strRGBColorPalette(_T(""))
, m_nPenStyle(PS_SOLID)
, m_crColor(RGB(64, 64, 64))
, m_nSepWidth(1)
{

}

CMyPropertyPage2::~CMyPropertyPage2()
{
}

void CMyPropertyPage2::DoDataExchange(CDataExchange* pDX)
{
	CMFCPropertyPage::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_CHK_SHOWPOINT, chkShowPoints);
	DDX_Check(pDX, IDC_CHK_SHOWPOINT, m_chkShowPoints);
	DDX_Control(pDX, IDC_CHK_SHOWPOINTLABEL, chkShowPointLabels);
	DDX_Check(pDX, IDC_CHK_SHOWPOINTLABEL, m_chkShowPointLabels);
	DDX_Control(pDX, IDC_MFCCOLORBUTTON1, clpLineColor);
	DDX_Text(pDX, IDC_MFCCOLORBUTTON1, m_clpLineColor);
	DDX_Control(pDX, IDC_MFCCOLORBUTTON2, clpFillColor);
	DDX_Text(pDX, IDC_MFCCOLORBUTTON2, m_clpFillColor);
	DDX_Control(pDX, IDC_COLOR_PALETTE, m_wndColorPalette);
	DDX_Control(pDX, IDC_LUM, m_wndLum);
	DDX_Control(pDX, IDC_STATIC_SAMPLE, staticLineSample);
	DDX_Text(pDX, IDC_RGB_COLOR_PALETTE, m_strRGBColorPalette);
	DDX_Control(pDX, IDC_CMB_LINESTYLE, cmbLineStyle);
	DDX_Control(pDX, IDC_CMB_LINEWIDTH, cmbLineWidth);
}


BEGIN_MESSAGE_MAP(CMyPropertyPage2, CMFCPropertyPage)
	ON_WM_PAINT()
	ON_BN_CLICKED(IDC_LUM, &CMyPropertyPage2::OnLum)
	ON_CBN_SELCHANGE(IDC_CMB_LINEWIDTH, &CMyPropertyPage2::OnCbnSelLineWidth)
	ON_CBN_SELCHANGE(IDC_CMB_LINESTYLE, &CMyPropertyPage2::OnCbnSelLineStyle)
	ON_MESSAGE(WM_USER_APPLY_LINESTYLES, &CMyPropertyPage2::OnApplyLineStyles)
	ON_COMMAND(IDC_MFCCOLORBUTTON1, OnClickedLineColor)
	ON_COMMAND(IDC_MFCCOLORBUTTON2, OnClickedFillColor)
END_MESSAGE_MAP()

void CMyPropertyPage2::OnCbnSelLineWidth()
{
	SetModified();
}
void CMyPropertyPage2::OnCbnSelLineStyle()
{
	SetModified();

}
void CMyPropertyPage2::OnClickedLineColor()
{
	COLORREF color = clpLineColor.GetColor();

	m_strRGBColorPalette.Format(_T("%d,%d,%d"), GetRValue(color), GetGValue(color), GetBValue(color));
	m_wndColorPalette.GetColor();
	m_wndLum.SetColor(color);
	clpFillColor.GetColor();
	UpdateData();
	SetModified();
}
void CMyPropertyPage2::OnClickedFillColor()
{
	COLORREF color = clpFillColor.GetColor();

	m_strRGBColorPalette.Format(_T("%d,%d,%d"), GetRValue(color), GetGValue(color), GetBValue(color));
	m_wndColorPalette.GetColor();
	clpLineColor.GetColor();
	m_wndLum.SetColor(color);
	UpdateData();
	SetModified();
}

void CMyPropertyPage2::OnColorPalette()
{
	COLORREF color = m_wndColorPalette.GetColor();
	m_strRGBColorPalette.Format(_T("%d,%d,%d"), GetRValue(color), GetGValue(color), GetBValue(color));
	m_wndLum.SetColor(color);
	clpFillColor.GetColor();
	clpLineColor.GetColor();
	SetModified();
}

void CMyPropertyPage2::OnLum()
{
	COLORREF color = m_wndLum.GetColor();

	m_strRGBColorPalette.Format(_T("%d,%d,%d"), GetRValue(color), GetGValue(color), GetBValue(color));

	m_wndColorPalette.SetLuminance(m_wndLum.GetLuminance());
	SetModified();
}

BOOL CMyPropertyPage2::OnInitDialog()
{
	CMFCPropertyPage::OnInitDialog();

	CPropertySheet* pSheet = STATIC_DOWNCAST(CPropertySheet, GetParent());
	CMyPropertySheet* pmySheet = DYNAMIC_DOWNCAST(CMyPropertySheet, pSheet);
	CClientDC dc(this);
	int nColors = 256; // Use 256 first entries
	UINT nSize = sizeof(LOGPALETTE) + (sizeof(PALETTEENTRY) * nColors);
	LOGPALETTE* pLP = (LOGPALETTE*) new BYTE[nSize];

	pLP->palVersion = 0x300;
	pLP->palNumEntries = (USHORT)nColors;

	::GetSystemPaletteEntries(dc.GetSafeHdc(), 0, nColors, pLP->palPalEntry);

	m_palSys.CreatePalette(pLP);

	delete[] pLP;

	m_wndColorPalette.SetType(CMFCColorPickerCtrl::PICKER);
	m_wndColorPalette.SetPalette(&m_palSys);
	m_wndColorPalette.SetColor(RGB(0, 255, 0));

	m_wndLum.SetType(CMFCColorPickerCtrl::LUMINANCE);
	m_wndLum.SetPalette(&m_palSys);
	m_wndLum.SetColor(RGB(0, 255, 0));
	pmySheet->m_bPage2 = pmySheet->ModelToUi(2);
	// TODO:  Add extra initialization here
	GetDlgItem(IDC_STATIC_SAMPLE)->GetWindowRect(&m_SampleRect);
	ScreenToClient(&m_SampleRect);
	InvalidateRect(&m_SampleRect);

	return TRUE;  // return TRUE unless you set the focus to a control
				  // EXCEPTION: OCX Property Pages should return FALSE

}

LRESULT CMyPropertyPage2::OnApplyLineStyles(WPARAM wParam, LPARAM lParam)
{
	GetDlgItem(IDC_STATIC_SAMPLE)->Invalidate();// ->SendMessage(WM_PAINT);
	InvalidateRect(&m_SampleRect);

	return (LRESULT)0;
}
void CMyPropertyPage2::OnPaint()
{
	CPaintDC dc(this); // device context for painting
//	CBrush* oldbrush;
//	CBrush brush;
//    oldbrush = dc.SelectObject(&brush);
	CString strText = _T("Sample Line");
	m_crColor   = clpLineColor.GetColor();
	m_nPenStyle = cmbLineStyle.GetCurSel();
	m_nSepWidth = cmbLineWidth.GetCurSel();

	CPen pen(m_nPenStyle, m_nSepWidth, m_crColor), * pOldPen;
	pOldPen = dc.SelectObject(&pen);
	dc.FillSolidRect(&m_SampleRect, GetSysColor(COLOR_HIGHLIGHT));
		  // Draw text label:
		  //-----------------
	dc.SetBkColor(TRANSPARENT);
	CRect rectText = m_SampleRect;
	rectText.DeflateRect(nHorzMargin, 0);
	rectText.right = rectText.left + afxGlobalData.GetTextWidth()*4;

	dc.DrawText(strText, rectText, DT_SINGLELINE | DT_BOTTOM );

	// draw length and width
	int x1, y1, x2, y2;
	x1 = m_SampleRect.left + 5;
	y1 = y2 = (m_SampleRect.top + m_SampleRect.bottom) / 2 - 4;
	x2 = m_SampleRect.right - 5;
	dc.MoveTo(x1, y1);
	dc.LineTo(x2, y2);// left to right line
//	dc.SelectObject(oldbrush);
//	brush.DeleteObject();
}
BOOL CMyPropertyPage2::OnSetActive()
{
	CPropertySheet* pSheet = STATIC_DOWNCAST(CPropertySheet, GetParent());
	CMyPropertySheet* pmySheet = DYNAMIC_DOWNCAST(CMyPropertySheet, pSheet);
	GetWindowText(pmySheet->pStr);

	return CPropertyPage::OnSetActive();
}

/////////////////////////////////////////////////////////////////////////////
// CMyPropertyPage3 property page

CMyPropertyPage3::CMyPropertyPage3() : CMFCPropertyPage(CMyPropertyPage3::IDD)
, m_cmbBackColour(0)
, m_cmbZoomBoxStyle(_T(""))
, m_cmbZoomBehaviour(_T(""))
, m_cmbMouseWheelDirection(_T(""))
, m_cmbAnimationOnZooming(_T(""))
, m_cmbInertiaOnPanning(_T(""))
, m_chkReuseTileBuffer(FALSE)
{
}

CMyPropertyPage3::~CMyPropertyPage3()
{
}

void CMyPropertyPage3::DoDataExchange(CDataExchange* pDX)
{
	CMFCPropertyPage::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_MFCCOLORBUTTON1, cmbBackColour);
	DDX_Control(pDX, IDC_CMB_ZOOMSTYLE, cmbZoomBoxStyle);
	DDX_Control(pDX, IDC_CMB_RESIZEBEHAVIOUR, cmbResizeBehaviour);
	DDX_Control(pDX, IDC_CMB_ZOOMBEHAVIOUR, cmbZoomBehaviour);
	DDX_Control(pDX, IDC_CMB_MOUSEWHEELDIR, cmbMouseWheelDirection);
	DDX_Control(pDX, IDC_CMB_ANIMATIONONZOOMING, cmbAnimationOnZooming);
	DDX_Control(pDX, IDC_CMB_INERTIAONPAN, cmbInertiaOnPanning);
	DDX_Control(pDX, IDC_CHK_REUSETILEBUFFER, chkReuseTileBuffer);
//	DDX_Text(pDX, IDC_MFCCOLORBUTTON1, m_cmbBackColour);
	DDX_Check(pDX, IDC_CHK_REUSETILEBUFFER, m_chkReuseTileBuffer);
	DDX_CBString(pDX, IDC_CMB_ZOOMSTYLE, m_cmbZoomBoxStyle);
	DDV_MaxChars(pDX, m_cmbZoomBoxStyle, 50);
	DDX_CBString(pDX, IDC_CMB_RESIZEBEHAVIOUR, m_cmbResizeBehaviour);
	DDV_MaxChars(pDX, m_cmbResizeBehaviour, 50);
	DDX_CBString(pDX, IDC_CMB_ZOOMBEHAVIOUR, m_cmbZoomBehaviour);
	DDX_CBString(pDX, IDC_CMB_MOUSEWHEELDIR, m_cmbMouseWheelDirection);
	DDX_CBString(pDX, IDC_CMB_ANIMATIONONZOOMING, m_cmbAnimationOnZooming);
	DDX_CBString(pDX, IDC_CMB_INERTIAONPAN, m_cmbInertiaOnPanning);
	DDX_Check(pDX, IDC_CHK_REUSETILEBUFFER, m_chkReuseTileBuffer);
}


BEGIN_MESSAGE_MAP(CMyPropertyPage3, CMFCPropertyPage)
	ON_CBN_SELCHANGE(IDC_CMB_ZOOMSTYLE, &CMyPropertyPage3::OnCbnSelZoomBoxStyle)
	ON_CBN_SELCHANGE(IDC_CMB_RESIZEBEHAVIOUR, &CMyPropertyPage3::OnCbnSelResizeBehaviour)
	ON_CBN_SELCHANGE(IDC_CMB_ZOOMBEHAVIOUR, &CMyPropertyPage3::OnCbnSelZoomBehaviour)
	ON_CBN_SELCHANGE(IDC_CMB_MOUSEWHEELDIR, &CMyPropertyPage3::OnCbnSelMouseWheelDirection)
	ON_CBN_SELCHANGE(IDC_CMB_ANIMATIONONZOOMING, &CMyPropertyPage3::OnCbnSelAnimationOnZooming)
	ON_CBN_SELCHANGE(IDC_CMB_INERTIAONPAN, &CMyPropertyPage3::OnCbnSelZoomBoxStyle)
	ON_CONTROL(BN_CLICKED, IDC_MFCCOLORBUTTON1, &CMyPropertyPage3::OnColourBtnClicked)
END_MESSAGE_MAP()

void CMyPropertyPage3::OnCbnSelZoomBoxStyle()
{
	SetModified();

}
void CMyPropertyPage3::OnCbnSelResizeBehaviour()
{
	SetModified();

}
void CMyPropertyPage3::OnCbnSelZoomBehaviour()
{
	SetModified();

}
void CMyPropertyPage3::OnCbnSelMouseWheelDirection()
{
	SetModified();

}
void CMyPropertyPage3::OnCbnSelAnimationOnZooming()
{
	SetModified();

}
void CMyPropertyPage3::OnCbnSelInertiaOnPanning()
{
	SetModified();

}
void CMyPropertyPage3::OnColourBtnClicked()
{
		SetModified();

}
BOOL CMyPropertyPage3::OnInitDialog()
{
	CMFCPropertyPage::OnInitDialog();

	CPropertySheet* pSheet = STATIC_DOWNCAST(CPropertySheet, GetParent());
	CMyPropertySheet* pmySheet = DYNAMIC_DOWNCAST(CMyPropertySheet, pSheet);
	pmySheet->m_bPage3 = pmySheet->ModelToUi(3);
	// TODO:  Add extra initialization here

	return TRUE;  // return TRUE unless you set the focus to a control
				  // EXCEPTION: OCX Property Pages should return FALSE
}
BOOL CMyPropertyPage3::OnSetActive()
{
	CPropertySheet* pSheet = STATIC_DOWNCAST(CPropertySheet, GetParent());
	CMyPropertySheet* pmySheet = DYNAMIC_DOWNCAST(CMyPropertySheet, pSheet);
	GetWindowText(pmySheet->pStr);

	return CPropertyPage::OnSetActive();
}

/////////////////////////////////////////////////////////////////////////////
// CMyPropertyPage4 property page

CMyPropertyPage4::CMyPropertyPage4() : CMFCPropertyPage(CMyPropertyPage4::IDD)
, m_edit_MapAnglePrecision(3)
, m_chkShowRedrawTime(FALSE)
, m_chkShowMouseCoordinates(TRUE)
, m_chkShowScalebar(TRUE)
, m_chkShowZoombar(TRUE)
{
}

CMyPropertyPage4::~CMyPropertyPage4()
{
}

void CMyPropertyPage4::DoDataExchange(CDataExchange* pDX)
{
	CMFCPropertyPage::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_CMB_VERBOSITY, cmbZoomBarVerbosity);
	DDX_Control(pDX, IDC_CHK_SHOWCOORDINATES, chkShowMouseCoordinates);
	DDX_Control(pDX, IDC_CHK_SHOWSCALEBAR, chkShowScalebar);
	DDX_Control(pDX, IDC_CMB_UNIT, cmbScalebarUnits);
	DDX_Control(pDX, IDC_CMB_INFOANGLEFORMAT, cmbInfoAngleFormat);
	DDX_Control(pDX, IDC_EDIT_INFOPRECISION, edit_MapAnglePrecision);
	DDX_Text(pDX, IDC_EDIT_INFOPRECISION, m_edit_MapAnglePrecision);
	DDX_Control(pDX, IDC_CHK_SHOWREDRAWTIME, chkShowRedrawTime);
	DDX_Check(pDX, IDC_CHK_SHOWREDRAWTIME, m_chkShowRedrawTime);
	DDX_Check(pDX, IDC_CHK_SHOWSCALEBAR, m_chkShowScalebar);
	DDX_Control(pDX, IDC_CHK_SHOWZOOMBAR, chkShowZoombar);
	DDX_Check(pDX, IDC_CHK_SHOWZOOMBAR, m_chkShowZoombar);
	DDX_Check(pDX, IDC_CHK_SHOWCOORDINATES, m_chkShowMouseCoordinates);
	DDX_Control(pDX, IDC_CMB_COORDINATEDISPLAY, cmbCoordinatesDisplayFormat);
}


BEGIN_MESSAGE_MAP(CMyPropertyPage4, CMFCPropertyPage)
	ON_EN_CHANGE(IDC_EDIT_INFOPRECISION, &CMyPropertyPage4::OnEnChangeEditInfoPrecision)
	ON_CBN_SELCHANGE(IDC_CMB_VERBOSITY, &CMyPropertyPage4::OnCbnSelZoomBarVerbosity)
	ON_CBN_SELCHANGE(IDC_CMB_UNIT, &CMyPropertyPage4::OnCbnSelScalebarUnits)
	ON_CBN_SELCHANGE(IDC_CMB_INFOANGLEFORMAT, &CMyPropertyPage4::OnCbnSeInfoAngleFormat)
	ON_CBN_SELCHANGE(IDC_CMB_COORDINATEDISPLAY, &CMyPropertyPage4::OnCbnSelCoordinatesType)
END_MESSAGE_MAP()


void CMyPropertyPage4::OnEnChangeEditInfoPrecision()
{
//	UpdateData();
	SetModified();
	// TODO:  If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CMFCPropertyPage::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.

	// TODO:  Add your control notification handler code here

}

void CMyPropertyPage4::OnCbnSeInfoAngleFormat()
{
	SetModified();

}
void CMyPropertyPage4::OnCbnSelZoomBarVerbosity()
{
	SetModified();

}
void CMyPropertyPage4::OnCbnSelScalebarUnits()
{
	SetModified();

}
void CMyPropertyPage4::OnCbnSelCoordinatesType()
{
	SetModified();

}
BOOL CMyPropertyPage4::OnInitDialog()
{
	CMFCPropertyPage::OnInitDialog();

	CPropertySheet* pSheet = STATIC_DOWNCAST(CPropertySheet, GetParent());
	CMyPropertySheet* pmySheet = DYNAMIC_DOWNCAST(CMyPropertySheet, pSheet);
	pmySheet->m_bPage4 = pmySheet->ModelToUi(4);
	// TODO:  Add extra initialization here

	return TRUE;  // return TRUE unless you set the focus to a control
				  // EXCEPTION: OCX Property Pages should return FALSE
}
BOOL CMyPropertyPage4::OnSetActive()
{
	CPropertySheet* pSheet = STATIC_DOWNCAST(CPropertySheet, GetParent());
	CMyPropertySheet* pmySheet = DYNAMIC_DOWNCAST(CMyPropertySheet, pSheet);
	GetWindowText(pmySheet->pStr);

	return CPropertyPage::OnSetActive();
}

/////////////////////////////////////////////////////////////////////////////
// CMyPropertyPage5 property page

CMyPropertyPage5::CMyPropertyPage5() : CMFCPropertyPage(CMyPropertyPage5::IDD)
, m_editBingKeyStr(_T(""))
, m_editDbnameStr(_T(""))
, m_editMaxFileSizeStr(_T(""))
, m_editMinFileSizeStr(_T(""))
, m_editProxyPswStr(_T(""))
, m_editProxyUserStr(_T(""))
, m_editTooOldFileStr(_T(""))
, m_IpAddressOfProxy(0)
, m_bProxyAutodetect(FALSE)
, m_bUseDiskChache(FALSE)
, m_bUseProxy(FALSE)
, m_editPortAddress(0)
{

}

CMyPropertyPage5::~CMyPropertyPage5()
{
}

void CMyPropertyPage5::DoDataExchange(CDataExchange* pDX)
{
	CMFCPropertyPage::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_CHK_USEPROXY, m_chkUseProxy);
	DDX_Control(pDX, IDC_CHECK_PROXY_AUTODETECT, m_chkAutoDetectProxy);
	DDX_Control(pDX, IDC_CHECK_PROXY_AUTODETECT, m_chkAutoDetectProxy);
	DDX_Control(pDX, IDC_CHK_USEDSKCHACHE, m_chkUseDiskChache);
	DDX_Control(pDX, IDC_CHK_USEPROXY, m_chkUseProxy);
	DDX_Control(pDX, IDC_EDIT_BINGKEY, m_editBingKeyCtrl);
	DDX_Text(pDX, IDC_EDIT_BINGKEY, m_editBingKeyStr);
	DDX_Control(pDX, IDC_EDIT_DBNAME, m_editDbnameCtrl);
	DDX_Text(pDX, IDC_EDIT_DBNAME, m_editDbnameStr);
	DDX_Control(pDX, IDC_EDIT_MAXFSIZE, m_editMaxFileSizeCtrl);
	DDX_Text(pDX, IDC_EDIT_MAXFSIZE, m_editMaxFileSizeStr);
	DDX_Control(pDX, IDC_EDIT_MINFILESIZE, m_editMinFileSizeCtrl);
	DDX_Text(pDX, IDC_EDIT_MINFILESIZE, m_editMinFileSizeStr);
	DDX_Control(pDX, IDC_EDIT_PROXYPSWD, m_editProxyPswCtrl);
	DDX_Text(pDX, IDC_EDIT_PROXYPSWD, m_editProxyPswStr);
	DDX_Control(pDX, IDC_EDIT_PROXYUSER, m_editProxyUser);
	DDX_Text(pDX, IDC_EDIT_PROXYUSER, m_editProxyUserStr);
	DDX_Control(pDX, IDC_EDIT_TOO_OLDFILE, m_editTooOldFileCtrl);
	DDX_Text(pDX, IDC_EDIT_TOO_OLDFILE, m_editTooOldFileStr);
	DDX_Control(pDX, IDC_IPADDRESS_PROXY, m_IpAddressOfProxyCtrl);
	DDX_IPAddress(pDX, IDC_IPADDRESS_PROXY, m_IpAddressOfProxy);
	DDX_Check(pDX, IDC_CHECK_PROXY_AUTODETECT, m_bProxyAutodetect);
	DDX_Check(pDX, IDC_CHK_USEDSKCHACHE, m_bUseDiskChache);
	DDX_Check(pDX, IDC_CHK_USEPROXY, m_bUseProxy);
	DDX_Control(pDX, IDC_EDIT_PORTADDRESS, m_editPortAddressCtrl);
	DDX_Text(pDX, IDC_EDIT_PORTADDRESS, m_editPortAddress);

}


BEGIN_MESSAGE_MAP(CMyPropertyPage5, CMFCPropertyPage)
	ON_CBN_SELCHANGE(IDC_EDIT_BINGKEY, &CMyPropertyPage5::OnEnChangeEditBingAPI)
    ON_CBN_SELCHANGE(IDC_EDIT_TOO_OLDFILE, &CMyPropertyPage5::OnEnChangeEditTooOldFile)    
    ON_CBN_SELCHANGE(IDC_EDIT_MAXFSIZE, &CMyPropertyPage5::OnEnChangeEditMaxFileSize)
    ON_CBN_SELCHANGE(IDC_EDIT_MINFILESIZE, &CMyPropertyPage5::OnEnChangeEditMinFileSize)
    ON_CBN_SELCHANGE(IDC_EDIT_PROXYUSER, &CMyPropertyPage5::OnEnChangeEditProxyUserName)
    ON_CBN_SELCHANGE(IDC_EDIT_PROXYPSWD, &CMyPropertyPage5::OnEnChangeEditProxyPassword)
    ON_CBN_SELCHANGE(IDC_EDIT_DBNAME, &CMyPropertyPage5::OnEnChangeEditDBname)
    ON_CONTROL(BN_CLICKED, IDC_BTN_OPEN, CMyPropertyPage5::OnOpenBtnClicked)
    ON_CONTROL(BN_CLICKED, IDC_BTN_CREATE, &CMyPropertyPage5::OnCreateBtnClicked)
	ON_CONTROL(BN_CLICKED, IDC_BTN_CLEAR, &CMyPropertyPage5::OnClearBtnClicked)
	ON_CONTROL(BN_CLICKED, IDC_CHK_USEPROXY, &CMyPropertyPage5::OnUseProxyBtnClicked)
	ON_CONTROL(BN_CLICKED, IDC_CHK_USEDSKCHACHE, &CMyPropertyPage5::OnUseDskCacheBtnClicked)
	ON_CONTROL(BN_CLICKED, IDC_CHECK_PROXY_AUTODETECT, &CMyPropertyPage5::OnAutoDetectProxyBtnClicked)
	ON_EN_CHANGE(IDC_EDIT_PORTADDRESS, &CMyPropertyPage5::OnChangeEditPortaddress)
END_MESSAGE_MAP()



BOOL CMyPropertyPage5::OnInitDialog()
{

	// TODO:  Add extra initialization here
	CMFCPropertyPage::OnInitDialog();
	CPropertySheet* pSheet = STATIC_DOWNCAST(CPropertySheet, GetParent());
	CMyPropertySheet* pmySheet = DYNAMIC_DOWNCAST(CMyPropertySheet, pSheet);
	pmySheet->m_bPage5 = pmySheet->ModelToUi(5);
	OnUseProxyBtnClicked();
	//OnUseDskCacheBtnClicked();
	OnAutoDetectProxyBtnClicked();
	m_editPortAddress = CMapData::PROXYADD::ProxyAdd;// ed.Aggregate.highword;
	m_IpAddressOfProxy = CMapData::PROXYADD::Port;// ed.Aggregate.lowword;
	m_editBingKeyCtrl.SetWindowText(CMapData::GetBingApiKey());
	return TRUE;  // return TRUE unless you set the focus to a control
				  // EXCEPTION: OCX Property Pages should return FALSE
}
BOOL CMyPropertyPage5::OnSetActive()
{
	CPropertySheet* pSheet = STATIC_DOWNCAST(CPropertySheet, GetParent());
	CMyPropertySheet* pmySheet = DYNAMIC_DOWNCAST(CMyPropertySheet, pSheet);
	GetWindowText(pmySheet->pStr);

	return CPropertyPage::OnSetActive();
}

void CMyPropertyPage5::OnEnChangeEditBingAPI()
        {	
        UpdateData();
        SetModified();
}
    
void CMyPropertyPage5::OnEnChangeEditTooOldFile()
        {	
        UpdateData();
        SetModified();
}
    
void CMyPropertyPage5::OnEnChangeEditMaxFileSize()
                {
        UpdateData();
        SetModified();
        }

void CMyPropertyPage5::OnEnChangeEditMinFileSize()
                {
        UpdateData();
        SetModified();
}
    

void CMyPropertyPage5::OnEnChangeEditProxyUserName()
                {
        UpdateData();
        SetModified();
    }
    

void CMyPropertyPage5::OnEnChangeEditProxyPassword()
        {
        UpdateData();
        SetModified();
        }
void CMyPropertyPage5::OnEnChangeEditDBname()
        {	
        UpdateData();
        SetModified();

        }
void CMyPropertyPage5::OnOpenBtnClicked()
    {
	// TODO: Add your command handler code here
     TCHAR szFilters[]= _T("DB Files (*.db3)|*.shp|ALL Files (*.*)|*.*||");  
     CFileDialog fileDlg (TRUE,_T("db3"),_T("*.db3"),  
         OFN_FILEMUSTEXIST  | OFN_HIDEREADONLY, szFilters, this);  
  
    if( fileDlg.DoModal ()==IDOK )  
    {  
		m_editDbnameCtrl.SetWindowText(fileDlg.GetPathName());
		m_editDbnameCtrl.UpdateWindow();
    }  
   }
void CMyPropertyPage5::OnCreateBtnClicked()
    {	// TODO: Add your command handler code here
     TCHAR szFilters[]= _T("DB Files (*.db3)|*.db3|ALL Files (*.*)|*.*||");  
     CFileDialog fileDlg (TRUE,_T("db3"),_T("*.db3"),  
         OFN_CREATEPROMPT | OFN_HIDEREADONLY, szFilters, this);  
  
    if( fileDlg.DoModal ()==IDOK )  
    {  
		m_editDbnameCtrl.SetWindowText(fileDlg.GetPathName());
		m_editDbnameCtrl.UpdateWindow();
  }  
}
void CMyPropertyPage5::OnClearBtnClicked()
    {
	    m_editDbnameStr = _T("");
		m_editDbnameCtrl.SetWindowText(m_editDbnameStr);
		m_editDbnameCtrl.UpdateWindow();
    }
void CMyPropertyPage5::OnUseProxyBtnClicked()
    {
    //m_chkUseProxy
	BOOL flag = m_chkUseProxy.GetCheck() == BST_CHECKED ? 1 : 0;

        m_IpAddressOfProxyCtrl.EnableWindow(flag);
   }
void CMyPropertyPage5::OnUseDskCacheBtnClicked()
    {
    //m_chkUseDiskCache
    }
void CMyPropertyPage5::OnAutoDetectProxyBtnClicked()
    {
	    BOOL flag = m_chkAutoDetectProxy.GetCheck() == BST_CHECKED ? 1 : 0;
		m_editProxyUser.EnableWindow(flag);
		m_editProxyPswCtrl.EnableWindow(flag);
}

void CMyPropertyPage5::OnChangeEditPortaddress()
{
	UpdateData();
	// TODO:  If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CMFCPropertyPage::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.

	// TODO:  Add your control notification handler code here
}

/////////////////////////////////////////////////////////////////////////////
// CMyPropertyPage6 property page

CMyPropertyPage6::CMyPropertyPage6() : CMFCPropertyPage(CMyPropertyPage6::IDD)
, m_bShowProjAbsDlg(FALSE)
, m_bShoProjMMDlg(FALSE)
{

}

CMyPropertyPage6::~CMyPropertyPage6()
{
}

void CMyPropertyPage6::DoDataExchange(CDataExchange* pDX)
{
	CMFCPropertyPage::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_CHK_SHOWPROJABSDLG, m_chkShowProjAbsDlg);
	DDX_Check(pDX, IDC_CHK_SHOWPROJABSDLG, m_bShowProjAbsDlg);
	DDX_Control(pDX, IDC_CHK_SHOWPROJMMDLG, m_chkShoProjMMDlg);
	DDX_Check(pDX, IDC_CHK_SHOWPROJMMDLG, m_bShoProjMMDlg);
	DDX_Control(pDX, IDC_CMB_SHOWMMDLG, m_cmbShowProjMMDlg);
	DDX_Control(pDX, IDC_CMB_SHOWPROJABSDLG, m_cmbShowProjAbsDlg);
}


BEGIN_MESSAGE_MAP(CMyPropertyPage6, CMFCPropertyPage)
	ON_CBN_SELCHANGE(IDC_CMB_SHOWPROJABSDLG, &CMyPropertyPage6::OnCbnSelchangeCmbShowprojabsdlg)
	ON_CBN_SELCHANGE(IDC_CMB_SHOWMMDLG, &CMyPropertyPage6::OnCbnSelchangeCmbShowmmdlg)
END_MESSAGE_MAP()


BOOL CMyPropertyPage6::OnInitDialog()
{

	// TODO:  Add extra initialization here
	CMFCPropertyPage::OnInitDialog();
	CPropertySheet* pSheet = STATIC_DOWNCAST(CPropertySheet, GetParent());
	CMyPropertySheet* pmySheet = DYNAMIC_DOWNCAST(CMyPropertySheet, pSheet);
	pmySheet->m_bPage6 = pmySheet->ModelToUi(6);
	m_cmbShowProjMMDlg.SetCurSel(0);
	m_cmbShowProjAbsDlg.SetCurSel(0);

	return TRUE;  // return TRUE unless you set the focus to a control
				  // EXCEPTION: OCX Property Pages should return FALSE
}

BOOL CMyPropertyPage6::OnSetActive()
{
	CPropertySheet* pSheet = STATIC_DOWNCAST(CPropertySheet, GetParent());
	CMyPropertySheet* pmySheet = DYNAMIC_DOWNCAST(CMyPropertySheet, pSheet);
	GetWindowText(pmySheet->pStr);

	return CPropertyPage::OnSetActive();
}

void CMyPropertyPage6::OnCbnSelchangeCmbShowprojabsdlg()
{
	CString s;
	int i = m_cmbShowProjAbsDlg.GetCurSel();
	m_cmbShowProjAbsDlg.GetLBText(i, s);
	if (s.Compare(_T("Assign From Projection")) == 1)
		m_ProjAbs = 1;
	else if (s.Compare(_T("Ignore Absence")) == 1)
		m_ProjAbs = 0;
	else if (s.Compare(_T("Skip File")) == 1)
		m_ProjAbs = 2;
}


void CMyPropertyPage6::OnCbnSelchangeCmbShowmmdlg()
{
	CString s;
	int i = m_cmbShowProjMMDlg.GetCurSel();
	m_cmbShowProjMMDlg.GetLBText(i, s);
	if (s.Compare(_T("Reproject")) == 1)
		m_ProjMisMatch = 1;
	else if (s.Compare(_T("Ignore Mismatch")) == 1)
		m_ProjMisMatch = 0;
	else if (s.Compare(_T("Skip File")) == 1)
		m_ProjMisMatch = 2;
}


