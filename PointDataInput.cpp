// PointDataInput.cpp : implementation file
//

#include "stdafx.h"
#include "TopoGraphicxGIS.h"
#include "PointDataInput.h"
#include "afxdialogex.h"
#include "tpms\dms.h"


// CPointDataInput dialog

IMPLEMENT_DYNAMIC(CPointDataInput, CDialogEx)

CPointDataInput::CPointDataInput(CDMap *map /*NULL*/, long ShapefileType /*=0*/, CWnd* pParent /*=NULL*/)
	: CDialogEx(IDD_DLG_PTINPUT, pParent)
	, m_bZoomTo(0)
	, m_XLonEast(_T(""))
	, m_YLatNorth(_T(""))
	, m_dblExtents(0)
{
	Create(IDD_DLG_PTINPUT, pParent);
	_map = map;
	m_ShapefileType = ShapefileType;
	ArrayP3d.RemoveAll();
	m_bPickPonit = FALSE;

}

CPointDataInput::~CPointDataInput()
{
}

void CPointDataInput::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_CHK_ZOOMTO, m_ZoomToCtrl);
	DDX_Check(pDX, IDC_CHK_ZOOMTO, m_bZoomTo);
	DDX_Control(pDX, IDC_EDIT_EAST, m_editEastCtrl);
	DDX_Text(pDX, IDC_EDIT_EAST, m_XLonEast);
	DDV_MaxChars(pDX, m_XLonEast, 20);
	DDX_Control(pDX, IDC_EDIT_NORTH, m_editNorthCtrl);
	DDX_Text(pDX, IDC_EDIT_NORTH, m_YLatNorth);
	DDV_MaxChars(pDX, m_YLatNorth, 20);
	DDX_Control(pDX, IDC_STATIC_SERIAL, m_Serial);
	DDX_Control(pDX, IDC_EDIT_EXTENTS, m_editExtentsCtrl);
	DDX_Text(pDX, IDC_EDIT_EXTENTS, m_dblExtents);
	DDV_MinMaxDouble(pDX, m_dblExtents, 0, 1000000);
	DDX_Control(pDX, IDC_SPIN_EXTENTS, m_spinExtentsCtrl);
}


BEGIN_MESSAGE_MAP(CPointDataInput, CDialogEx)
	ON_EN_CHANGE(IDC_EDIT_EAST, &CPointDataInput::OnEnChangeEditEast)
	ON_EN_CHANGE(IDC_EDIT_NORTH, &CPointDataInput::OnEnChangeEditNorth)
	ON_EN_CHANGE(IDC_EDIT_EXTENTS, &CPointDataInput::OnEnChangeEditExtents)
	ON_BN_CLICKED(IDC_CHK_ZOOMTO, &CPointDataInput::OnBnClickedChkZoomto)
	ON_BN_CLICKED(IDC_BTN_ADD, &CPointDataInput::OnBnClickedBtnAdd)
	ON_BN_CLICKED(IDC_BTN_HIDE, &CPointDataInput::OnBnClickedBtnHide)
	ON_BN_CLICKED(IDOK, &CPointDataInput::OnBnClickedOk)
	ON_BN_CLICKED(ID_APPLY_NOW, &CPointDataInput::OnBnClickedApplyNow)
	ON_WM_CANCELMODE()
	ON_WM_DESTROY()
//	ON_WM_SETFOCUS()
	ON_WM_SHOWWINDOW()
END_MESSAGE_MAP()


// CPointDataInput message handlers


void CPointDataInput::OnEnChangeEditEast()
{
	//UpdateData();
}


void CPointDataInput::OnEnChangeEditNorth()
{
	//UpdateData();
}


void CPointDataInput::OnEnChangeEditExtents()
{
	//UpdateData();
}


void CPointDataInput::OnBnClickedChkZoomto()
{
	//UpdateData();
	m_bZoomTo = m_ZoomToCtrl.GetCheck();
	if (m_bZoomTo)
		SetMessage(ID_ZOOM_TOPOINT);
	else
		SetMessage(WM_USER_POINTPLOTTING);
}


void CPointDataInput::OnBnClickedBtnAdd()
{
	CString strEast, strNorth, str;
	m_editEastCtrl.GetWindowText(strEast);
	m_editNorthCtrl.GetWindowText(strNorth);
	CDms Lon(strEast);
	CDms Lat(strNorth);
	CPoint3d p3d;
	p3d.xx = Lon.degrees;
	p3d.yy = Lat.degrees;
	ArrayP3d.Add(p3d);
    str.Format(_T("Points Size: %s"), ArrayP3d.GetCount());
	m_Serial.SetWindowText(str);
}


void CPointDataInput::OnBnClickedBtnHide()
{
	m_bPickPonit = TRUE;
	ShowWindow(SW_HIDE);
}


void CPointDataInput::OnBnClickedOk()
{
	// TODO: Add your control notification handler code here
	CDialogEx::OnOK();
}


void CPointDataInput::OnBnClickedApplyNow()
{
	CDms Lon(m_XLonEast);
	CDms Lat(m_YLatNorth);

	if (m_bZoomTo)
	{
		_map->SetGeographicExtents2(Lon.degrees, Lat.degrees, (double)m_dblExtents);
	}
	else
	{
		if (m_Message != 0)
		{
			if (ArrayP3d.GetCount() != 0)
				m_pParentWnd->SendMessage(m_Message, WPARAM(m_nProjectionType), (LPARAM)(CPoint3d*)&ArrayP3d);
		}

	}
}


BOOL CPointDataInput::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	m_spinExtentsCtrl.SetRange(0, 1000000);
	m_spinExtentsCtrl.SetPos(20);
	CString str;
	str.Format(_T("Points Size: %s"), ArrayP3d.GetCount());
	m_Serial.SetWindowText(str);

	return TRUE;  // return TRUE unless you set the focus to a control
				  // EXCEPTION: OCX Property Pages should return FALSE
}


void CPointDataInput::OnOK()
{
	// TODO: Add your specialized code here and/or call the base class
	OnBnClickedApplyNow();
	CDialogEx::OnOK();
}

void CPointDataInput::SetMessage(UINT message)
{
	m_Message = message;
}
void CPointDataInput::SetValues(CPoint3d &p3d)
{
	CString x, y;
	x.Format(_T("%f"), p3d.xx);
	y.Format(_T("%f"), p3d.yy);
	m_editEastCtrl.SetWindowText(x);
	m_editNorthCtrl.SetWindowText(y);
}


void CPointDataInput::OnCancel()
{

	DestroyWindow();
//	CDialogEx::OnCancel();
}


void CPointDataInput::PostNcDestroy()
{
	delete this;
	CDialog::PostNcDestroy();
}


void CPointDataInput::OnCancelMode()
{
	DestroyWindow();
//	CDialogEx::OnCancelMode();

	// TODO: Add your message handler code here
}


void CPointDataInput::OnDestroy()
{
	CDialogEx::OnDestroy();

	// TODO: Add your message handler code here
}


//void CPointDataInput::OnSetFocus(CWnd* pOldWnd)
//{
//	CDialogEx::OnSetFocus(pOldWnd);
//
//	// TODO: Add your message handler code here
//}


void CPointDataInput::OnShowWindow(BOOL bShow, UINT nStatus)
{
	if (nStatus == SW_PARENTOPENING)
		ShowWindow(SW_SHOWNORMAL);
	else if (nStatus == SW_PARENTCLOSING)
		ShowWindow(SW_SHOWMINIMIZED);
	else
		CDialog::OnShowWindow(bShow, nStatus);

}
