// OutputSpecs.cpp : implementation file
//

#include "stdafx.h"
#include "OutputSpecs.h"
#include "Resource.h"
#include "tpms.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// COutputSpecs property page

IMPLEMENT_DYNCREATE(COutputSpecs, CPropertyPage)

COutputSpecs::COutputSpecs() : CPropertyPage(COutputSpecs::IDD)
{
	//{{AFX_DATA_INIT(COutputSpecs)
	m_CoordinatesDecimalPlaces = 0;
	m_DistanceDecimalPlaces = 0;
	//}}AFX_DATA_INIT

	m_CoordinatesOrder = 1;
	m_LinearUnit = METRIC ;
	m_distanceFormat = _T("%12.4f");// distance
	m_coordinateFormat = _T("%12.4f");//northing
	m_dmsFormat = _T("%03d° %02d\' %06.3f\"");// angular, dms
	m_hmsFormat = _T("%02dh %02d\' %06.3f\"");// time, hms
	m_gradFormat = _T("%20.8fg");// angular, grad
	m_radianFormat = _T("%20.fr");// angular, radian
	m_ddFormat = _T("%08.5f°");// angular,dd
	m_hmFormat = _T("%02dh %03d\'");// time,hm
	m_hFormat = _T("%10dh");// time,h
	m_dFormat = _T("%10d°");// angular,d
	m_dmFormat = _T("%10d° %03d\'");// angular,dm
	m_msFormat = _T("20d\' %03f\"");// angular,ms
	m_mFormat = _T("%20d\"");// angular,m
	m_sFormat = _T("%20.3f\"");// angular,s
}

COutputSpecs::~COutputSpecs()
{
}

void COutputSpecs::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(COutputSpecs)
	DDX_Control(pDX, IDC_OUTPUT_DP_DIST, m_DistanceDecimalPlacesEdit);
	DDX_Control(pDX, IDC_OUTPUT_DP_COORDS, m_CoordinatesDecimalPlacesEdit);
	DDX_Text(pDX, IDC_OUTPUT_DP_COORDS, m_CoordinatesDecimalPlaces);
	DDV_MinMaxInt(pDX, m_CoordinatesDecimalPlaces, 0, 10);
	DDX_Text(pDX, IDC_OUTPUT_DP_DIST, m_DistanceDecimalPlaces);
	DDV_MinMaxInt(pDX, m_DistanceDecimalPlaces, 0, 10);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(COutputSpecs, CPropertyPage)
	//{{AFX_MSG_MAP(COutputSpecs)
	ON_EN_CHANGE(IDC_OUTPUT_DP_COORDS, OnChangeOutputDpCoords)
	ON_EN_CHANGE(IDC_OUTPUT_DP_DIST, OnChangeOutputDpDist)
	ON_BN_CLICKED(IDC_RADIO_EN, OnRadioEn)
	ON_BN_CLICKED(IDC_RADIO_FOOT, OnRadioFoot)
	ON_BN_CLICKED(IDC_RADIO_METRE, OnRadioMetre)
	ON_BN_CLICKED(IDC_RADIO_NE, OnRadioNe)
	//}}AFX_MSG_MAP
	ON_BN_CLICKED(IDC_BUTTON_HELP, &COutputSpecs::OnBnClickedButtonHelp)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// COutputSpecs message handlers
void COutputSpecs::OnChangeOutputDpCoords() 
{
	
	UpdateData ();
	m_coordinateFormat = CFORMAT(m_CoordinatesDecimalPlaces, m_LinearUnit);
	
}

void COutputSpecs::OnChangeOutputDpDist() 
{
	
	UpdateData ();
	m_distanceFormat = DFORMAT(m_DistanceDecimalPlaces, m_LinearUnit);
	
}

void COutputSpecs::OnRadioEn() 
{
	m_CoordinatesOrder = 2;	
}

void COutputSpecs::OnRadioFoot() 
{
	m_LinearUnit = FOOT;	
}

void COutputSpecs::OnRadioMetre() 
{
	m_LinearUnit = METRIC;	
}

void COutputSpecs::OnRadioNe() 
{
	m_CoordinatesOrder = 1;	
}


BOOL COutputSpecs::OnInitDialog() 
{
	CPropertyPage::OnInitDialog();
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}




void COutputSpecs::OnBnClickedButtonHelp()
{
	// TODO: Add your control notification handler code here
}
