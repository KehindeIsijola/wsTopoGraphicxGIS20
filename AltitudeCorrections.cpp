// AltitudeCorrections.cpp : implementation file
//

#include "stdafx.h"
#include "Resource.h"
#include "AltitudeCorrections.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CAltitudeCorrections property page

IMPLEMENT_DYNCREATE(CAltitudeCorrections, CPropertyPage)

CAltitudeCorrections::CAltitudeCorrections() : CPropertyPage(CAltitudeCorrections::IDD)
{
	m_PandR = 2;
	//{{AFX_DATA_INIT(CAltitudeCorrections)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}

CAltitudeCorrections::~CAltitudeCorrections()
{
}

void CAltitudeCorrections::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CAltitudeCorrections)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CAltitudeCorrections, CPropertyPage)
	//{{AFX_MSG_MAP(CAltitudeCorrections)
	ON_BN_CLICKED(IDC_RADIO_PO, OnRadioPo)
	ON_BN_CLICKED(IDC_RADIO_RO, OnRadioRo)
	ON_BN_CLICKED(IDC_RADIO_BOTH, OnRadioBoth)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CAltitudeCorrections message handlers

BOOL CAltitudeCorrections::OnInitDialog() 
{
	CPropertyPage::OnInitDialog();
	
	// TODO: Add extra initialization here
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CAltitudeCorrections::OnRadioPo() 
{
	m_PandR = 0;
	
}

void CAltitudeCorrections::OnRadioRo() 
{
	m_PandR = 1;
	
}

void CAltitudeCorrections::OnRadioBoth() 
{
	m_PandR = 2;
	
}
