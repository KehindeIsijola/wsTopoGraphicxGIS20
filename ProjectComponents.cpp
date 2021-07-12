// ProjectComponents.cpp : implementation file
//

#include "stdafx.h"
#include "resource.h"
#include "ProjectComponents.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CProjectComponents dialog


CProjectComponents::CProjectComponents(CWnd* pParent /*=NULL*/)
	: CDialog(CProjectComponents::IDD, pParent)
{
	m_ProjectValue = 0.0;
	//{{AFX_DATA_INIT(CProjectComponents)
	m_strPComponent = _T("");
	m_StaticFee = _T("");
	m_StaticTable = _T("");
	//}}AFX_DATA_INIT
}


void CProjectComponents::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CProjectComponents)
	DDX_Control(pDX, IDC_STATIC_FEE, m_StaticFeeCtrl);
	DDX_Control(pDX, IDC_STATIC_TABLE, m_staticTableCtrl);
	DDX_Control(pDX, IDC_COMBO_PROJCOMP, m_PComponentCtrl);
	DDX_CBString(pDX, IDC_COMBO_PROJCOMP, m_strPComponent);
	DDX_Text(pDX, IDC_STATIC_FEE, m_StaticFee);
	DDX_Text(pDX, IDC_STATIC_TABLE, m_StaticTable);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CProjectComponents, CDialog)
	//{{AFX_MSG_MAP(CProjectComponents)
	ON_BN_CLICKED(IDC_STATIC_TABLE, OnStaticTable)
	ON_CBN_SELCHANGE(IDC_COMBO_PROJCOMP, OnSelchangeComboProjcomp)
	ON_WM_SHOWWINDOW()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CProjectComponents message handlers

void CProjectComponents::OnStaticTable() 
{
	CString str, ctext;

	str.Format(IDS_PC_TABHEAD1);
	m_StaticTable = str;

	for(int j = 0; j < m_nCount; j++)
	{
		m_PComponentCtrl.GetLBText(j,ctext);
		str.Format(_T("%s\t%-20.2f\n"),m_TableValues[j], m_TableRates[j]);
		m_StaticTable+=str;
	}
		UpdateData(0);// update static control
	
}

void CProjectComponents::OnSelchangeComboProjcomp() 
{
	CString str;
	m_index = m_PComponentCtrl.GetCurSel();
	m_Fee = 0.0;
    m_Rate = m_TableRates.GetAt(m_index);
    m_Fee = m_Fee + m_Rate * m_ProjectValue;
	m_StaticFee.Format(IDS_CC_FEE, m_Fee);
	UpdateData(0);// Update Static Control

}



double CProjectComponents::GetFee()
{
	return m_Fee;
}

void CProjectComponents::SetProjectValue(double value)
{
	m_ProjectValue = value;
}

BOOL CProjectComponents::OnInitDialog() 
{
	CString str;
	CDialog::OnInitDialog();
	m_TableValues.SetSize(18);
	m_TableRates.SetSize(18);

	m_nCount = 17;
	m_TableRates.SetAt(0, 22655.00);
	m_TableRates.SetAt(1, 22280.00);
	m_TableRates.SetAt(2, 750.00);
	m_TableRates.SetAt(3, 13530.00);
	m_TableRates.SetAt(4, 26510.00);
	m_TableRates.SetAt(5, 24990.00);
	m_TableRates.SetAt(6, 22070.00);
	m_TableRates.SetAt(7, 20070.00);
	m_TableRates.SetAt(8, 38820.00);
	m_TableRates.SetAt(9, 16650.00);
	m_TableRates.SetAt(10, 15190.00);
	m_TableRates.SetAt(11, 15805.00);
	m_TableRates.SetAt(12, 0.015 * m_HotelCost);// hetel accomodation
	m_TableRates.SetAt(13, 0.015 * m_HouseCost);// rented accomodation
	m_TableRates.SetAt(14, 0.05 * m_ProjectValue);//mobilization
	m_TableRates.SetAt(15, 0.05 * m_ProjectValue);//de-mob
	m_TableRates.SetAt(16, 0.05 * m_ProjectValue);// contigencies
	for(int i = 0; i < m_nCount; i++)
	{
		str.Format(IDS_PC_LIST1 + i);
		m_TableValues.SetAt(i, str);
		m_PComponentCtrl.InsertString(i, str);

	}
	m_PComponentCtrl.SetCurSel(0);
	OnStaticTable();

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CProjectComponents::SetHotelCost(double value)
{
	m_HetelCost = value;
}

void CProjectComponents::SetHouseCost(double value)
{
	m_HouseCost = value;
}



CString CProjectComponents::GetComponent()
{
	return m_strPComponent;
}

void CProjectComponents::OnShowWindow(BOOL bShow, UINT nStatus) 
{
	CDialog::OnShowWindow(bShow, nStatus);
	
	OnSelchangeComboProjcomp();	
}


double CProjectComponents::GetProjectValue()
{
	return m_ProjectValue;
}

double CProjectComponents::GetRate()
{
	return m_Rate;
}
