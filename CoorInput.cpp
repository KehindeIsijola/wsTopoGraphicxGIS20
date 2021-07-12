// CoorInput.cpp : implementation file
//

#include "stdafx.h"
#include "TopoGraphicxGIS.h"
#include "CoorInput.h"
#include "afxdialogex.h"
#include "tpms\dms.h"


// CCoorInput dialog

IMPLEMENT_DYNAMIC(CCoorInput, CDialogEx)

CCoorInput::CCoorInput(CDMap *map /*NULL*/, long ShapefileType /*=0*/, CWnd* pParent /*=NULL*/)
	: CDialogEx(CCoorInput::IDD, pParent)
    , m_XorLon(_T(""))
    , m_YorLat(_T(""))
    , m_Message(0)
	, m_nProjectionType(0)
	, m_intExtents(20.0)
	, m_ZoomTo(FALSE)
{
	Create(IDD, pParent);
	_map = map;
	m_ShapefileType = ShapefileType;
	ArrayP3d.RemoveAll();
	m_bPickPonit = FALSE;
}

CCoorInput::~CCoorInput()
{
}

void CCoorInput::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_EDIT_EAST, m_XorLonCtrl);
	DDX_Control(pDX, IDC_EDIT_NORTH, m_YorLatCtrl);
	DDX_Control(pDX, IDC_CHK_ZOOMTO, m_ZoomToCtrl);
	DDX_Control(pDX, IDC_EDIT_EXTENTS, m_intExtentsCtrl);
	DDX_Control(pDX, IDC_STATIC_SERIAL, m_Serial);
	DDX_Text(pDX, IDC_EDIT_EAST, m_XorLon);
	DDV_MaxChars(pDX, m_XorLon, 20);
	DDX_Text(pDX, IDC_EDIT_NORTH, m_YorLat);
	DDV_MaxChars(pDX, m_YorLat, 20);
	DDX_Check(pDX, IDC_CHK_ZOOMTO, m_ZoomTo);
	DDX_Text(pDX, IDC_EDIT_EXTENTS, m_intExtents);
	DDV_MinMaxDouble(pDX, m_intExtents, 0.0, 1000000.00);
}


BEGIN_MESSAGE_MAP(CCoorInput, CDialogEx)
    ON_EN_CHANGE(IDC_EDIT_EAST, &CCoorInput::OnEnChangeEditEast)
    ON_EN_CHANGE(IDC_EDIT_NORTH, &CCoorInput::OnEnChangeEditNorth)
	ON_WM_KILLFOCUS()
	ON_WM_CANCELMODE()
	ON_WM_SHOWWINDOW()
	ON_BN_CLICKED(ID_APPLY_NOW, &CCoorInput::OnApplyNow)
    ON_BN_CLICKED(IDC_CHK_ZOOMTO, &CCoorInput::OnBnClickedZoomTo)
    ON_BN_CLICKED(IDC_BTN_HIDE, &CCoorInput::OnBnClickedPickPoint)
	ON_EN_CHANGE(IDC_EDIT_EXTENTS, &CCoorInput::OnEnChangeEditExtents)
	ON_BN_CLICKED(IDC_BTN_ADD, &CCoorInput::OnBnClickedBtnAdd)
END_MESSAGE_MAP()


// CCoorInput message handlers


void CCoorInput::OnEnChangeEditEast()
    {
    UpdateData();
    }


void CCoorInput::OnEnChangeEditNorth()
    {
     UpdateData();
    }
void CCoorInput::PostNcDestroy() 
{
	// TODO: Add your specialized code here and/or call the base class
	delete this;
	CDialog::PostNcDestroy();
}
void CCoorInput::OnCancelMode() 
{
	
	DestroyWindow();
	
}
void CCoorInput::OnShowWindow(BOOL bShow, UINT nStatus) 
{
	if(nStatus == SW_PARENTOPENING)
		ShowWindow(SW_SHOWNORMAL);
	else if(nStatus == SW_PARENTCLOSING)
		ShowWindow(SW_SHOWMINIMIZED);
	else
		CDialog::OnShowWindow(bShow, nStatus);
	// TODO: Add your message handler code here
	
}

void CCoorInput::OnKillFocus(CWnd* pNewWnd) 
{
	CDialog::OnKillFocus(pNewWnd);	
}

void CCoorInput::OnApplyNow() 
{
	CDms Lon(m_XorLon);
	CDms Lat(m_YorLat);

	if (m_ZoomTo)
	{
		_map->SetGeographicExtents2(Lon.degrees,Lat.degrees, (double)m_intExtents);
	}
	else
	{
		if (m_Message != 0)
		{
			if(ArrayP3d.GetCount() != 0)
			     m_pParentWnd->SendMessage(m_Message,WPARAM(m_nProjectionType), (LPARAM)(CPoint3d*)&ArrayP3d);
		}

	}
}
void CCoorInput::SetMessage(UINT message)
    {
        m_Message = message;
    }

void CCoorInput::SetValues(CPoint3d &p3d)
        {
        CString x, y;
        x.Format(_T("%f"), p3d.xx);
        y.Format(_T("%f"), p3d.yy);
        m_XorLonCtrl.SetWindowText(x);
        m_YorLatCtrl.SetWindowText(y);
        }

 
void CCoorInput::OnBnClickedZoomTo()
    {
         UpdateData();
         if(m_ZoomToCtrl.GetCheck())
             SetMessage(ID_ZOOM_TOPOINT);
         else
             SetMessage(WM_USER_POINTPLOTTING);

    }


void CCoorInput::OnBnClickedPickPoint()
{
	m_bPickPonit = TRUE;
	ShowWindow(SW_HIDE);
	// TODO: Add your control notification handler code here
}


BOOL CCoorInput::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  Add extra initialization here
	m_spinExtents.SetRange(0, 1000000);
	m_spinExtents.SetPos(20);
	return TRUE;  // return TRUE unless you set the focus to a control
				  // EXCEPTION: OCX Property Pages should return FALSE
}


void CCoorInput::OnEnChangeEditExtents()
{
	UpdateData();
	// TODO:  Add your control notification handler code here
}


void CCoorInput::OnBnClickedBtnAdd()
{
	CDms Lon(m_XorLon);
	CDms Lat(m_YorLat);
	CPoint3d p3d;
	p3d.xx = Lon.degrees;
	p3d.yy = Lat.degrees;
	ArrayP3d.Add(p3d);
	CString str; str.Format(_T("Points Size: %s"), ArrayP3d.GetCount());
	m_Serial.SetWindowText(str);
}
