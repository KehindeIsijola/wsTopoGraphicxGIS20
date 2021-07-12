// CSatelliteStation.cpp : implementation file
//

#include "stdafx.h"
#include "TopoGraphicxGIS.h"
#include "CSatelliteStation.h"
#include "afxdialogex.h"


// CSatelliteStation dialog

IMPLEMENT_DYNAMIC(CSatelliteStation, CDialogEx)

CSatelliteStation::CSatelliteStation(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_DIALOG_SATPOINT, pParent)
	, m_Ae(0)
	, m_An(0)
	, m_Be(0)
	, m_Bn(0)
	, m_Ce(0)
	, m_a(0)
	, m_b(0)
	, m_Cn(0)
{

	m_AngleB = 0.0;
	m_AngleA = 0.0;
}

CSatelliteStation::~CSatelliteStation()
{
}

void CSatelliteStation::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_EDIT_AE, m_AeCtrl);
	DDX_Text(pDX, IDC_EDIT_AE, m_Ae);
	DDX_Control(pDX, IDC_EDIT_AN, m_AnCtrl);
	DDX_Text(pDX, IDC_EDIT_AN, m_An);
	DDX_Control(pDX, IDC_EDIT_BE, m_BeCtrl);
	DDX_Text(pDX, IDC_EDIT_BE, m_Be);
	DDX_Text(pDX, IDC_EDIT_BN, m_Bn);
	DDX_Control(pDX, IDC_EDIT_BN, m_BnCtrl);
	DDX_Control(pDX, IDC_EDIT_CE, m_CeCtrl);
	DDX_Text(pDX, IDC_EDIT_CE, m_Ce);
	DDX_Control(pDX, IDC_EDIT_AC, m_aCtrl);
	DDX_Text(pDX, IDC_EDIT_AC, m_a);
	DDX_Control(pDX, IDC_EDIT_BC, m_bCtrl);
	DDX_Text(pDX, IDC_EDIT_BC, m_b);
	DDX_Control(pDX, IDC_EDIT_CN, m_CnCtrl);
	DDX_Text(pDX, IDC_EDIT_CN, m_Cn);
}


BEGIN_MESSAGE_MAP(CSatelliteStation, CDialogEx)
	ON_WM_PAINT()
	ON_EN_CHANGE(IDC_EDIT_AN, &CSatelliteStation::OnEnChangeEditAn)
	ON_EN_CHANGE(IDC_EDIT_AE, &CSatelliteStation::OnEnChangeEditAe)
	ON_EN_CHANGE(IDC_EDIT_AC, &CSatelliteStation::OnEnChangeEditAc)
	ON_EN_CHANGE(IDC_EDIT_BN, &CSatelliteStation::OnEnChangeEditBn)
	ON_EN_CHANGE(IDC_EDIT_BE, &CSatelliteStation::OnEnChangeEditBe)
	ON_EN_CHANGE(IDC_EDIT_BC, &CSatelliteStation::OnEnChangeEditBc)
	ON_EN_CHANGE(IDC_EDIT_CN, &CSatelliteStation::OnEnChangeEditCn)
	ON_EN_CHANGE(IDC_EDIT_CE, &CSatelliteStation::OnEnChangeEditCe)
END_MESSAGE_MAP()


// CSatelliteStation message handlers


BOOL CSatelliteStation::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO: Add extra initialization here
	m_bCtrl.SetFocus();
	return FALSE;  // return TRUE unless you set the focus to a control
				  // EXCEPTION: OCX Property Pages should return FALSE
}


void CSatelliteStation::OnPaint()
{
	CPaintDC dc(this); // device context for painting

	// draw length and width
	CRect m_DrmRect;
	GetDlgItem(IDC_STATIC_DRM)->GetWindowRect(&m_DrmRect);
	ScreenToClient(&m_DrmRect);	dc.SetBkColor(TRANSPARENT);
	CPoint* points = new CPoint[5];
	points[0].x = m_DrmRect.right - 20;
	points[0].y = (m_DrmRect.bottom + m_DrmRect.top) / 2;
	points[1].x = m_DrmRect.left + 20;
	points[1].y = (m_DrmRect.bottom + m_DrmRect.top) / 2;
	points[2].x = m_DrmRect.right - 20;
	points[2].y = m_DrmRect.top + 20;
	points[3].x = points[0].x;
	points[3].y = points[0].y;
	points[4].x = m_DrmRect.left + 20;
	points[4].y = m_DrmRect.bottom - 20;
	dc.Polyline(points, 5);
	CFont* oldfont;
	oldfont = (CFont*)dc.SelectStockObject(SYSTEM_FONT);

	dc.TextOut(points[0].x, points[0].y, _T("B"));
	dc.TextOut(points[1].x, points[1].y, _T("A"));
	dc.TextOut(points[2].x, points[2].y, _T("C"));
	dc.SelectObject(oldfont);
	delete[] points;

	// Do not call CDialog::OnPaint() for painting messages
}


void CSatelliteStation::OnEnChangeEditAn()
{
	UpdateData();
	double dn, de;
	dn = m_Bn - m_An;
	de = m_Be - m_Ae;
	m_a = sqrt(dn * dn + de * de);
	PointC();

	// TODO:  Add your control notification handler code here
}


void CSatelliteStation::OnEnChangeEditAe()
{
	UpdateData();
	double dn, de;
	dn = m_Bn - m_An;
	de = m_Be - m_Ae;
	m_a = sqrt(dn*dn + de * de);
	PointC();
	// TODO:  Add your control notification handler code here
}


void CSatelliteStation::OnEnChangeEditAc()
{
	// TODO:  If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialogEx::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.

	// TODO:  Add your control notification handler code here
}


void CSatelliteStation::OnEnChangeEditBn()
{
	UpdateData();
	double dn, de;
	dn = m_Bn - m_An;
	de = m_Be - m_Ae;
	// distance A - B
	m_c = sqrt(dn * dn + de * de);
	PointC();
	// TODO:  Add your control notification handler code here
}


void CSatelliteStation::OnEnChangeEditBe()
{
	UpdateData();

	double dn, de;
	dn = m_Bn - m_An;
	de = m_Be - m_Ae;
	// distance A - B
	m_c = sqrt(dn * dn + de * de);
	PointC();

	// TODO:  Add your control notification handler code here
}


void CSatelliteStation::OnEnChangeEditBc()
{
	UpdateData();
	// angle A
	m_AngleA = acos((pow(m_b, 2.0) + pow(m_c, 2.0) - pow(m_a, 2.0)) / 2.0 * m_b*m_c);
	PointC();
	// TODO:  Add your control notification handler code here
}


void CSatelliteStation::OnEnChangeEditCn()
{
	// TODO:  If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialogEx::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.

	// TODO:  Add your control notification handler code here
}


void CSatelliteStation::OnEnChangeEditCe()
{
	// TODO:  If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialogEx::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.

	// TODO:  Add your control notification handler code here
}


// Compute PointC
void CSatelliteStation::PointC()
{
	double cotA, cotB;
	cotA = 1.0 / tan(m_AngleA);
	cotB = 1.0 / tan(m_AngleB);
	m_Ce = m_Ae * cotB + m_Be * cotA + (m_An - m_Bn) / (cotA + cotB);
	m_Cn = m_An * cotB + m_Bn * cotA + (m_Ae - m_Be) / (cotA + cotB);
	UpdateData(FALSE);
}
