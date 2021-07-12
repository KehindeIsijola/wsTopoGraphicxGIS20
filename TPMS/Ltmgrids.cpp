// Ntmgrid.cpp : implementation file
//

#include "stdafx.h"
#include "Resource.h"
#include "tpms.h"
#include "Ltmgrids.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CLtmgrids implementation

IMPLEMENT_DYNCREATE(CLtmgrids, CPropertyPage)

CLtmgrids::CLtmgrids() : CPropertyPage(CLtmgrids::IDD)
{
	//{{AFX_DATA_INIT(CLtmgrids)
	m_sfStr = _T("");
	m_feStr = _T("");
	m_cmStr = _T("");
	m_LocalGrid = _T("");
	m_fnStr = _T("");
	m_local = FALSE;
	//}}AFX_DATA_INIT
}

CLtmgrids::~CLtmgrids()
{
}

void CLtmgrids::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CLtmgrids)
	DDX_Control(pDX, IDC_CHECK_LTM, m_localCtrl);
	DDX_Control(pDX, IDC_EDIT_FN, m_fnCtrl);
	DDX_Control(pDX, IDC_EDIT_SF, m_sfCtrl);
	DDX_Control(pDX, IDC_EDIT_GRID, m_LocalGridCtrl);
	DDX_Control(pDX, IDC_EDIT_CM, m_cmCtrl);
	DDX_Control(pDX, IDC_EDIT_FE, m_feCtrl);
	DDX_Text(pDX, IDC_EDIT_SF, m_sfStr);
	DDX_Text(pDX, IDC_EDIT_FE, m_feStr);
	DDX_Text(pDX, IDC_EDIT_CM, m_cmStr);
	DDX_Text(pDX, IDC_EDIT_GRID, m_LocalGrid);
	DDX_Text(pDX, IDC_EDIT_FN, m_fnStr);
	DDX_Check(pDX, IDC_CHECK_LTM, m_local);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CLtmgrids, CPropertyPage)
	//{{AFX_MSG_MAP(CLtmgrids)
	ON_EN_CHANGE(IDC_EDIT_FE, OnChangeEditFe)
	ON_EN_CHANGE(IDC_EDIT_CM, OnChangeEditCm)
	ON_EN_CHANGE(IDC_EDIT_FN, OnChangeEditFn)
	ON_EN_CHANGE(IDC_EDIT_SF, OnChangeEditSf)
	ON_EN_CHANGE(IDC_EDIT_GRID, OnChangeEditGrid)
	ON_BN_CLICKED(IDC_CHECK_LTM, OnCheckLtm)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CLtmgrids message handlers

void CLtmgrids::OnChangeEditFe() 
{
	UpdateData();// retrieve data
}

void CLtmgrids::OnChangeEditCm() 
{
	UpdateData();// retrieve data
}

void CLtmgrids::OnChangeEditFn() 
{
	UpdateData();// retrieve data
	CDms cm(m_cmStr);
	m_cm = cm;
}

void CLtmgrids::OnChangeEditSf() 
{
	UpdateData();// retrieve data
}

void CLtmgrids::OnChangeEditGrid() 
{
	UpdateData();// retrieve data
	CDms cm(m_cmStr);
	m_cm = cm;
}

CDms CLtmgrids::GetCM()
{
	return m_cm;
}

double CLtmgrids::GetFN()
{
	return m_fn;
}

double CLtmgrids::GetFE()
{
	return s2d(m_feStr);
}

double CLtmgrids::GetSF()
{
	return s2d(m_sfStr);
}

CString CLtmgrids::GetGrid()
{
	return m_LocalGrid;
}

void CLtmgrids::SetCM( double radian)
{
	m_cm.rtodms(radian);
}

void CLtmgrids::SetFN(double fn)
{
	m_fn = fn;
	m_fnStr.Format(_T("%f12.4"), m_fn);
//	UpdateData(FALSE);
}

void CLtmgrids::SetFE(double fe)
{
	m_fe = fe;
}

void CLtmgrids::SetSF(double sf)
{
	m_sf = sf ;
	m_fn=m_fn*sf;
	UpdateData(FALSE);

}

void CLtmgrids::SetGrid(CString& str)
{
	m_LocalGrid = str;
}
void CLtmgrids::OnCheckLtm() 
{
	m_local = !m_local;
	m_localCtrl.SetCheck(m_local);
	m_fnCtrl.EnableWindow(m_local);
	m_sfCtrl.EnableWindow(m_local);
	m_LocalGridCtrl.EnableWindow(m_local);
	m_cmCtrl.EnableWindow(m_local);
	m_feCtrl.EnableWindow(m_local);
	
}
BOOL CLtmgrids::GetLocal()
{
	return m_local;
}
BOOL CLtmgrids::OnInitDialog() 
{
	CPropertyPage::OnInitDialog();
	
	m_localCtrl.SetCheck(m_local);
	m_fnCtrl.EnableWindow(m_local);
	m_sfCtrl.EnableWindow(m_local);
	m_LocalGridCtrl.EnableWindow(m_local);
	m_cmCtrl.EnableWindow(m_local);
	m_feCtrl.EnableWindow(m_local);
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}
