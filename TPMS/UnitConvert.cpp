// UnitConvert.cpp : implementation file
//

#include "stdafx.h"
#include "TPMS.h"
#include "UnitConvert.h"
#include "..\TpSymbols.h"


// CUnitConvert dialog

IMPLEMENT_DYNAMIC(CUnitConvert, CDialog)

CUnitConvert::CUnitConvert(CWnd* pParent /*=NULL*/)
	: CDialog(CUnitConvert::IDD, pParent)
	, m_Value(0)
	, m_Type(_T("LENGTH"))
	, m_Unit(_T("m"))
	, m_Result(_T(""))
{

}

CUnitConvert::~CUnitConvert()
{
}

void CUnitConvert::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LIST_CONVERSION, m_listConversion);
	DDX_Control(pDX, IDC_COMBO_CONVERT, m_TypeComboCtrl);
	DDX_Control(pDX, IDC_COMBO_UNITS, m_UnitComboCtrl);
	DDX_Control(pDX, IDC_EDIT1, m_ValueCtrl);
	DDX_Text(pDX, IDC_EDIT1, m_Value);
}


BEGIN_MESSAGE_MAP(CUnitConvert, CDialog)
	ON_CBN_SELCHANGE(IDC_COMBO_CONVERT, &CUnitConvert::OnCbnSelchangeComboConvert)
	ON_CBN_SELCHANGE(IDC_COMBO_UNITS, &CUnitConvert::OnCbnSelchangeComboUnits)
	ON_EN_CHANGE(IDC_EDIT1, &CUnitConvert::OnEnChangeEdit1)
	ON_NOTIFY(NM_CLICK, IDC_LIST_CONVERSION, &CUnitConvert::OnNMClickListConversion)
END_MESSAGE_MAP()


// CUnitConvert message handlers

BOOL CUnitConvert::OnInitDialog()
{
	CDialog::OnInitDialog();
	m_Area.Add("Acre");
	m_Area.Add("sq.ft");
	m_Area.Add("sq.yd");
	m_Area.Add("sq.inch");
	m_Area.Add("sq.mile");
	m_Area.Add("sq.mm");
	m_Area.Add("sq.cm");
	m_Area.Add("sq.m");
	m_Area.Add("Hectare");
	m_Area.Add("sq.km");

	m_Length.Add("mm");
	m_Length.Add("cm");
	m_Length.Add("m");
	m_Length.Add("km");
	m_Length.Add("inch");
	m_Length.Add("feet");
	m_Length.Add("yard");
	m_Length.Add("mile");

	m_Volume.Add("ml");
	m_Volume.Add("cubic mm");
	m_Volume.Add("litre");
	m_Volume.Add("cubic cm");
	m_Volume.Add("cubic m");
	m_Volume.Add("cubic inch");
	m_Volume.Add("gallon");
	m_Volume.Add("Liq. pt");
	m_Volume.Add("Liq. oz");
	m_Volume.Add("Fluid oz");
	m_Volume.Add("Barrel");

	m_Weight.Add("mg");
	m_Weight.Add("g");
	m_Weight.Add("Kg");
	m_Weight.Add("ton");
	m_Weight.Add("ounce");
	m_Weight.Add("stone");

	CString str(_T("Unit"));
	int r = 200;
	for(int i = 0; i < 2; i++)// 2-column table
//	{
//	str.LoadString(IDS_UNIT);
	 m_listConversion.InsertColumn(i, str, LVCFMT_LEFT, (i + 1)*r,1);
	str=_T("Value");
//	}
	CStringArray v;
	int i = 0;
		for(i=0; i < m_Length.GetSize(); i++)
		v[i] = _T("0.0");
	m_TypeComboCtrl.SetCurSel(1);// type is length
	m_UnitComboCtrl.SetCurSel(2);// unit is m
	InsertItems(m_Length, v);
	// TODO:  Add extra initialization here

	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE
}

void CUnitConvert::InsertItems(CStringArray& Unit, CStringArray& Value)
{
	int i, inewitem;
	LVITEM lvitem;
	m_listConversion.DeleteAllItems();

	int size = Unit.GetSize();
	for(i = 0; i < size; i++)
	{
		lvitem.mask = LVIF_TEXT;
		lvitem.iItem = 0;
		lvitem.iSubItem = 0;
		lvitem.pszText = Unit[i].GetBuffer();
		inewitem = m_listConversion.InsertItem(&lvitem);

		lvitem.mask = LVIF_TEXT;
		lvitem.iItem = 0;
		lvitem.iSubItem = 1;
		lvitem.pszText = Value[i].GetBuffer();
		inewitem = m_listConversion.SetItem(&lvitem);
	}
}


void CUnitConvert::Convert(CString& Type, CString& Unit, double Value)
{
	m_Results.SetSize(0);
	if(Type == "VOLUME")
	{
		if(Unit == m_Volume[0])
			Value = Value * 0.001;//ml to litre
		else if(Unit == m_Volume[1])
			Value = Value * 0.000001;
		else if(Unit == m_Volume[2])
			Value = Value *1.0;
		else if(Unit == m_Volume[3])
			Value = Value * 0.001;
		else if(Unit == m_Volume[4])
			Value = Value * 1000.0;
		else if(Unit == m_Volume[5])
			Value = Value *  CUBICINCH_TO_LITRE;
		else if(Unit == m_Volume[6])
			Value = Value * GALLION_TO_LITRE;
		else if(Unit == m_Volume[7])
			Value = Value * LIQUIDPT_TO_LITRE;
		else if(Unit == m_Volume[8])
			Value = Value * LIQUIDOZ_TO_LITRE;
		else if(Unit == m_Volume[9])
			Value = Value * FLUIDOZ_TO_LITRE;
		else if(Unit == m_Volume[10])
			Value = Value * BARREL_TO_LITRE;

// Value in l
		m_Results.SetSize(11);
		m_Results[0].Format(_T("%f"), Value * 1000.0);
		m_Results[1].Format(_T("%f"), Value * 1000000.0);
		m_Results[2].Format(_T("%f"), Value);
		m_Results[3].Format(_T("%f"), Value * 1000.0);
		m_Results[4].Format(_T("%f"), Value * 0.001);
		m_Results[5].Format(_T("%f"), Value * 61.02374409);//1.0/LITRE_TO_CUBICINCH
		m_Results[6].Format(_T("%f"), Value / GALLION_TO_LITRE);// litre to gallion
		m_Results[7].Format(_T("%f"), Value / LIQUIDPT_TO_LITRE);
		m_Results[8].Format(_T("%f"), Value / LIQUIDOZ_TO_LITRE);
		m_Results[9].Format(_T("%f"), Value / FLUIDOZ_TO_LITRE);
		m_Results[10].Format(_T("%f"), Value / BARREL_TO_LITRE);
	}
	else if(Type == "LENGTH")
	{
		if(Unit == m_Length[0])
			Value = Value * 0.001;
		else if(Unit == m_Length[1])
			Value = Value * 0.01;
		else if(Unit == m_Length[2])
			Value = Value *1.0;
		else if(Unit == m_Length[3])
			Value = Value * 1000.0;
		else if(Unit == m_Length[4])
			Value = Value * INCH_TO_METERS;
		else if(Unit == m_Length[5])
			Value = Value * FOOT_TO_METERS;
		else if(Unit == m_Length[6])
			Value = Value * YARD_TO_METERS;
		else if(Unit == m_Length[7])
			Value = Value * MILE_TO_METERS;
// Value in m
		m_Results.SetSize(8);
		m_Results[0].Format(_T("%f"), Value * 1000.0);
		m_Results[1].Format(_T("%f"), Value * 100.0);
		m_Results[2].Format(_T("%f"), Value);
		m_Results[3].Format(_T("%f"), Value * 0.001);
		m_Results[4].Format(_T("%f"), Value * 1.0/INCH_TO_METERS);
		m_Results[5].Format(_T("%f"), Value * 1.0/FOOT_TO_METERS);
		m_Results[6].Format(_T("%f"), Value * 1.0/YARD_TO_METERS);
		m_Results[7].Format(_T("%f"), Value * 1.0/MILE_TO_METERS);
	}
	else if(Type == "AREA")
	{
		if(Unit == m_Area[0])
			Value = Value * ACRE_TO_SQMETER;
		else if(Unit == m_Area[1])
			Value = Value * SQFOOT_TO_SQMETER;
		else if(Unit == m_Area[2])
			Value = Value * SQYARD_TO_SQMETER;
		else if(Unit == m_Area[3])
			Value = Value * SQINCH_TO_SQMETERS;
		else if(Unit == m_Area[4])
			Value = Value * SQMILE_TO_SQMETERS;
		else if(Unit == m_Area[5])
			Value = Value * 0.000001;
		else if(Unit == m_Area[6])
			Value = Value * 0.0001;
		else if(Unit == m_Area[7])
			Value = Value;// sq m
		else if(Unit == m_Area[8])
			Value = Value * 10000;
		else if(Unit == m_Area[9])
			Value = Value * 1000000.0;
												// same as...
// Value in m
		m_Results.SetSize(10);
		m_Results[0].Format(_T("%f"), Value /ACRE_TO_SQMETER);//*SQM_TO_ACRE
		m_Results[1].Format(_T("%f"), Value /SQFOOT_TO_SQMETER);//* SQM_TO_SQFEET;
		m_Results[2].Format(_T("%f"), Value /SQYARD_TO_SQMETER);//* SQM_TO_SQYARD;
		m_Results[3].Format(_T("%f"), Value /SQINCH_TO_SQMETERS);//* SQM_TO_SQINCH;
		m_Results[4].Format(_T("%f"), Value /SQMILE_TO_SQMETERS);//* SQM_TO_SQML;
		m_Results[5].Format(_T("%f"), Value * 0.000001);//SQM_TO_SQMM;
		m_Results[6].Format(_T("%f"), Value * 10000.0);//SQM_TO_SQCM;
		m_Results[7].Format(_T("%f"), Value);//vqlue in sqm;
		m_Results[8].Format(_T("%f"), Value * 0.0001);//SQM_TO_HECTARE;
		m_Results[9].Format(_T("%f"), Value * 0.000001);//SQM_TO_SQKM;
	}
	else if(Type == "Weight")
	{
		;
	}
}

void CUnitConvert::OnCbnSelchangeComboConvert()
{
	// TODO: Add your control notification handler code here
	m_TypeComboCtrl.GetLBText(m_TypeComboCtrl.GetCurSel(), m_Type);

// Delete every item from the unit combo box.
	for (int i = m_UnitComboCtrl.GetCount() - 1; i >= 0; i--)
		{
			m_UnitComboCtrl.DeleteString(i);
		}


	if(m_Type == "VOLUME")
	{
		for (int i = 0; i < m_Volume.GetSize(); i++)
		{
			m_UnitComboCtrl.AddString(m_Volume[i]);
		}

	}
	else if(m_Type == "LENGHT")
	{
		for (int i = 0; i < m_Length.GetSize(); i++)
		{
			m_UnitComboCtrl.AddString(m_Volume[i]);
		}
	}
	else if(m_Type == "AREA")
	{
		for (int i = 0; i < m_Area.GetSize(); i++)
		{
			m_UnitComboCtrl.AddString(m_Volume[i]);
		}
	}
	else if(m_Type == "WEIGHT")
	{
		;
	}
}

void CUnitConvert::OnCbnSelchangeComboUnits()
{
	// TODO: Add your control notification handler code here
	m_UnitComboCtrl.GetLBText(m_UnitComboCtrl.GetCurSel(), m_Unit);
}

void CUnitConvert::OnEnChangeEdit1()
{
	UpdateData();
	Convert(m_Type, m_Unit, m_Value);
	if(m_Type == "Volume")
	{
		InsertItems(m_Volume, m_Results);
	}
	else if(m_Type == "Length")
	{
		InsertItems(m_Length, m_Results);
	}
	else if(m_Type == "Area")
	{
		InsertItems(m_Area, m_Results);
	}
	else if(m_Type == "Weight")
	{
		;
	}
	// TODO:  Add your control notification handler code here
}

void CUnitConvert::OnNMClickListConversion(NMHDR *pNMHDR, LRESULT *pResult)
{
//	LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<NMITEMACTIVATE>(pNMHDR);
	// TODO: Add your control notification handler code here
	int iItem = ((CListCtrl*)GetDlgItem(pNMHDR->idFrom))->GetHotItem();
//	iItem = pNMItemActivate->iItem;
	m_Result = m_Results[iItem];
	*pResult = 0;
}
