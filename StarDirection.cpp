// StarDirection.cpp : implementation file
//

#include "stdafx.h"
#include "Resource.h"
#include "StarDirection.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CStarDirection dialog


CStarDirection::CStarDirection(CWnd* pParent /*=NULL*/)
	: CDialog(CStarDirection::IDD, pParent)
{
	m_bNorthWest = FALSE;
	m_bNorthEast = TRUE;
	m_bSouthWest = FALSE;
	m_bSouthEast = FALSE;
	m_direction = 0;
	//{{AFX_DATA_INIT(CStarDirection)
	m_bCurvature = FALSE;
	m_bRefraction = FALSE;
	m_sCurrections = _T("");
	//}}AFX_DATA_INIT
}


void CStarDirection::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CStarDirection)
	DDX_Control(pDX, IDC_STATIC_STARDIR, m_StarDirCtrl);
	DDX_Control(pDX, IDC_STATIC_CORS, m_sCorrectionsCtrl);
	DDX_Control(pDX, IDC_CHECK_REF, m_bRefractionCtrl);
	DDX_Control(pDX, IDC_CHECK_CURV, m_bCurvatureCtrl);
	DDX_Check(pDX, IDC_CHECK_CURV, m_bCurvature);
	DDX_Check(pDX, IDC_CHECK_REF, m_bRefraction);
	DDX_Text(pDX, IDC_STATIC_CORS, m_sCurrections);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CStarDirection, CDialog)
	//{{AFX_MSG_MAP(CStarDirection)
	ON_BN_CLICKED(IDC_RADIO_NE, OnRadioNe)
	ON_BN_CLICKED(IDC_RADIO_NW, OnRadioNw)
	ON_BN_CLICKED(IDC_RADIO_SE, OnRadioSe)
	ON_BN_CLICKED(IDC_RADIO_SW, OnRadioSw)
	ON_WM_PAINT()
	ON_WM_LBUTTONDBLCLK()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CStarDirection message handlers

void CStarDirection::OnRadioNe() 
{
	m_direction = 0;// north east
	m_bSouthWest = FALSE;
	m_bSouthEast = FALSE;
	m_bNorthWest = FALSE;
	m_bNorthEast = TRUE;
	m_txtDirection.Format(IDS_NE);
	InvalidateRect(&m_StarRect);
	UpdateData();
	
}

void CStarDirection::OnRadioNw() 
{
	m_direction = 3;// north west
	m_bSouthWest = FALSE;
	m_bSouthEast = FALSE;
	m_bNorthWest = TRUE;
	m_bNorthEast = FALSE;
	m_txtDirection.Format(IDS_NW);
	InvalidateRect(&m_StarRect);
	UpdateData();
	
}

void CStarDirection::OnRadioSe() 
{
	m_direction = 1;// south east
	m_bSouthWest = FALSE;
	m_bSouthEast = TRUE;
	m_bNorthWest = FALSE;
	m_bNorthEast = FALSE;
	m_txtDirection.Format(IDS_SE);
	InvalidateRect(&m_StarRect);
	UpdateData();
	
}

void CStarDirection::OnRadioSw() 
{
	m_direction = 2;// south west
	m_bSouthWest = TRUE;
	m_bSouthEast = FALSE;
	m_bNorthWest = FALSE;
	m_bNorthEast = FALSE;
	m_txtDirection.Format(IDS_SW);
	InvalidateRect(&m_StarRect);
	UpdateData();
	
}

BOOL CStarDirection::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	GetDlgItem (IDC_STATIC_STARDIR)->GetWindowRect(&m_StarRect);
	ScreenToClient (&m_StarRect);
	m_txtDirection.Format(IDS_NW);
	CheckDlgButton(IDC_RADIO_NE, m_bNorthEast);
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CStarDirection::OnPaint() 
{
	CPaintDC dc(this); // device context for painting
	CBrush brush;
	CBrush* oldbrush;
	
	// draw length and width
	int x1, y1, x2, y2;
	POINT pts[5];

	dc.SetBkColor (TRANSPARENT);
	x1 = m_StarRect.left + 15;
	y1 = y2 = (m_StarRect.top + m_StarRect.bottom) / 2;
    x2 = m_StarRect.right - 15;
	dc.MoveTo(x1, y1);
	dc.LineTo(x2, y2);// left to right line
	x1 = x2 = (m_StarRect.left + m_StarRect.right) / 2;
	y1 = m_StarRect.top + 15;
	y2 = m_StarRect.bottom - 15;
	dc.MoveTo(x1, y1);
	dc.LineTo(x2, y2);// top to bottom line
	brush.CreateSolidBrush(RGB(0, 0, 0));// yellow sun
	oldbrush = dc.SelectObject(&brush);
	if(m_bNorthEast)
	{
	pts[0].x = m_StarRect.right - 15;
	pts[0].y =  m_StarRect.top + 15;
    pts[1].x = pts[0].x - 15;
	pts[1].y = pts[0].y;
	pts[2].x = pts[0].x - 4;
	pts[2].y = pts[0].y + 8;
	pts[3].x = pts[0].x - 8;
	pts[3].y = pts[0].y - 4;
	pts[4].x = pts[0].x - 12;
	pts[4].y = pts[0].y + 8;


	}
	else if(m_bNorthWest)
	{
	pts[0].x = m_StarRect.left + 15;
	pts[0].y =  m_StarRect.top + 15;
    pts[1].x = pts[0].x + 15;
	pts[1].y = pts[0].y;
	pts[2].x = pts[0].x + 4;
	pts[2].y = pts[0].y + 8;
	pts[3].x = pts[0].x + 8;
	pts[3].y = pts[0].y - 4;
	pts[4].x = pts[0].x + 12;
	pts[4].y = pts[0].y + 8;
	}
	else if(m_bSouthEast)
	{	
	pts[0].x = m_StarRect.right - 15;
	pts[0].y =  m_StarRect.bottom - 15;
    pts[1].x = pts[0].x - 15;
	pts[1].y = pts[0].y;
	pts[2].x = pts[0].x - 4;
	pts[2].y = pts[0].y - 8;
	pts[3].x = pts[0].x - 8;
	pts[3].y = pts[0].y + 4;
	pts[4].x = pts[0].x - 12;
	pts[4].y = pts[0].y - 8;
	}
	else if(m_bSouthWest)
	{
	pts[0].x = m_StarRect.left + 15;
	pts[0].y =  m_StarRect.bottom - 15;
    pts[1].x = pts[0].x + 15;
	pts[1].y = pts[0].y;
	pts[2].x = pts[0].x + 4;
	pts[2].y = pts[0].y - 8;
	pts[3].x = pts[0].x + 8;
	pts[3].y = pts[0].y + 4;
	pts[4].x = pts[0].x + 12;
	pts[4].y = pts[0].y - 8;
	}
	dc.SetPolyFillMode(ALTERNATE);
	dc.Polygon(pts, 5);
	dc.SelectObject(oldbrush);
	brush.DeleteObject();
}

void CStarDirection::SetDirection(int direction)
{
	m_direction = direction;
	switch(direction)
	{
	case 0:
		m_bNorthEast = TRUE;
		break;
	case 1:
		m_bSouthEast = TRUE;
		break;
	case 2:
		m_bSouthWest = TRUE;
		break;
	case 3:
		m_bNorthWest = TRUE;
	}
	InvalidateRect(&m_StarRect);
	UpdateData();
}

CString CStarDirection::GetDirection()
{
	return m_txtDirection;
}


void CStarDirection::OnLButtonDblClk(UINT nFlags, CPoint point) 
{
	int x = (m_StarRect.left + m_StarRect.right) / 2;
	int y = (m_StarRect.top + m_StarRect.bottom) / 2;

	if(point.x < x && point.y < y)
		OnRadioNw();
	else if(point.x < x && point.y > y)
		OnRadioSw();
	else if(point.x > x && point.y < y)
		OnRadioNe();
	else if(point.x > x && point.y > y)
		OnRadioSe();
	
	CheckDlgButton(IDC_RADIO_NE, m_bNorthEast);
	CheckDlgButton(IDC_RADIO_NW, m_bNorthWest);
	CheckDlgButton(IDC_RADIO_SE, m_bSouthEast);
	CheckDlgButton(IDC_RADIO_SW, m_bSouthWest);

	CDialog::OnLButtonDblClk(nFlags, point);
}
