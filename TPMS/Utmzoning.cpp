// Utmzoning.cpp : implementation file
//

#include "stdafx.h"
#include "resource.h"
#include "Utmzoning.h"
#include "..\TpSymbols.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CUtmzoning property page

IMPLEMENT_DYNCREATE(CUtmzoning, CPropertyPage)

CUtmzoning::CUtmzoning() : CPropertyPage(CUtmzoning::IDD)
{
	//{{AFX_DATA_INIT(CUtmzoning)
	m_StaticCM = _T("Central Meridian : 3");
	m_StaticFE = _T("False Easting : 500000.00");
	m_StaticFN = _T("False Northing : 0.0");
	m_StaticSF = _T("Central Scale Factor : 0.9996");
	m_StaticUtmzone = _T("Utm Zone : 31");
	m_zone = 31;
	//}}AFX_DATA_INIT
	  
	m_cm.degree = 3;//(6 * 31 - 3)- 180;
	m_cm.minute = 0;
	m_cm.second = 0.0;
	m_cm.radian = 3 * DEGREE_TO_RADIAN;
    m_sf = 0.9996;
    m_fe = 500000.0;
	m_fn = 0.0;
	north = TRUE;
	m_up = FALSE;
}

CUtmzoning::~CUtmzoning()
{
}

void CUtmzoning::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CUtmzoning)
	DDX_Text(pDX, IDC_STATIC_UTMZONE, m_StaticUtmzone);
	DDV_MaxChars(pDX, m_StaticUtmzone, 45);
	DDX_Text(pDX, IDC_STATIC_CM, m_StaticCM);
	DDV_MaxChars(pDX, m_StaticCM, 45);
	DDX_Text(pDX, IDC_STATIC_FE, m_StaticFE);
	DDV_MaxChars(pDX, m_StaticFE, 45);
	DDX_Text(pDX, IDC_STATIC_FN, m_StaticFN);
	DDV_MaxChars(pDX, m_StaticFN, 45);
	DDX_Text(pDX, IDC_STATIC_SF, m_StaticSF);
	DDV_MaxChars(pDX, m_StaticSF, 45);
	DDX_Text(pDX, IDC_EDIT_UTMZONE, m_zone);
	DDV_MinMaxInt(pDX, m_zone, 1, 60);
	DDX_Control(pDX, IDC_EDIT_UTMZONE, m_utmzoneCtrl);
	DDX_Control(pDX, IDC_SPIN_UTMZONE, m_UtmSpinCtrl);
	DDX_Control(pDX, IDC_STATIC_UTMZONE, m_StaticUtmZoneCtrl);
	DDX_Control(pDX, IDC_STATIC_SF, m_StaticSFCtrl);
	DDX_Control(pDX, IDC_STATIC_FN, m_StaticFNCtrl);
	DDX_Control(pDX, IDC_STATIC_FE, m_StaticFECtrl);
	DDX_Control(pDX, IDC_STATIC_CM, m_StaticCMCtrl);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CUtmzoning, CPropertyPage)
	//{{AFX_MSG_MAP(CUtmzoning)
	ON_BN_CLICKED(IDC_RADIO_SOUTHERN, OnRadioSouthern)
	ON_BN_CLICKED(IDC_RADIO_NORTHERN, OnRadioNorthern)
	ON_EN_UPDATE(IDC_EDIT_UTMZONE, OnUpdateEditUtmzone)
	//}}AFX_MSG_MAP
	ON_BN_CLICKED(IDC_BUTTON_HELP, &CUtmzoning::OnBnClickedButtonHelp)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CUtmzoning message handlers

void CUtmzoning::OnRadioSouthern() 
{
	north = FALSE;
	Update();
	
}

void CUtmzoning::OnRadioNorthern() 
{
	north = TRUE;
	Update();
}


BOOL CUtmzoning::OnInitDialog() 
{
	CPropertyPage::OnInitDialog();
	m_UtmSpinCtrl.SetRange(60, 1);
	m_UtmSpinCtrl.SetPos(31);
	CheckRadioButton(IDC_RADIO_NORTHERN, IDC_RADIO_SOUTHERN, IDC_RADIO_NORTHERN);
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

CString CUtmzoning::GetZone()
{
	CString str;
	str.Format(IDS_UTM_STRING, m_zone);
	return str;

}

void CUtmzoning::Update()
{
	
	UpdateData();
	double rd = DEGREE_TO_RADIAN * (6.0 * m_zone - 3) - PI;

	if(north)
    m_fn = 0.0;
	else
	m_fn = 10000000.0;

	m_StaticCM.Format(IDS_CENTRAL_MERIDIAN, m_cm.rtodms(rd));
	m_StaticFE.Format(IDS_FALSE_EASTING,m_fe);
	m_StaticFN.Format(IDS_FALSE_NORTHING, m_fn);
	m_StaticSF.Format(IDS_SCALE_FACTOR, m_sf);
	m_StaticUtmzone.Format(IDS_UTM_ZONE,m_zone);
	UpdateData(0);

}

double CUtmzoning::GetSF()
{
return m_sf;
}

double CUtmzoning::GetFN()
{
return m_fn;

}

double CUtmzoning::GetFE()
{
return m_fe;

}

CDms CUtmzoning::GetCM()
{
return m_cm;
}

int CUtmzoning::GetZoneNumber()
{
	return m_zone;
}

void CUtmzoning::SetZone(int zone)
{
	 m_zone = zone;
	 UpdateData(0);
}

void CUtmzoning::OnUpdateEditUtmzone() 
{
	if(m_up)
		Update();
	m_up = TRUE;
}





void CUtmzoning::OnBnClickedButtonHelp()
{
	// TODO: Add your control notification handler code here
}
