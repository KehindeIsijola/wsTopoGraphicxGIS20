// Ntmgrid.cpp : implementation file
//

#include "stdafx.h"
#include "Resource.h"
#include "Ntmgrid.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

IMPLEMENT_DYNCREATE(CNtmgrid, CPropertyPage)

CNtmgrid::CNtmgrid() : CPropertyPage(CNtmgrid::IDD)
{
	//{{AFX_DATA_INIT(CNtmgrid)
	m_ntmgrid = _T("");
	m_BeltInfo = _T("");
	//}}AFX_DATA_INIT
}

CNtmgrid::~CNtmgrid()
{
}

void CNtmgrid::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CNtmgrid)
	DDX_Control(pDX, IDC_STATIC_BELT, m_BeltInfoCtrl);
	DDX_Control(pDX, IDC_COMBO_NTM, m_ntmgridCtrl);
	DDX_CBString(pDX, IDC_COMBO_NTM, m_ntmgrid);
	DDX_Text(pDX, IDC_STATIC_BELT, m_BeltInfo);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CNtmgrid, CPropertyPage)
	//{{AFX_MSG_MAP(CNtmgrid)
	ON_CBN_EDITCHANGE(IDC_COMBO_NTM, OnEditchangeComboNtm)
	ON_CBN_SELCHANGE(IDC_COMBO_NTM, OnSelchangeComboNtm)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CNtmgrid message handlers
void CNtmgrid::OnSelchangeComboNtm() 
{
OnEditchangeComboNtm();	
}

void CNtmgrid::OnEditchangeComboNtm() 
{
	m_sf = 0.99975;
//	m_fn = 0.0;
	m_cm.second = 0.0;
	
	int index;
	switch(index = m_ntmgridCtrl.GetCurSel())
	{
	case 0:
	{
	m_cm.degree = 4;
	m_cm.minute = 30;
//     m_fe = 230738.2659;
    m_fe = 230738.2070;//corrected
	}
	break;
	case 1:
	{
	m_cm.degree = 8;
	m_cm.minute = 30;
    m_fe = 670553.9839;
	}
	break;
	case 2:
	{
	m_cm.degree = 12;
	m_cm.minute = 30;
//  m_fe = 1110369.702;
    m_fe = 1110369.761;
	}
	}
	m_cm.radian = m_cm.degree * DEGREE_TO_RADIAN + m_cm.minute * MINUTE_TO_RADIAN;
	m_ntmgridCtrl.GetLBText(index,m_ntmgrid);
	Update();
}

CDms CNtmgrid::GetCM()
{
	return m_cm;
}

double CNtmgrid::GetFN()
{
	return m_fn;
}

double CNtmgrid::GetSF()
{
	return m_sf;
}

double CNtmgrid::GetFE()
{
	return m_fe;
}

CString CNtmgrid::GetBelt()
{
	return m_ntmgrid;
}
void CNtmgrid::SetCM( double radian)
{
	m_cm.rtodms(radian);
}

void CNtmgrid::SetFN(double fn)
{
	m_fn = fn;
//	Update();
}

void CNtmgrid::SetFE(double fe)
{
	m_fe = fe;
	UpdateData(0);
}

void CNtmgrid::SetSF(double sf)
{
	m_sf = sf ;
	m_fn=m_fn*sf;
	UpdateData(0);
}

void CNtmgrid::SetGrid(CString& str)
{
	m_ntmgrid = str;
	UpdateData(0);
}


BOOL CNtmgrid::OnInitDialog() 
{
	CPropertyPage::OnInitDialog();
	
	m_ntmgridCtrl.SetCurSel(0);
	OnEditchangeComboNtm(); 
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CNtmgrid::Update()
{

	CString str ="\n";
	m_BeltInfo = str;
	str.Format(IDS_NTM_BELT,m_ntmgrid);
	m_BeltInfo += str+"\n";
	str.Format(IDS_CENTRAL_MERIDIAN, m_cm.rtodms(m_cm.radian));
	m_BeltInfo += str+"\n";
	str.Format(IDS_FALSE_EASTING,m_fe);
	m_BeltInfo += str+"\n";
	str.Format(IDS_FALSE_NORTHING, m_fn);
	m_BeltInfo += str+"\n";
	str.Format(IDS_SCALE_FACTOR, m_sf);
	m_BeltInfo += str+"\n";
	UpdateData(0);

}
