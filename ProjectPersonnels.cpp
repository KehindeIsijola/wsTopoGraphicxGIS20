// ProjectPersonnels.cpp : implementation file
//

#include "stdafx.h"
#include "resource.h"
#include "ProjectPersonnels.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CProjectPersonnels dialog


CProjectPersonnels::CProjectPersonnels(CWnd* pParent /*=NULL*/)
	: CDialog(CProjectPersonnels::IDD, pParent)
{
	m_bCummulative = TRUE;
	m_Fee = 0.0;
	//{{AFX_DATA_INIT(CProjectPersonnels)
	m_ProjectOfficer = _T("");
	m_StaticFee = _T("");
	m_StaticTable = _T("");
	m_nDays = 0;
	//}}AFX_DATA_INIT
}


void CProjectPersonnels::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CProjectPersonnels)
//	DDX_Control(pDX, IDC_CHECK_CUM, m_CummulaticeCtrl);
	DDX_Control(pDX, IDC_SPIN_NDAYS, m_spinDaysCtrl);
	DDX_Control(pDX, IDC_EDIT_NDAYS, m_nDayCtrl);
	DDX_Control(pDX, IDC_STATIC_TABLE, m_StaticTableCtrl);
	DDX_Control(pDX, IDC_STATIC_FEE, m_StaticFeeCtrl);
	DDX_Control(pDX, IDC_COMBO_OFFICER, m_ProjectOfficerCtrl);
	DDX_CBString(pDX, IDC_COMBO_OFFICER, m_ProjectOfficer);
	DDV_MaxChars(pDX, m_ProjectOfficer, 50);
	DDX_Text(pDX, IDC_STATIC_FEE, m_StaticFee);
	DDX_Text(pDX, IDC_STATIC_TABLE, m_StaticTable);
	DDX_Text(pDX, IDC_EDIT_NDAYS, m_nDays);
//	DDX_Check(pDX, IDC_CHECK_CUM, m_bCummulative);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CProjectPersonnels, CDialog)
	//{{AFX_MSG_MAP(CProjectPersonnels)
	ON_CBN_SELCHANGE(IDC_COMBO_OFFICER, OnSelchangeComboOfficer)
	ON_BN_CLICKED(IDC_STATIC_TABLE, OnStaticTable)
	ON_EN_CHANGE(IDC_EDIT_NDAYS, OnChangeEditNdays)
	ON_BN_CLICKED(IDC_BUTTON_FEE, OnButtonFee)
	ON_EN_KILLFOCUS(IDC_EDIT_NDAYS, OnKillfocusEditNdays)
	ON_BN_CLICKED(IDC_BUTTON_FCEAR, OnButtonFcear)
	ON_BN_CLICKED(IDC_CHECK_CUM, OnCheckCum)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CProjectPersonnels message handlers

void CProjectPersonnels::OnSelchangeComboOfficer() 
{
	UpdateData();//retreive data
	m_index = m_ProjectOfficerCtrl.GetCurSel();
	m_ProjectOfficerCtrl.GetLBText(m_index, m_ProjectOfficer);
//	OnButtonFee();// compute initial fee
}


CString CProjectPersonnels::GetOfficer()
{
	return m_ProjectOfficer;
}


void CProjectPersonnels::OnStaticTable() 
{
	CString str, mtext;

	str.Format(IDS_PP_TABHEAD1);
	m_StaticTable +=str;

	str.Format(IDS_PP_TABHEAD2);
	m_StaticTable +=str;

	for(int j = 0; j < m_nCount; j++)
	{
		m_ProjectOfficerCtrl.GetLBText(j,mtext);
		str.Format(_T("%s\t%s\t%.3f\n"),mtext,m_TableValues[j], m_TableRates[j]);
		m_StaticTable +=str;
	}
		UpdateData(0);// update static control
	
}

BOOL CProjectPersonnels::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	CheckDlgButton(IDC_CHECK_CUM, m_bCummulative);
	m_ProjectOfficerCtrl.SetCurSel(0);
	m_index = m_ProjectOfficerCtrl.GetCurSel();
	m_TableValues.SetSize(9);
	m_TableRates.SetSize(9);
	m_TableRates.SetAt(0, 102300.0);
    m_TableRates.SetAt(1 ,92400.0);
    m_TableRates.SetAt(2 ,69300.0);
    m_TableRates.SetAt(3 ,56100.0);
    m_TableRates.SetAt(4 ,46200.0);
    m_TableRates.SetAt(5 ,69300.0);
    m_TableRates.SetAt(6 ,46200.0);
    m_TableRates.SetAt(7 ,33000.0);
    m_TableRates.SetAt(8 ,23100.0);
	m_TableValues.SetAt(0, _T("15"));
	m_TableValues.SetAt(1, _T("12"));
	m_TableValues.SetAt(2, _T("8"));
	m_TableValues.SetAt(3, _T("4"));
	m_TableValues.SetAt(4, _T("under 4"));
	m_TableValues.SetAt(5, _T("-"));
	m_TableValues.SetAt(6, _T("-"));
	m_TableValues.SetAt(7, _T("-"));
	m_TableValues.SetAt(8, _T("-"));
	m_nCount = 9;
	OnStaticTable();
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}


double CProjectPersonnels::GetFee()
{
	return m_Fee;
}

void CProjectPersonnels::OnChangeEditNdays() 
{
//	UpdateData();// retreive days
//	m_nDays = m_spinDaysCtrl.GetPos();
}


void CProjectPersonnels::OnButtonFee() 
{
    double rate = m_TableRates.GetAt(m_index);
	if(m_bCummulative)
		m_Fee = m_Fee + rate / 12.0 / 20.0 * m_nDays;
	else
		m_Fee = rate / 12.0 / 20.0 * m_nDays;

	m_StaticFee.Format(IDS_CC_FEE, m_Fee);
	UpdateData(0);// Update Controls

}

void CProjectPersonnels::OnKillfocusEditNdays() 
{
	UpdateData();// retreive days
	
}

void CProjectPersonnels::SetDays(int day)
{
	m_nDays = day;
//	m_spinDaysCtrl.SetPos(m_nDays);
//	UpdateData(0);
}

void CProjectPersonnels::OnButtonFcear() 
{
	m_Fee = 0.0;	
	m_StaticFee.Format(IDS_CC_FEE, m_Fee);
	UpdateData(0);// Update Controls
}

void CProjectPersonnels::OnCheckCum() 
{
	m_bCummulative = !m_bCummulative;
}

int CProjectPersonnels::GetValue()
{
	return m_nDays;
}
