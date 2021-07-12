// Annotate.cpp : implementation file
//

#include "stdafx.h"
#include "resource.h"
#include "Annotate.h"
#include "..\TopoGraphicxGIS.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CAnnotate property page

IMPLEMENT_DYNCREATE(CAnnotate, CPropertyPage)

CAnnotate::CAnnotate() : CPropertyPage(CAnnotate::IDD)
{
	//{{AFX_DATA_INIT(CAnnotate)
	m_AnnFileNo = _T("");
	m_AnnLGA = _T("");
	m_AnnPlanNo = _T("");
	m_AnnSection = _T("");
	m_AnnStandardSheet = _T("");
	m_AnnSurvey = _T("");
	m_AnnTown = _T("");
	m_AnnTravOf = _T("");
	m_AnnTravOrigin = _T("");
	m_AnnItemNo = _T("");
	m_AnnTracingNo = _T("");
	m_AnnComputationNo = _T("");
	m_AnnRefNo = _T("");
	//}}AFX_DATA_INIT
}

CAnnotate::~CAnnotate()
{
}

void CAnnotate::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CAnnotate)
	DDX_Control(pDX, IDC_COMBO_ORIGIN, m_ComboAnnTravOrigin);
	DDX_Control(pDX, IDC_ANN_ITEMNO, m_EditAnnItemNo);
	DDX_Control(pDX, IDC_ANN_TRACINGNO, m_EditAnnTracingNo);
	DDX_Control(pDX, IDC_ANN_COMPUTATIONNO, m_EditAnnComputationNo);
	DDX_Control(pDX, IDC_ANN_REFNO, m_EditAnnRefNo);
	DDX_Control(pDX, IDC_ANN_TRAVOF, m_EditAnnTravOf);
	DDX_Control(pDX, IDC_ANN_TOWN, m_EditAnnTown);
	DDX_Control(pDX, IDC_ANN_SURVEY, m_EditAnnSurvey);
	DDX_Control(pDX, IDC_ANN_STDSHT, m_EditAnnStandardSheet);
	DDX_Control(pDX, IDC_ANN_SECTION, m_EditAnnStation);
	DDX_Control(pDX, IDC_ANN_PLANNO, m_EditAnnPlanNo);
	DDX_Control(pDX, IDC_ANN_LGA, m_EditAnnLGA);
	DDX_Control(pDX, IDC_ANN_FILENO, m_EditAnnFileNo);
	DDX_Text(pDX, IDC_ANN_ITEMNO, m_AnnItemNo);
	DDX_Text(pDX, IDC_ANN_TRACINGNO, m_AnnTracingNo);
	DDX_Text(pDX, IDC_ANN_COMPUTATIONNO, m_AnnComputationNo);
	DDX_Text(pDX, IDC_ANN_REFNO, m_AnnRefNo);
	DDX_Text(pDX, IDC_ANN_FILENO, m_AnnFileNo);
	DDX_Text(pDX, IDC_ANN_LGA, m_AnnLGA);
	DDX_Text(pDX, IDC_ANN_PLANNO, m_AnnPlanNo);
	DDX_Text(pDX, IDC_ANN_SECTION, m_AnnSection);
	DDX_Text(pDX, IDC_ANN_STDSHT, m_AnnStandardSheet);
	DDX_Text(pDX, IDC_ANN_SURVEY, m_AnnSurvey);
	DDX_Text(pDX, IDC_ANN_TOWN, m_AnnTown);
	DDX_Text(pDX, IDC_ANN_TRAVOF, m_AnnTravOf);
	DDX_CBString(pDX, IDC_COMBO_ORIGIN, m_AnnTravOrigin);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CAnnotate, CPropertyPage)
	//{{AFX_MSG_MAP(CAnnotate)
	ON_CBN_EDITCHANGE(IDC_COMBO_ORIGIN, OnEditchangeComboOrigin)
	//}}AFX_MSG_MAP
	ON_CONTROL_RANGE(EN_CHANGE, IDC_ANN_SURVEY, IDC_ANN_REFNO, OnChangeEditCtrl)
	ON_BN_CLICKED(IDC_BUTTON_HELP, &CAnnotate::OnBnClickedButtonHelp)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CAnnotate message handlers
void CAnnotate::OnChangeEditCtrl( UINT nID )
{
    int nButton = nID - IDC_ANN_SURVEY;
    ASSERT( nButton >= 0 && nButton < 17 );
	UpdateData();	
}


void CAnnotate::OnEditchangeComboOrigin() 
{
	UpdateData();	
	
}




void CAnnotate::OnBnClickedButtonHelp()
{
	CString s = ((CTopoGraphicxGISApp*)AfxGetApp())->m_pszHelpFilePath;
	s.Append(_T("::/hid_afx_project_details.htm"));
	::HtmlHelp(NULL, s, HH_DISPLAY_TOPIC,0);
}
