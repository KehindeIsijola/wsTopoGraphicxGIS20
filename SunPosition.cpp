// SunPosition.cpp : implementation file
//

#include "stdafx.h"
#include "Resource.h"
#include "SunPosition.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CSunPosition property page

IMPLEMENT_DYNCREATE(CSunPosition, CPropertyPage)

CSunPosition::CSunPosition() : CPropertyPage(CSunPosition::IDD)
{
	//{{AFX_DATA_INIT(CSunPosition)
	m_bUpperRight = FALSE;
	m_bUpperLeft = FALSE;
	m_bMean = FALSE;
	m_bCentre = FALSE;
	m_bLowerRight = FALSE;
	m_bLowerLeft = FALSE;
	m_bFr = FALSE;
	m_bFl = FALSE;
	//}}AFX_DATA_INIT
	m_SDtoAlt = 0;
	m_SDtoHor = 0;
}

CSunPosition::~CSunPosition()
{
}

void CSunPosition::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CSunPosition)
/*	DDX_Control(pDX, IDC_CHK_CENTRE, m_bCentrCtrl);
	DDX_Control(pDX, IDC_CHK_FLO, m_bFlCtrl);
	DDX_Control(pDX, IDC_CHK_FRO, m_bFrCtrl);
	DDX_Control(pDX, IDC_CHK_LL, m_LowerLeftCtrl);
	DDX_Control(pDX, IDC_CHK_LR, m_LowerRightCtrl);
	DDX_Control(pDX, IDC_CHK_MEAN, m_MeanCtrl);
	DDX_Control(pDX, IDC_CHK_UL, m_UpperLeftCtrl);
	DDX_Control(pDX, IDC_CHK_UR, m_UpperRightCtrl);*/
	DDX_Control(pDX, IDC_STATIC_SUNPOS, m_StaticSunPos);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CSunPosition, CPropertyPage)
	//{{AFX_MSG_MAP(CSunPosition)
	ON_BN_CLICKED(IDC_CHK_UR, OnChkUr)
	ON_BN_CLICKED(IDC_CHK_UL, OnChkUl)
	ON_BN_CLICKED(IDC_CHK_MEAN, OnChkMean)
	ON_BN_CLICKED(IDC_CHK_LR, OnChkLr)
	ON_BN_CLICKED(IDC_CHK_LL, OnChkLl)
	ON_BN_CLICKED(IDC_CHK_FRO, OnChkFro)
	ON_BN_CLICKED(IDC_CHK_FLO, OnChkFlo)
	ON_WM_PAINT()
	ON_BN_CLICKED(IDC_CHK_CENTRE, OnChkCentre)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CSunPosition message handlers

void CSunPosition::OnChkUr() 
{// upper right quadrant
	m_SDtoAlt = -1.0;
	m_SDtoHor = -1.0;
	CheckButtons();
	if(m_bUpperRight = !m_bUpperRight)
	{
	//m_bUpperRight = FALSE;
	m_bUpperLeft = FALSE;
	m_bCentre = FALSE;
	m_bLowerRight = FALSE;
	m_bLowerLeft = FALSE;
	}
	CheckDlgButton(IDC_CHK_UR, m_bUpperRight);
	InvalidateRect(&m_SunRect);
	UpdateData();
}

void CSunPosition::OnChkUl() 
{// upper left quadrant
	m_SDtoAlt = -1.0;
	m_SDtoHor = +1.0;
	CheckButtons();
	if(m_bUpperLeft = !m_bUpperLeft)
	{
	m_bUpperRight = FALSE;
	//m_bUpperLeft = FALSE;
	m_bCentre = FALSE;
	m_bLowerRight = FALSE;
	m_bLowerLeft = FALSE;
}
	CheckDlgButton(IDC_CHK_UL, m_bUpperLeft);
	InvalidateRect(&m_SunRect);
	UpdateData();
	
}


void CSunPosition::OnChkLr() 
{// lower right quadrant
	m_SDtoAlt = 1.0;
	m_SDtoHor = -1.0;
	CheckButtons();
	if(m_bLowerRight = !m_bLowerRight)
	{
	m_bUpperRight = FALSE;
	m_bUpperLeft = FALSE;
	m_bCentre = FALSE;
	//m_bLowerRight = FALSE;
	m_bLowerLeft = FALSE;

	}
	CheckDlgButton(IDC_CHK_LR, m_bLowerRight);
	InvalidateRect(&m_SunRect);
	UpdateData();
	
}

void CSunPosition::OnChkLl() 
{// lower left quadrant
	m_SDtoAlt = 1.0;
	m_SDtoHor = 1.0;
	CheckButtons();
	if(m_bLowerLeft = !m_bLowerLeft)
	{
	m_bUpperRight = FALSE;
	m_bUpperLeft = FALSE;
	m_bCentre = FALSE;
	m_bLowerRight = FALSE;
//	m_bLowerLeft = FALSE;

	}
	CheckDlgButton(IDC_CHK_LL, m_bLowerLeft);
	InvalidateRect(&m_SunRect);
	UpdateData();
	
}

void CSunPosition::OnChkCentre() 
{
	m_SDtoAlt = 0.0;
	m_SDtoHor = 0.0;
	CheckButtons();
	if(m_bCentre = !m_bCentre)
	{
	m_bUpperRight = FALSE;
	m_bUpperLeft = FALSE;
//	m_bCentre = FALSE;
	m_bLowerRight = FALSE;
	m_bLowerLeft = FALSE;

	}
	CheckDlgButton(IDC_CHK_CENTRE, m_bCentre );
	InvalidateRect(&m_SunRect);
	UpdateData();
	
}

void CSunPosition::OnChkFro() 
{
	m_bFr = !m_bFr;
	m_Readingface = 1.0;
	CheckButtons(0);
	CheckDlgButton(IDC_CHK_FRO, m_bFr );
	if(m_bFr)
	{
		m_bFl = FALSE;
		m_bMean = FALSE;
	}
	
}

void CSunPosition::OnChkFlo() 
{
	// TODO: Add your control notification handler code here
	m_Readingface = -1.0;
	m_bFl = !m_bFl;
	CheckButtons(0);
	CheckDlgButton(IDC_CHK_FLO, m_bFl );
	if(m_bFl)
	{
		m_bFr = FALSE;
		m_bMean = FALSE;
	}
	
}

void CSunPosition::OnChkMean() 
{// centre quadrant
	m_Readingface = 0.0;
	m_bMean = !m_bMean;
	CheckButtons(0);
	CheckDlgButton(IDC_CHK_MEAN, m_bMean );
	if(m_bFl)
	{
		m_bFr = FALSE;
		m_bFl = FALSE;
	}
	
}

void CSunPosition::OnPaint() 
{
	CPaintDC dc(this); // device context for painting
	CBrush brush;
	CBrush* oldbrush;
	
	// draw length and width
	int x1, y1, x2, y2;
	dc.SetBkColor (TRANSPARENT);
	x1 = m_SunRect.left + 15;
	y1 = y2 = (m_SunRect.top + m_SunRect.bottom) / 2;
    x2 = m_SunRect.right - 15;
	dc.MoveTo(x1, y1);
	dc.LineTo(x2, y2);// left to right line
	x1 = x2 = (m_SunRect.left + m_SunRect.right) / 2;
	y1 = m_SunRect.top + 15;
	y2 = m_SunRect.bottom - 15;
	dc.MoveTo(x1, y1);
	dc.LineTo(x2, y2);// top to bottom line
	brush.CreateSolidBrush(RGB(255, 255, 0));// yellow sun
	oldbrush = dc.SelectObject(&brush);
	if(m_bUpperRight)
	{
	x1 = (m_SunRect.left + m_SunRect.right) / 2;
	y1 =  m_SunRect.top + 15;
    x2 = m_SunRect.right - 15;
	y2 = (m_SunRect.top + m_SunRect.bottom) / 2;
	}
	else if(m_bUpperLeft)
	{
	x1 = m_SunRect.left + 15;
	y1 = m_SunRect.top + 15;
	x2 = (m_SunRect.left + m_SunRect.right) / 2;
	y2 = (m_SunRect.top + m_SunRect.bottom) / 2;
	}
	else if(m_bCentre)
	{
	x1 = (m_SunRect.left + m_SunRect.right) / 2 - 10;
	y1 = (m_SunRect.top + m_SunRect.bottom) / 2 - 10;
	x2 = (m_SunRect.left + m_SunRect.right) / 2 + 10;
	y2 = (m_SunRect.top + m_SunRect.bottom) / 2 + 10;
	}
	else if(m_bLowerRight)
	{	
	x1 = (m_SunRect.left + m_SunRect.right) / 2;
	y1 = (m_SunRect.top + m_SunRect.bottom) / 2;
	x2 = m_SunRect.right - 15;
	y2 = m_SunRect.bottom - 15;
	}
	else if(m_bLowerLeft)
	{
	x1 = m_SunRect.left + 15;
	y1 = (m_SunRect.top + m_SunRect.bottom) / 2;
	x2 = (m_SunRect.left + m_SunRect.right) / 2;
	y2 = m_SunRect.bottom - 15;
	}
	dc.Ellipse(x1, y1, x2, y2);
	dc.SelectObject(oldbrush);
	brush.DeleteObject();
}

BOOL CSunPosition::OnInitDialog() 
{
	CPropertyPage::OnInitDialog();
	
	// TODO: Add extra initialization here
	GetDlgItem (IDC_STATIC_SUNPOS)->GetWindowRect(&m_SunRect);
	ScreenToClient (&m_SunRect);

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}


void CSunPosition::CheckButtons(BOOL sun)
{
	int i;
	if(sun)
		for(i = 0; i < 5; i++)
			CheckDlgButton(IDC_CHK_LL + i, FALSE);
	else 
		for(i = 5; i < 8; i++)
			CheckDlgButton(IDC_CHK_LL + i, FALSE);
}
