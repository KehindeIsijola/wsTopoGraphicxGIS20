// Theodolite.cpp : implementation file
//

#include "stdafx.h"
#include "resource.h"
#include "Theodolite.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CTheodolite property page

IMPLEMENT_DYNCREATE(CTheodolite, CPropertyPage)

CTheodolite::CTheodolite() : CPropertyPage(CTheodolite::IDD)
{
	//{{AFX_DATA_INIT(CTheodolite)
	m_Tcc = _T("");
	m_Tck = _T("");
	m_Ht = _T("");
	m_HofT = _T("");
	//}}AFX_DATA_INIT
}

CTheodolite::~CTheodolite()
{
}

void CTheodolite::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CTheodolite)
	DDX_Control(pDX, IDC_EDIT_HofT, m_HofTCtrl);
	DDX_Control(pDX, IDC_ST_HT, m_HtCtrl);
	DDX_Control(pDX, IDC_EDIT_TCK, m_TckCtrl);
	DDX_Control(pDX, IDC_EDIT_TCC, m_TccCtrl);
	DDX_Text(pDX, IDC_EDIT_TCC, m_Tcc);
	DDV_MaxChars(pDX, m_Tcc, 50);
	DDX_Text(pDX, IDC_EDIT_TCK, m_Tck);
	DDV_MaxChars(pDX, m_Tck, 50);
	DDX_Text(pDX, IDC_ST_HT, m_Ht);
	DDV_MaxChars(pDX, m_Ht, 50);
	DDX_Text(pDX, IDC_EDIT_HofT, m_HofT);
	DDV_MaxChars(pDX, m_HofT, 50);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CTheodolite, CPropertyPage)
	//{{AFX_MSG_MAP(CTheodolite)
	ON_EN_CHANGE(IDC_EDIT_TCC, OnChangeEditTcc)
	ON_EN_CHANGE(IDC_EDIT_TCK, OnChangeEditTck)
	ON_EN_CHANGE(IDC_EDIT_HofT, OnChangeEDITHofT)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CTheodolite message handlers

void CTheodolite::OnChangeEditTcc() 
{
	UpdateData();// retrive	
}

void CTheodolite::OnChangeEditTck() 
{
	UpdateData();// retrive	
	
}

void CTheodolite::OnChangeEDITHofT() 
{
	UpdateData();// retrive	
	
}
