// SatStation.cpp : implementation file
//

#include "stdafx.h"
#include "Resource.h"
#include "..\tpms\tpms.h"
#include "..\tpms\resource.h"
#include "SatStation.h"
#include <cmath>


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CSatStation dialog


CSatStation::CSatStation(CWnd* pParent /*=NULL*/)
	: CDialog(CSatStation::IDD, pParent)
{
	//{{AFX_DATA_INIT(CSatStation)
	m_Ae = _T("");
	m_An = _T("");
	m_Be = _T("");
	m_Bn = _T("");
	m_Ce = _T("");
	m_Cn = _T("");
	m_a = _T("0");
	m_b = _T("0");
	m_StaAC = _T("");
	m_StaAE = _T("");
	m_StaAN = _T("");
	m_StaBC = _T("");
	m_StaBE = _T("");
	m_StaBN = _T("");
	m_StaCE = _T("");
	m_StaCN = _T("");
	//}}AFX_DATA_INIT
}


void CSatStation::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CSatStation)
	DDX_Control(pDX, IDC_STATIC_A, m_StaACtrl);
	DDX_Control(pDX, IDC_EDIT_BC, m_bCtrl);
	DDX_Control(pDX, IDC_EDIT_AC, m_aCtrl);
	DDX_Control(pDX, IDC_EDIT_AN, m_AnCtrl);
	DDX_Control(pDX, IDC_EDIT_AE, m_AeCtrl);
	DDX_Text(pDX, IDC_EDIT_AE, m_Ae);
	DDX_Text(pDX, IDC_EDIT_AN, m_An);
	DDX_Control(pDX, IDC_EDIT_BN, m_BnCtrl);
	DDX_Control(pDX, IDC_EDIT_BE, m_BeCtrl);
	DDX_Text(pDX, IDC_EDIT_BE, m_Be);
	DDX_Text(pDX, IDC_EDIT_BN, m_Bn);
	DDX_Control(pDX, IDC_EDIT_CN, m_CnCtrl);
	DDX_Control(pDX, IDC_EDIT_CE, m_CeCtrl);
	DDX_Text(pDX, IDC_EDIT_CE, m_Ce);
	DDX_Text(pDX, IDC_EDIT_CN, m_Cn);
	DDX_Text(pDX, IDC_EDIT_BC, m_b);
	DDX_Text(pDX, IDC_EDIT_AC, m_a);
	DDX_Text(pDX, IDC_STATIC_AC, m_StaAC);
	DDX_Text(pDX, IDC_STATIC_AE, m_StaAE);
	DDX_Text(pDX, IDC_STATIC_AN, m_StaAN);
	DDX_Text(pDX, IDC_STATIC_BC, m_StaBC);
	DDX_Text(pDX, IDC_STATIC_BE, m_StaBE);
	DDX_Text(pDX, IDC_STATIC_BN, m_StaBN);
	DDX_Text(pDX, IDC_STATIC_CE, m_StaCE);
	DDX_Text(pDX, IDC_STATIC_CN, m_StaCN);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CSatStation, CDialog)
	//{{AFX_MSG_MAP(CSatStation)
	ON_EN_CHANGE(IDC_EDIT_AE, OnChangeEditAe)
	ON_EN_CHANGE(IDC_EDIT_AN, OnChangeEditAn)
	ON_EN_CHANGE(IDC_EDIT_BE, OnChangeEditBe)
	ON_EN_CHANGE(IDC_EDIT_BN, OnChangeEditBn)
	ON_WM_PAINT()
	ON_EN_CHANGE(IDC_EDIT_BC, OnChangeEditBc)
	ON_EN_CHANGE(IDC_EDIT_AC, OnChangeEditAc)
	ON_BN_CLICKED(IDC_BUTTON_HELP, OnButtonHelp)
	//}}AFX_MSG_MAP
	ON_BN_CLICKED(IDC_STATIC_A, OnBnClickedStaticA)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CSatStation message handlers

BOOL CSatStation::OnInitDialog() 
{
	m_StaAC.LoadString(IDS_ATOC);
	m_StaBC.LoadString(IDS_BTOC);
	m_StaAE.LoadString(IDS_EASTING_HEADER);
	m_StaAN.LoadString(IDS_NORTHING_HEADER);
	m_StaBE.LoadString(IDS_EASTING_HEADER);
	m_StaBN.LoadString(IDS_NORTHING_HEADER);
	m_StaCE.LoadString(IDS_EASTING_HEADER);
	m_StaCN.LoadString(IDS_NORTHING_HEADER);
	CString s;
	s.LoadString(IDS_SATTELITE_ENTRY);
	SetWindowText(s);
	s.LoadString(IDS_SAT_DGM);
	((CButton*)GetDlgItem(IDC_STATIC_DRM))->SetWindowText(s);
	s.LoadString(IDS_STATION_A);
	((CButton*)GetDlgItem(IDC_STATIC_A))->SetWindowText(s);
	s.LoadString(IDS_STATION_B);
	((CButton*)GetDlgItem(IDC_STATIC_B))->SetWindowText(s);
	s.LoadString(IDS_STATION_C);
	((CButton*)GetDlgItem(IDC_STATIC_C))->SetWindowText(s);
	CDialog::OnInitDialog();
	GetDlgItem (IDC_STATIC_DRM)->GetWindowRect(&m_DrmRect);
	ScreenToClient (&m_DrmRect);
	
	// TODO: Add extra initialization here
	m_bCtrl.SetFocus();
	return FALSE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CSatStation::OnChangeEditAe() 
{
	UpdateData();	
	double dn, de;
	dn = s2d(m_Bn) - s2d(m_An);
	de = s2d(m_Be) - s2d(m_Ae);
	m_a.Format(_T("%f"), sqrt(dn*dn + de * de));
	m_a.TrimLeft();
	m_a.TrimRight();
	PointC();
	// TODO: Add your control notification handler code here
	
}

void CSatStation::OnChangeEditAn() 
{
	UpdateData();	
	double dn, de;
	dn = s2d(m_Bn) - s2d(m_An);
	de = s2d(m_Be) - s2d(m_Ae);
	m_a.Format(_T("%f"), sqrt(dn * dn + de * de));
	m_a.TrimLeft();
	m_a.TrimRight();
	PointC();
	
	// TODO: Add your control notification handler code here
	
}

void CSatStation::OnChangeEditBe() 
{
	UpdateData();
	
	double dn, de;
	dn = s2d(m_Bn) - s2d(m_An);
	de = s2d(m_Be) - s2d(m_Ae);
	// distance A - B
	m_a.Format(_T("%f"), sqrt(dn * dn + de * de));
	m_a.TrimLeft();
	m_a.TrimRight();
	PointC();
	
	// TODO: Add your control notification handler code here
	
}

void CSatStation::OnChangeEditBn() 
{
	UpdateData();
	double dn, de;
	dn = s2d(m_Bn) - s2d(m_An);
	de = s2d(m_Be) - s2d(m_Ae);
	// distance A - B
	m_a.Format(_T("%f"), sqrt(dn * dn + de * de));
	m_a.TrimLeft();
	m_a.TrimRight();
	PointC();
	
	// TODO: Add your control notification handler code here
	
}

void CSatStation::OnChangeEditBc() 
{
	UpdateData();
	// angle A
	m_AngleA = acos((pow(s2d(m_b), 2.0) + pow(s2d(m_c), 2.0) - pow(s2d(m_a), 2.0)) / 2.0 * s2d(m_b)*s2d(m_c)); 
	PointC();
	// TODO: Add your control notification handler code here
	
}

void CSatStation::OnChangeEditAc() 
{
	UpdateData();	
	// angle B
	m_AngleB = acos((pow(s2d(m_a), 2.0) + pow(s2d(m_c), 2.0) - pow(s2d(m_b), 2.0)) / 2.0 * s2d(m_a)*s2d(m_c));
	PointC();
	// TODO: Add your control notification handler code here
	
}

void CSatStation::OnPaint() 
{
	CPaintDC dc(this); // device context for painting
	
	// draw length and width
	dc.SetBkColor (TRANSPARENT);
	CPoint* points = new CPoint[5];
    points[0].x = m_DrmRect.right - 20;
	points[0].y = (m_DrmRect.bottom + m_DrmRect.top)/2;
	points[1].x = m_DrmRect.left + 20;
	points[1].y = (m_DrmRect.bottom + m_DrmRect.top)/2;
	points[2].x = m_DrmRect.right - 20;
	points[2].y = m_DrmRect.top + 20;
    points[3].x = points[0].x;
	points[3].y = points[0].y;
    points[4].x = m_DrmRect.left + 20;
	points[4].y = m_DrmRect.bottom - 20;
	dc.Polyline(points, 5);
	CFont* oldfont;
	oldfont = (CFont*)dc.SelectStockObject(SYSTEM_FONT);

	dc.TextOut(points[0].x, points[0].y, "B");
 	dc.TextOut(points[1].x, points[1].y, "A");
	dc.TextOut(points[2].x, points[2].y, "C");
	dc.SelectObject(oldfont);
	delete[] points;
	
	// Do not call CDialog::OnPaint() for painting messages
}


void CSatStation::PointC()
{
	double ce, cn, cotA, cotB;
	cotA = 1.0 / tan(m_AngleA);
	cotB = 1.0 / tan(m_AngleB);
	ce = s2d(m_Ae) * cotB + s2d(m_Be) * cotA + (s2d(m_An) - s2d(m_Bn))/(cotA + cotB);
	cn = s2d(m_An) * cotB + s2d(m_Bn) * cotA + (s2d(m_Ae) - s2d(m_Be))/(cotA + cotB);
	m_Ce.Format(_T("%f"), ce);
	m_Ce.TrimLeft();
	m_Ce.TrimRight();
	m_Cn.Format(_T("%f"), cn);
	m_Cn.TrimLeft();
	m_Cn.TrimRight();
	UpdateData(FALSE);
}

void CSatStation::OnButtonHelp() 
{
	::HtmlHelp(NULL, 	
		_T("Help\\TopoPlan.chm::/afx_satstation.htm"),
		HH_DISPLAY_TOPIC,
		0);
	
}

void CSatStation::OnBnClickedStaticA()
{
	// TODO: Add your control notification handler code here
}
