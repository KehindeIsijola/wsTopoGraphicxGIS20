// DFCComponents.cpp : implementation file
//

#include "stdafx.h"
#include "Resource.h"
#include "ControlProperty.h"
#include "AsbuiltDetails.h"
#include "SettingOutDetails.h"
#include "DetailProperty.h"
#include "tpms\tpms.h"
#include "DFCComponents.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif
#pragma warning(disable : 6011) /* Ignore warnings for types macro redefinition */
#pragma warning(disable : 6031) /* Ignore warnings for types macro redefinition */
/////////////////////////////////////////////////////////////////////////////
// CDFCComponents dialog


CDFCComponents::CDFCComponents(CWnd* pParent /*=NULL*/)
	: CDialog(CDFCComponents::IDD, pParent)
{
	m_nis = TRUE;
	m_bNoCalc = FALSE;
	//{{AFX_DATA_INIT(CDFCComponents)
	m_strDFCComponent = _T("");
	m_StaticTable = _T("");
	m_StaticFee = _T("");
	m_Qty = _T("");
	m_QtyValue = _T("");
	//}}AFX_DATA_INIT
}


void CDFCComponents::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDFCComponents)
	DDX_Control(pDX, IDC_STATIC_QTY, m_QtyCtrl);
	DDX_Control(pDX, IDC_EDIT_QTY, m_QtyValueCtrl);
	DDX_Control(pDX, IDC_STATIC_FEE, m_StaticFeeCtrl);
	DDX_Control(pDX, IDC_STATIC_TABLE, m_StaticTableCtrl);
	DDX_Control(pDX, IDC_COMBO_DFC, m_DFCComponentCtrl);
	DDX_CBString(pDX, IDC_COMBO_DFC, m_strDFCComponent);
	DDX_Text(pDX, IDC_STATIC_TABLE, m_StaticTable);
	DDX_Text(pDX, IDC_STATIC_FEE, m_StaticFee);
	DDX_Text(pDX, IDC_STATIC_QTY, m_Qty);
	DDX_Text(pDX, IDC_EDIT_QTY, m_QtyValue);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDFCComponents, CDialog)
	//{{AFX_MSG_MAP(CDFCComponents)
	ON_CBN_SELCHANGE(IDC_COMBO_DFC, OnSelchangeComboDfc)
	ON_BN_CLICKED(IDC_STATIC_TABLE, OnStaticTable)
	ON_BN_CLICKED(IDC_CHECK_NIS, OnCheckNis)
	ON_BN_CLICKED(IDC_CHECK_ALT, OnCheckAlt)
	ON_WM_SHOWWINDOW()
	ON_BN_CLICKED(IDC_BUTTON_DMMRATES, OnButtonMmrates)
	ON_EN_CHANGE(IDC_EDIT_QTY, OnChangeEditQty)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDFCComponents message handlers

BOOL CDFCComponents::OnInitDialog() 
{
	CDialog::OnInitDialog();
	m_DFCComponentCtrl.SetCurSel(0);
	m_TableValues.SetSize(18);
	m_TableRates.SetSize(18);
	CheckDlgButton(IDC_CHECK_NIS, m_nis);
	// TODO: Add extra initialization here
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

CString CDFCComponents::GetComponent()
{
	return m_strDFCComponent;
}

void CDFCComponents::OnSelchangeComboDfc() 
{
	m_index = m_DFCComponentCtrl.GetCurSel();
	m_DFCComponentCtrl.GetLBText(m_index, m_strDFCComponent);
	m_Rate = m_TableRates.GetAt(m_index);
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
	case 3:// Control
		Control();
		break;
	case 4:// Detail Survey
		Detailing();
		break;
	case 5:
		PreliminarySurveys();
		break;
	case 6:
		CorridorMap();
		break;
	case 7:
		SettingOut();
		break;
	case 8:
		Construction();
		break;
	case 9:
		AsBuilt();
		break;
	case 10:
		Barthymetric();
		break;
	case 11:
		HydroOffshore();
		break;
	case 12:
		GPS();
		break;
	case 13:
		CourtApp();
		break;
	case 14:
		Compilation();
		break;
	case 15:
		ReEstablishments();
		break;
	}
	m_StaticFee.Format(IDS_CC_FEE, m_Fee);
	OnStaticTable();
	UpdateData(0);// Update Static Control
	
}



void CDFCComponents::OnStaticTable() 
{
	CString str;
	m_StaticTable.Empty();
	UpdateData(0);// clear the table panel

	if(m_bNoCalc)
	{
		m_StaticTable.Append(m_strDFCComponent);
		m_StaticTable.Append(_T("\n"));
		m_StaticTable+=m_TableHead;
	int i = m_order + 3 * m_type;
	str.Format(_T("= %f"),m_TableRates.GetAt(i));
	m_StaticTable+=str;
	}
	else
	{
	m_StaticTable = m_TableHead;

	for(int j = 0; j < m_nCount; j++)
	{
		if(j == 0)
		{
			str.Format(IDS_CC_FIRST, m_TableValues[j], m_TableRates[j] );
			m_StaticTable+=str;
		}
		else if( j == m_nCount - 1)
		{
			str.Format(IDS_CC_ABOVE, m_TableValues[j], m_TableRates[j]);
			m_StaticTable+=str;
		}
	else
		{
		str.Format(IDS_CC_NEXT, m_TableValues[j], m_TableRates[j]);
		m_StaticTable+=str;
		}
	}
	}
		UpdateData(0);// update static control
	
}

void CDFCComponents::SetProjectValue(double value)
{
	m_ProjectValue = value;
}

double CDFCComponents::GetFee()
{
	return m_Fee;
}

void CDFCComponents::Perimeter()
{
	  m_bNoCalc = FALSE;
	  m_TableHead.Format(IDS_DP_TABHEAD);
	  m_Qty.LoadString(IDS_SIZE_HA);
	  UpdateData(FALSE);
      m_TableRates.SetAt(0, 80000.0);
      m_TableRates.SetAt(1, 20625.0);
      m_TableRates.SetAt(2, 8500.0);
      m_TableRates.SetAt(3, 7000.0);
      m_TableRates.SetAt(4, 5640.0);
      m_TableRates.SetAt(5, 4610.0);
      m_TableRates.SetAt(6, 4510.0);
      m_TableRates.SetAt(7, 3600.0);
      m_TableRates.SetAt(8, 3450.0);
      m_TableRates.SetAt(9, 2900.0);
      m_TableRates.SetAt(10, 2500.0);
      m_TableRates.SetAt(11, 2500.0);
      m_nCount = 12;
      if(!m_nis)
	  {
	  m_TableRates.SetAt(12, 2000.0);
      m_TableRates.SetAt(13, 1500.0);
      m_TableRates.SetAt(14, 1000.0);
      m_TableRates.SetAt(15, 750.0);
      m_TableRates.SetAt(16, 500.0);
      m_TableRates.SetAt(17, 250.0);
	  }

      m_TableValues.SetAt(0, 1.0);
      for(int n = 1; n < 11; n++)
		  m_TableValues.SetAt(n, 5.0);
      m_TableValues.SetAt(11, 0.0);
      if(m_ProjectValue > 51.0)
		  m_TableValues.SetAt(11, m_ProjectValue - 51.0);

      if(!m_nis)
	  {
      m_TableValues.SetAt(11, 5.0);
      m_TableValues.SetAt(12, 150.0);
      m_TableValues.SetAt(13, 250.0);
      m_TableValues.SetAt(14, 500.0);
      m_TableValues.SetAt(15, 1000.0);
      m_TableValues.SetAt(16, 2500.0);
      m_TableValues.SetAt(17, 0.0);
      m_nCount = 18;
      if(m_ProjectValue > 4551.0)
		  m_TableValues.SetAt(17, m_ProjectValue - 4551.0);
	  }

      m_Fee = 0.0;
	  double rate, value, pvalue = m_ProjectValue;
	  BOOL finished = FALSE;
      for(int i = 0; i < m_nCount; i++)//DO i=1,l4 :perim2
	  {
        if(pvalue > m_TableValues.GetAt(i))//then
		{
        value=m_TableValues.GetAt(i);
        rate=m_TableRates.GetAt(i);
        pvalue-=value;
        m_Fee=m_Fee+value * rate;
		}
        else
		{
        value=m_TableValues.GetAt(i);
        rate=m_TableRates.GetAt(i);
        m_Fee+=pvalue * rate;
		return;
		}
	  }

}

void CDFCComponents::Layout()
{
	  m_bNoCalc = FALSE;
	  m_Qty.LoadString(IDS_PLOTS_NOS);
	  UpdateData(FALSE);
	  m_TableHead.Format(IDS_DL_TABHEAD);
	  m_nCount = 0;
	  m_Fee = 0.0;
	  
	  double pvalue = m_ProjectValue;
	  if(pvalue <= 5)//then
      m_Fee +=pvalue * 48000.0;
	  else if(pvalue > 5)
	  {
      m_Fee += 5.0 * 48000.0;// 1st 5 at 48000per plot
      m_Fee += (pvalue - 5.0) * 20000.0;// subs at 20000per plot
	  }

}

void CDFCComponents::Topo()
{
	  double rate, value, pvalue = m_ProjectValue;
	  m_bNoCalc = FALSE;
	  m_Fee = 0.0;
 	  m_Qty.LoadString(IDS_SIZE_HA);
	  UpdateData(FALSE);
	  m_TableHead.Format(IDS_DT_TABHEAD);
      m_TableRates.SetAt(0, 62000.0);
      m_TableRates.SetAt(1, 100000.0);
      m_TableRates.SetAt(2, 62000.0);
      m_TableValues.SetAt(0, __min(pvalue, 0.1) * 10.0);
	  m_TableValues.SetAt(1, __min(1.0, pvalue - 0.1));
      m_TableValues.SetAt(2, __max(0.0, pvalue - 1.1));// assume no extra
      m_nCount = 3;

    for(int i = 0; i < 3; i++)
	{
	   value = m_TableValues.GetAt(i);	
	   rate = m_TableRates.GetAt(i);	
	   m_Fee += value * rate;
	}

		
}

void CDFCComponents::Control()
{
    m_Fee = 0.0;
	m_bNoCalc = TRUE;
	m_Qty.LoadString(IDS_LENGTH_KM);
	UpdateData(FALSE);
    m_TableHead.Format(IDS_DC_TABHEAD);
	  
	  m_TableRates.SetAt(0, 248793.0);
      m_TableRates.SetAt(1, 124396.0);
      m_TableRates.SetAt(2, 82931.0);
      m_TableRates.SetAt(3, 203793.0);
      m_TableRates.SetAt(4, 101896.0);
      m_TableRates.SetAt(5, 67931.0);
      m_TableRates.SetAt(6, 158343.0);
      m_TableRates.SetAt(7, 79172.0);
      m_TableRates.SetAt(8, 52781.0);
	  m_nCount = 3;		  
	  CControlProperty cp;
	  cp.m_ControlDistance = int(m_ProjectValue);
	  if(cp.DoModal() == IDOK)
	  {
	  m_type = cp.GetControlTypeNo();
	  m_order = cp.GetControlOrderNo();
	  m_strDFCComponent = m_strDFCComponent + _T(" ") + cp.GetType();
	  m_DFCComponentCtrl.InsertString(m_index, m_strDFCComponent);
//type = 0, 1, 2 :both, horizontal, vertical
// order = 0, 1, 2 : 1st, 2nd, 3rd
	  double rate, pvalue = m_ProjectValue;
	  int i = m_order + 3 * m_type;
	  rate = m_TableRates.GetAt(i);
	  m_Fee += pvalue * rate;
	  }
}

void CDFCComponents::AsBuilt()
{
	  m_bNoCalc = FALSE;
	  m_TableHead.Format(IDS_DA_TABHEAD);
  	  m_Qty.LoadString(IDS_SIZE_HA);
	  UpdateData(FALSE);
      int menu;
	  
	  m_TableRates.SetAt(0, 248793.0);
      m_TableRates.SetAt(1, 124396.0);
      m_TableRates.SetAt(2, 82931.0);
      m_TableRates.SetAt(3, 203793.0);
      m_TableRates.SetAt(4, 101896.0);
      m_TableRates.SetAt(5, 67931.0);
      m_TableRates.SetAt(6, 158343.0);
      m_TableRates.SetAt(7, 79172.0);
      m_TableRates.SetAt(8, 52781.0);
      
	  CAsbuiltDetails ad;
	  if(ad.DoModal() == IDOK)
	  {
	  menu = ad.GetNo();
	  m_strDFCComponent = m_strDFCComponent + _T(" ") + ad.GetType();
	  m_DFCComponentCtrl.InsertString(m_index, m_strDFCComponent);
      if(menu == 0)
	  {
	  m_type = 0;
      m_order = 2;
	  }
      else if(menu == 1)
	  {
      m_type = 1;
	  m_order = 2;
	  }
      else if(menu == 2)
	  {
      m_type = 1;
      m_order = 2;
	  }
	m_nCount = 3;
	m_Fee = 0;
//type = 0, 1, 2 :horizontal, vertical, both
// order = 0, 1, 2 : 1st, 2nd, 3rd
	  double rate, pvalue = m_ProjectValue;
	  int i = m_order + 3 * m_type;
	  rate = m_TableRates.GetAt(i);
	  m_Fee += pvalue * rate;
	  }

}

void CDFCComponents::OnCheckNis() 
{
	m_nis = TRUE;	
}

void CDFCComponents::OnCheckAlt() 
{
	m_nis = FALSE;	
}

void CDFCComponents::Detailing()
{
	  m_bNoCalc = FALSE;
	  m_TableHead.Format(IDS_DD_TABHEAD);
	  m_Qty.LoadString(IDS_SIZE_HA);
	  UpdateData(FALSE);
	  m_TableRates.SetAt(0, 50000.0);
      m_TableRates.SetAt(1, 75000.0);
      m_TableRates.SetAt(2, 100000.0);
	  m_Fee = 0;
	  m_nCount = 3;
	  
	  int density;
	  double rate, pvalue = m_ProjectValue;
	  CDetailProperty dp;
	  if(dp.DoModal() == IDOK)
	  {
	  density = dp.GetDetailNo();
	  if(density < 0 || density > 2)
		  return;
	  m_strDFCComponent = m_strDFCComponent + _T(" ") + dp.GetType();
	  m_DFCComponentCtrl.InsertString(m_index, m_strDFCComponent);
	  rate = m_TableRates.GetAt(density);	
      m_Fee += pvalue * rate;
	  }

}

void CDFCComponents::SettingOut()
{
	  m_bNoCalc = FALSE;
	  m_TableHead.Format(IDS_DSO_TABHEAD);
 	  m_Qty.LoadString(IDS_LENGTH_KM);
	  UpdateData(FALSE);
      int  menu;
	  m_TableRates.SetAt(0, 50000.0);
      m_TableRates.SetAt(1, 75000.0);
      m_TableRates.SetAt(2, 100000.0);
	  m_Fee = 0.0;
	  m_nCount = 3;		
      CSettingOutDetails sod;
	  if(sod.DoModal() == IDOK)
	  {
	  menu = sod.GetTypeNo();
	  m_strDFCComponent = m_strDFCComponent + _T(" ") + sod.GetType();
	  m_DFCComponentCtrl.InsertString(m_index, m_strDFCComponent);

      if(menu == 0)
	  {
      m_type = 0;
      m_order = 2;
	  }
      else if(menu == 1)
	  {
      m_type=1;
      m_order=1;
	  }
      else if(menu == 2)
	  {
      m_type=2;
      m_order=2;
      }

//type = 0, 1, 2 :horizontal, vertical, both
// order = 0, 1, 2 : 1st, 2nd, 3rd
	  double rate, pvalue = m_ProjectValue;
	  int i = m_order + 3 * m_type;
	  rate = m_TableRates.GetAt(i);
	  m_Fee += pvalue * rate;
	  }
}

void CDFCComponents::PreliminarySurveys()
{
	  m_bNoCalc = TRUE;
	  m_Qty.LoadString(IDS_SIZE_HA);
	  UpdateData(FALSE);
	  m_TableHead.Format(IDS_MMR_REF);
//	  m_TableHead.Format(IDS_DPRE_TABHEAD);

}

void CDFCComponents::CorridorMap()
{
	  m_bNoCalc = TRUE;
	  m_Qty.LoadString(IDS_LENGTH_KM);
	  UpdateData(FALSE);
	  m_TableHead.Format(IDS_MMR_REF);
//	  m_TableHead.Format(IDS_DCM_TABHEAD);

}

void CDFCComponents::Construction()
{
	  m_bNoCalc = TRUE;
	  m_Qty.LoadString(IDS_SIZE_HA);
	  UpdateData(FALSE);
	  m_TableHead.Format(IDS_MMR_REF);
//	  m_TableHead.Format(IDS_DC_TABHEAD);

}

void CDFCComponents::Astro()
{
	  m_bNoCalc = TRUE;
	  m_Qty.LoadString(IDS_DAY_NOS);
	  UpdateData(FALSE);
	  m_TableHead.Format(IDS_MMR_REF);
//	  m_TableHead.Format(IDS_DAS_TABHEAD);

}

void CDFCComponents::ReEstablishments()
{
	  m_bNoCalc = TRUE;
	  m_Qty.LoadString(IDS_NUMBER_POINTS);
	  UpdateData(FALSE);
	  m_TableHead.Format(IDS_MMR_REF);
//	  m_TableHead.Format(IDS_DRE_TABHEAD);

}

void CDFCComponents::Compilation()
{
	  m_Qty.LoadString(IDS_SIZE_HA);
	  UpdateData(FALSE);
	  m_bNoCalc = TRUE;
	  m_TableHead.Format(IDS_MMR_REF);
//	  m_TableHead.Format(IDS_DPC_TABHEAD);

}

void CDFCComponents::GPS()
{
	  m_bNoCalc = TRUE;
	  m_Qty.LoadString(IDS_NUMBER_POS);
	  UpdateData(FALSE);
	  m_TableHead.Format(IDS_MMR_REF);
//	  m_TableHead.Format(IDS_DGPS_TABHEAD);

}


void CDFCComponents::HydroOffshore()
{
	  m_bNoCalc = TRUE;
	  m_Qty.LoadString(IDS_LENGTH_KM);
	  UpdateData(FALSE);
	  m_TableHead.Format(IDS_MMR_REF);
//	  m_TableHead.Format(IDS_DHO_TABHEAD);

}

void CDFCComponents::Barthymetric()
{
	  m_bNoCalc = TRUE;
	  m_Qty.LoadString(IDS_LENGTH_KM);
	  UpdateData(FALSE);
	  m_TableHead.Format(IDS_MMR_REF);
//	  m_TableHead.Format(IDS_DB_TABHEAD);

}

void CDFCComponents::CourtApp()
{
	  m_bNoCalc = TRUE;
	  m_Qty.LoadString(IDS_LENGTH_KM);
	  UpdateData(FALSE);
	  m_TableHead.Format(IDS_MMR_REF);
//	  m_TableHead.Format(IDS_DCA_TABHEAD);

}

double CDFCComponents::GetRate()
{
	return m_Rate;
}

void CDFCComponents::OnShowWindow(BOOL bShow, UINT nStatus) 
{
	CDialog::OnShowWindow(bShow, nStatus);
	OnSelchangeComboDfc();	
}



void CDFCComponents::OnButtonMmrates() 
{
		m_pp.SetDays((int)m_ProjectValue);
		if(m_pp.DoModal() == IDOK)
		{
		m_Fee = m_pp.GetFee();
		m_ProjectValue = (double)m_pp.GetValue();
		}
	
}

double CDFCComponents::GetProjectValue()
{
	return m_ProjectValue;
}

void CDFCComponents::OnChangeEditQty() 
{
	UpdateData();
	m_ProjectValue = s2d(m_QtyValue);
	OnSelchangeComboDfc(); 	
}
