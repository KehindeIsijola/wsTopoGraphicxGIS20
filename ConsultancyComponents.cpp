// ConsultancyComponents.cpp : implementation file
//

#include "stdafx.h"
#include "Resource.h"
#include "ConsultancyComponents.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CConsultancyComponents dialog


CConsultancyComponents::CConsultancyComponents(CWnd* pParent /*=NULL*/)
	: CDialog(CConsultancyComponents::IDD, pParent)
{
	m_bNoCalc = FALSE;
	//{{AFX_DATA_INIT(CConsultancyComponents)
	m_strCComponent = _T("");
	m_StaticTable = _T("");
	m_StaticFee = _T("0.0");
	//}}AFX_DATA_INIT
}


void CConsultancyComponents::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CConsultancyComponents)
	DDX_Control(pDX, IDC_STATIC_FEE, m_StaticFeeCtrl);
	DDX_Control(pDX, IDC_STATIC_TABLE, m_StaticTableCtrl);
	DDX_Control(pDX, IDC_COMBO_CONSULTANCY, m_CComponentCtrl);
	DDX_CBString(pDX, IDC_COMBO_CONSULTANCY, m_strCComponent);
	DDX_Text(pDX, IDC_STATIC_TABLE, m_StaticTable);
	DDX_Text(pDX, IDC_STATIC_FEE, m_StaticFee);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CConsultancyComponents, CDialog)
	//{{AFX_MSG_MAP(CConsultancyComponents)
	ON_BN_CLICKED(IDC_STATIC_TABLE, OnStaticTable)
	ON_CBN_SELCHANGE(IDC_COMBO_CONSULTANCY, OnSelchangeComboConsultancy)
	ON_BN_CLICKED(IDC_BUTTON_CCMMRATES, OnButtonMmrates)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CConsultancyComponents message handlers

BOOL CConsultancyComponents::OnInitDialog() 
{
	CDialog::OnInitDialog();
	m_CComponentCtrl.SetCurSel(0);
	m_TableValues.SetSize(8);
	m_TableRates.SetSize(8);
	
	// TODO: Add extra initialization here
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

CString CConsultancyComponents::GetComponent()
{
	return m_strCComponent;
}

void CConsultancyComponents::OnStaticTable() 
{
	m_StaticTable.Empty();
	UpdateData(0);// clear the table panel

	if(m_bNoCalc)
	{
		m_StaticTable.Append(m_strCComponent);
		m_StaticTable.Append(_T("\n"));
	m_StaticTable+=m_TableHead;
	}
	else
	{
	CString str;
	m_StaticTable = m_TableHead;
	for(int j = 0; j < m_nCount; j++)
	{
		if(j == 0)
		{
			str.Format(IDS_CC_FIRST, m_TableValues[j], m_TableRates[j] * 100.0);
			m_StaticTable+=str;
		}
		else if( j == m_nCount - 1)
		{
			str.Format(IDS_CC_ABOVE, m_TableValues[j], m_TableRates[j] * 100.0);
			m_StaticTable+=str;
		}
	else
		{
		str.Format(IDS_CC_NEXT, m_TableValues[j],m_TableRates[j] * 100.0);
		m_StaticTable+=str;
		}
	}
	}
	UpdateData(0);// update static control
	
}


void CConsultancyComponents::OnSelchangeComboConsultancy() 
{
	m_index = m_CComponentCtrl.GetCurSel();
	m_CComponentCtrl.GetLBText(m_index, m_strCComponent);
	switch(m_index)
	{
	case 0:// Perimeter
		Perimeter();
		break;
	case 1:// Layout
		Layout();
		break;
	case 2:// Topo
		Topo();
		break;
	case 3:// Developed
		Developed();
		break;
	case 4:// Detail survey
		Detailing();
		break;
	case 5:
		Mapping();
		break;
	case 6:
		HorizControl();
		break;
	case 7:
		VertControl();
		break;
	case 8:
		AreaSurveys();
		break;
	case 9:
		MapFromPhoto();
	case 10:
		RemoteSense();
		break;
	case 11:
		Triangulation();
		break;
	case 12:
		Doppler();
		break;
	case 13:
		GPS();
		break;
	case 14:
		Engineering();
		break;
	case 15:
		Litigation();
		break;
	case 16:
		Arbitration();
		break;
	case 17:
		Reimbusibles();
		break;
	}
	m_StaticFee.Format(IDS_CC_FEE, m_Fee);
	OnStaticTable();
	UpdateData(0);// Update Static Control
	
}

double CConsultancyComponents::ccc()
{
      m_Fee = 0.0;
	  double value, rate, pvalue = m_ProjectValue;
	  for(int i = 0; i < m_nCount; i++)
	  {
        value = m_TableValues.GetAt(i);
		rate = m_TableRates.GetAt(i);
//		if(pvalue > value )
//		{
 //       pvalue = pvalue - value;
        m_Fee = m_Fee + value * rate;
//		}
 //       else 
  //      m_Fee = m_Fee + pvalue * rates;
	  }
	  return m_Fee;
    m_bNoCalc = FALSE;

}

void CConsultancyComponents::Perimeter()
{
	  double pvalue = m_ProjectValue;
	  m_TableHead.Format(IDS_CP_TABHEAD);
	  m_TableRates.SetAt(0, 0.025);
      m_TableRates.SetAt(1, 0.015);
      m_TableRates.SetAt(2, 0.0015);
      m_TableRates.SetAt(3, 0.0010);

      m_TableValues.SetAt(0, 0.0);
  	  m_TableValues.SetAt(1, 0.0);
  	  m_TableValues.SetAt(2, 0.0);
  	  m_TableValues.SetAt(3, 0.0);
	  m_TableValues.SetAt(0, __min(500000.0, pvalue));
      if(pvalue > 500000.0)
		  m_TableValues.SetAt(1, __min(500000.0, pvalue - 500000.0));
      if(pvalue > 1000000.0)
		  m_TableValues.SetAt(2, __min(4000000.0, pvalue - 1000000.0));
      if(pvalue > 5000000.0)
		  m_TableValues.SetAt(3, pvalue - 5000000.0);
      m_nCount = 4;
	  ccc();
    m_bNoCalc = FALSE;

}

void CConsultancyComponents::Layout()
{
	  double pvalue = m_ProjectValue;
	  m_TableHead.Format(IDS_CL_TABHEAD);
      m_TableRates.SetAt(0, 0.0125);
      m_TableRates.SetAt(1, 0.0075);
      m_TableRates.SetAt(2, 0.0010);
      m_TableRates.SetAt(3, 0.0005);

      m_TableValues.SetAt(0, 0.0);
  	  m_TableValues.SetAt(1, 0.0);
  	  m_TableValues.SetAt(2, 0.0);
  	  m_TableValues.SetAt(3, 0.0);
	  m_TableValues.SetAt(0, __min(500000.0, pvalue));
      if(pvalue > 500000.0)
		  m_TableValues.SetAt(1, __min(500000.0, pvalue - 500000.0));
      if(pvalue > 1000000.0)
		  m_TableValues.SetAt(2, __min(4000000.0, pvalue - 1000000.0));
      if(pvalue > 5000000.0)
		  m_TableValues.SetAt(3, pvalue - 5000000.0);
      m_nCount = 4;
	  ccc();
    m_bNoCalc = FALSE;

}

void CConsultancyComponents::Topo()
{
	  double pvalue = m_ProjectValue;
	  m_TableHead.Format(IDS_CT_TABHEAD);
	  m_TableRates.SetAt(0, 0.01);
      m_TableRates.SetAt(1, 0.0075);
      m_TableRates.SetAt(2, 0.0010);
      m_TableRates.SetAt(3, 0.0005);

      m_TableValues.SetAt(0, 0.0);
  	  m_TableValues.SetAt(1, 0.0);
  	  m_TableValues.SetAt(2, 0.0);
  	  m_TableValues.SetAt(3, 0.0);
	  m_TableValues.SetAt(0, __min(500000.0, pvalue));
      if(pvalue > 500000.0)
		  m_TableValues.SetAt(1, __min(500000.0, pvalue - 500000.0));
      if(pvalue > 1000000.0)
		  m_TableValues.SetAt(2, __min(4000000.0, pvalue - 1000000.0));
      if(pvalue > 5000000.0)
		  m_TableValues.SetAt(3, pvalue - 5000000.0);
      m_nCount = 4;
	  ccc();
    m_bNoCalc = FALSE;
}

void CConsultancyComponents::Developed()
{
	  double pvalue = m_ProjectValue;
	  m_TableHead.Format(IDS_CDP_TABHEAD);
	  m_TableRates.SetAt(0, 0.030);
      m_TableRates.SetAt(1, 0.0275);
      m_TableRates.SetAt(2, 0.0250);
      m_TableRates.SetAt(3, 0.0225);
      m_TableRates.SetAt(4, 0.020);
      m_TableRates.SetAt(5, 0.0175);
      m_TableRates.SetAt(6, 0.0150);
      m_TableRates.SetAt(7, 0.0100);

      m_nCount = 8;
	  for(int i = 0; i < m_nCount; i++)
		  m_TableValues.SetAt(i, 0.0);

      m_TableValues.SetAt(0, __min(5000000.0, pvalue));
	  if(pvalue > 5000000.0)
		   m_TableValues.SetAt(1, __min(10000000.0, pvalue - 5000000.0));
	  if(pvalue > 15000000.0)
		   m_TableValues.SetAt(2, __min(15000000.0, pvalue - 15000000.0));
	  if(pvalue > 30000000.0)
		   m_TableValues.SetAt(3, __min(45000000.0, pvalue - 30000000.0));
	  if(pvalue > 75000000.0)
		   m_TableValues.SetAt(4, __min(75000000.0, pvalue - 75000000.0));
	  if(pvalue > 150000000.0)
		   m_TableValues.SetAt(5, __min(150000000.0, pvalue - 150000000.0));
	  if(pvalue > 300000000.0)
		   m_TableValues.SetAt(6, __min(200000000.0, pvalue - 300000000.0));
	  if(pvalue > 500000000.0)
		   m_TableValues.SetAt(7, pvalue - 500000000.0);
	  ccc();
    m_bNoCalc = FALSE;

}


void CConsultancyComponents::Mapping()
{
	  double pvalue = m_ProjectValue;
 	  m_TableHead.Format(IDS_CSM_TABHEAD);
      m_TableRates.SetAt(0, 0.0475);
      m_TableRates.SetAt(1, 0.0450);
      m_TableRates.SetAt(2, 0.0425);
      m_TableRates.SetAt(3, 0.0400);
      m_TableRates.SetAt(4, 0.0350);
      m_TableRates.SetAt(5, 0.0300);
      m_TableRates.SetAt(6, 0.0250);
      m_TableRates.SetAt(7, 0.0175);

      m_nCount = 8;
	  for(int i = 0; i < m_nCount; i++)
		  m_TableValues.SetAt(i, 0.0);

      m_TableValues.SetAt(0, __min(5000000.0, pvalue));
	  if(pvalue > 5000000.0)
		   m_TableValues.SetAt(1, __min(10000000.0, pvalue - 5000000.0));
	  if(pvalue > 15000000.0)
		   m_TableValues.SetAt(2, __min(15000000.0, pvalue - 15000000.0));
	  if(pvalue > 30000000.0)
		   m_TableValues.SetAt(3, __min(45000000.0, pvalue - 30000000.0));
	  if(pvalue > 75000000.0)
		   m_TableValues.SetAt(4, __min(75000000.0, pvalue - 75000000.0));
	  if(pvalue > 150000000.0)
		   m_TableValues.SetAt(5, __min(150000000.0, pvalue - 150000000.0));
	  if(pvalue > 300000000.0)
		   m_TableValues.SetAt(6, __min(200000000.0, pvalue - 300000000.0));
	  if(pvalue > 500000000.0)
		   m_TableValues.SetAt(7, pvalue - 500000000.0);
	  ccc();
    m_bNoCalc = FALSE;
}

double CConsultancyComponents::GetFee()
{
	return m_Fee;
}

void CConsultancyComponents::SetProjectValue(double value)
{
	m_ProjectValue = value;
}

void CConsultancyComponents::Detailing()
{
	  double pvalue = m_ProjectValue;
	  m_TableHead.Format(IDS_CDP_TABHEAD);
	  m_TableRates.SetAt(0, 0.030);
      m_TableRates.SetAt(1, 0.0275);
      m_TableRates.SetAt(2, 0.0250);
      m_TableRates.SetAt(3, 0.0225);
      m_TableRates.SetAt(4, 0.020);
      m_TableRates.SetAt(5, 0.0175);
      m_TableRates.SetAt(6, 0.0150);
      m_TableRates.SetAt(7, 0.0100);

      m_nCount = 8;
	  for(int i = 0; i < m_nCount; i++)
		  m_TableValues.SetAt(i, 0.0);

      m_TableValues.SetAt(0, __min(5000000.0, pvalue));
	  if(pvalue > 5000000.0)
		   m_TableValues.SetAt(1, __min(10000000.0, pvalue - 5000000.0));
	  if(pvalue > 15000000.0)
		   m_TableValues.SetAt(2, __min(15000000.0, pvalue - 15000000.0));
	  if(pvalue > 30000000.0)
		   m_TableValues.SetAt(3, __min(45000000.0, pvalue - 30000000.0));
	  if(pvalue > 75000000.0)
		   m_TableValues.SetAt(4, __min(75000000.0, pvalue - 75000000.0));
	  if(pvalue > 150000000.0)
		   m_TableValues.SetAt(5, __min(150000000.0, pvalue - 150000000.0));
	  if(pvalue > 300000000.0)
		   m_TableValues.SetAt(6, __min(200000000.0, pvalue - 300000000.0));
	  if(pvalue > 500000000.0)
		   m_TableValues.SetAt(7, pvalue - 500000000.0);
	  m_Fee = 0.2 * ccc();
    m_bNoCalc = FALSE;

}

void CConsultancyComponents::AreaSurveys()
{
    m_bNoCalc = FALSE;
	Mapping();
}

void CConsultancyComponents::MapFromPhoto()
{
    m_bNoCalc = FALSE;
	Mapping();
}

void CConsultancyComponents::RemoteSense()
{
    m_bNoCalc = FALSE;
	Mapping();
}

void CConsultancyComponents::Imagery()
{
    m_bNoCalc = FALSE;
	Mapping();
}

void CConsultancyComponents::Hydro()
{
    m_bNoCalc = FALSE;
	Mapping();
}

void CConsultancyComponents::Triangulation()
{
	  m_bNoCalc = TRUE;
	  m_TableHead.Format(IDS_CC_NOTAB);
}

void CConsultancyComponents::Doppler()
{
	  m_bNoCalc = TRUE;
	  m_TableHead.Format(IDS_CC_NOTAB);
}

void CConsultancyComponents::GPS()
{
	  m_bNoCalc = TRUE;
	  m_TableHead.Format(IDS_CC_NOTAB);
}

void CConsultancyComponents::Engineering()
{
	  m_bNoCalc = TRUE;
	  m_TableHead.Format(IDS_CC_NOTAB);

}

void CConsultancyComponents::Litigation()
{
	  m_TableHead.Format(IDS_CC_NOTAB);
	  m_bNoCalc = TRUE;

}

void CConsultancyComponents::Arbitration()
{
	  m_TableHead.Format(IDS_CC_NOTAB);
	  m_bNoCalc = TRUE;

}

void CConsultancyComponents::Reimbusibles()
{
	  m_ReimExpense = m_Fee * 0.05;
	  m_bNoCalc = TRUE;
	  m_TableHead.Format(IDS_CC_NOTAB);

}

void CConsultancyComponents::VertControl()
{
	  m_bNoCalc = TRUE;
	  m_TableHead.Format(IDS_CC_NOTAB);

}

void CConsultancyComponents::HorizControl()
{
	  m_bNoCalc = TRUE;
	  m_TableHead.Format(IDS_CC_NOTAB);

}

double CConsultancyComponents::GetReimbEx()
{
	return m_ReimExpense;
}

void CConsultancyComponents::OnButtonMmrates() 
{
		m_pp.SetDays((int)m_ProjectValue);
		if(m_pp.DoModal() == IDOK)
		{
		m_Fee = m_pp.GetFee();
		m_ProjectValue = (double)m_pp.GetValue();
		}
}

double CConsultancyComponents::GetProjectValue()
{
	return m_ProjectValue;
}
