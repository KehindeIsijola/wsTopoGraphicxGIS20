// PrjNames.cpp : implementation file
//

#include "stdafx.h"
#include "resource.h"
#include "PrjNames.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CPrjNames property page

IMPLEMENT_DYNCREATE(CPrjNames, CPropertyPage)

CPrjNames::CPrjNames() : CPropertyPage(CPrjNames::IDD)
{
	//{{AFX_DATA_INIT(CPrjNames)
	m_AnnClient = _T("");
	m_AnnClientRep = _T("");
	m_AnnCompany = _T("");
	m_AnnConsultant = _T("");
	m_AnnProject = _T("");
	m_AnnSurveyor = _T("");
	m_AnnChecker = _T("");
	//}}AFX_DATA_INIT
}

CPrjNames::~CPrjNames()
{
}

void CPrjNames::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CPrjNames)
	DDX_Control(pDX, IDC_CHECKER_NAME, m_CheckerEditCtrl);
	DDX_Control(pDX, IDC_SURVEYOR_NAME, m_SurvEditCtrl);
	DDX_Control(pDX, IDC_PROJECT_NAME, m_ProjectEditCtrl);
	DDX_Control(pDX, IDC_CONSULTANT_NAME, m_ConEditCtrl);
	DDX_Control(pDX, IDC_COMPANY_NAME, m_CoyEditCtrl);
	DDX_Control(pDX, IDC_CLIENT_REPNAME, m_ClientRepCtrl);
	DDX_Control(pDX, IDC_CLIENT_NAME, m_ClientEditCtrl);
	DDX_Text(pDX, IDC_CLIENT_NAME, m_AnnClient);
	DDX_Text(pDX, IDC_CLIENT_REPNAME, m_AnnClientRep);
	DDX_Text(pDX, IDC_COMPANY_NAME, m_AnnCompany);
	DDX_Text(pDX, IDC_CONSULTANT_NAME, m_AnnConsultant);
	DDX_Text(pDX, IDC_PROJECT_NAME, m_AnnProject);
	DDX_Text(pDX, IDC_SURVEYOR_NAME, m_AnnSurveyor);
	DDX_Text(pDX, IDC_CHECKER_NAME, m_AnnChecker);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CPrjNames, CPropertyPage)
	//{{AFX_MSG_MAP(CPrjNames)
		// NOTE: the ClassWizard will add message map macros here
	//}}AFX_MSG_MAP
	ON_CONTROL_RANGE(EN_CHANGE, IDC_CLIENT_NAME, IDC_CHECKER_NAME, OnChangeEditCtrl)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CPrjNames message handlers
void CPrjNames::OnChangeEditCtrl( UINT nID )
{
    int nButton = nID - IDC_CLIENT_NAME;
    ASSERT( nButton >= 0 && nButton < 28 );
	UpdateData();	
}
