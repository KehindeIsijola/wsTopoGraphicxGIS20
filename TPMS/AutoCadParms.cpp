// AutoCadParms.cpp : implementation file
//

#include "stdafx.h"
#include "TPMS.h"
#include "AutoCadParms.h"
#include "afxdialogex.h"

#pragma warning(disable : 4244) /* Ignore warnings for types macro redefinition */


// CAutoCadParms dialog

IMPLEMENT_DYNAMIC(CAutoCadParms, CDialogEx)

CAutoCadParms::CAutoCadParms(CWnd* pParent /*=NULL*/)
	: CDialogEx(CAutoCadParms::IDD, pParent)
	, m_PlanNo(_T(""))
	, m_SurName(_T(""))
	, m_TitleOfSurvey(_T(""))
	, m_Locality(_T(""))
	, m_LGA(_T(""))
	, m_ScaleText(_T("500.0"))
	, m_dbTextSize(0.0)
	, m_beaconIdTextSize(0.0)
	, m_coordTextSize(0.0)
	, m_PlanNoTextSize(0.0)
	, m_SurNameTextSize(0.0)
	, m_DateTextSize(0.0)
	, m_TitleTextSize(0.0)
	, m_TitleBuddyTextSize(0.0)
	, m_PointStyle(0.0)
	, m_OrientTextSize(0.0)
	, m_ScaleTextSize(0.0)
	, m_OrPlanItemsTextSize(0.0)
	, m_AreaListingTextSize(0.0)
	, m_AreaTextSize(0.0)
	, m_CurrentValue(_T(""))
	, m_CurrentValue2(_T(""))
	, m_iSelected(0)
	, m_BorderGap(20.0)
	, m_Spr(_T(""))
	, m_DateOfSurvey(_T(""))
    , m_ShowArea(true)
    , m_BlockPlotTextSize(0.0)
    , m_GridIntervalY(50.0)
    , m_GridIntervalX(50.0)
	, m_DistanceUnit(_T("m"))
	, m_RefPlanNo(_T("XXXXXXX"))
	, m_Designation(_T("Surveyor"))
{

}

CAutoCadParms::~CAutoCadParms()
{
}

void CAutoCadParms::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LIST_ANOTSCALES, m_AnoScalesListBox);
	DDX_Control(pDX, IDC_EDIT_PLANNO, m_PlanNoEditCtrl);
	DDX_Control(pDX, IDC_EDIT_SURVNAME, m_SurvNameEditCtrl);
	DDX_Control(pDX, IDC_EDIT_TITLE, m_TitleEditCtrl);
	DDX_Control(pDX, IDC_EDIT_LOCALITY, m_LocalityEditCtrl);
	DDX_Control(pDX, IDC_EDIT_LGA, m_LGAEditCtrl);
	DDX_Control(pDX, IDC_EDIT_VALUE, m_ValueEditCtrl);
	DDX_Control(pDX, IDC_EDIT_BORDER, m_BorderEditCtrl);
	DDX_Control(pDX, IDC_EDIT_SPR, m_SprEditCtrl);
	DDX_Control(pDX, IDC_EDIT_DATE, m_DateEditCtrl);
	DDX_Control(pDX, IDC_CHKSHOWAREA, m_ShowAreaBtn);
	DDX_Control(pDX, IDC_EDIT_DESIGNATE, m_DesignationEditCtrl);
	DDX_Control(pDX, IDC_EDIT_REFPLAN, m_RefPlanEditCtrl);
	DDX_Control(pDX, IDC_EDIT_GRID_Y, m_EditGridY);
	DDX_Control(pDX, IDC_EDIT_GRID_X, m_EditGridX);
    DDX_Control(pDX, IDC_COMBO2, m_ScaleComboCtrl);
    DDX_Control(pDX, IDC_COMBO1, m_UnitComboCtrl);
    DDX_Text(pDX, IDC_COMBO2, m_ScaleText);
    DDX_Text(pDX, IDC_COMBO1, m_DistanceUnit);
	DDX_Text(pDX, IDC_EDIT_GRID_X, m_GridIntervalX);
	DDX_Text(pDX, IDC_EDIT_GRID_Y, m_GridIntervalY);
	DDX_Text(pDX, IDC_EDIT_DESIGNATE, m_Designation);
	DDX_Text(pDX, IDC_EDIT_REFPLAN, m_RefPlanNo);
	DDX_Text(pDX, IDC_EDIT_PLANNO, m_PlanNo);
	DDX_Text(pDX, IDC_EDIT_BORDER, m_BorderGap);
	DDX_Text(pDX, IDC_EDIT_PLANNO, m_PlanNo);
	DDX_Text(pDX, IDC_EDIT_SURVNAME, m_SurName);
	DDX_Text(pDX, IDC_EDIT_TITLE, m_TitleOfSurvey);
	DDX_Text(pDX, IDC_EDIT_LOCALITY, m_Locality);
	DDX_Text(pDX, IDC_EDIT_LGA, m_LGA);
	DDX_Text(pDX, IDC_EDIT_VALUE, m_CurrentValue);
	DDX_Text(pDX, IDC_EDIT_VALUE2, m_CurrentValue2);
	DDX_Text(pDX, IDC_EDIT_SPR, m_Spr);
	DDX_Text(pDX, IDC_EDIT_DATE, m_DateOfSurvey);
	DDX_Text(pDX, IDC_EDIT_GRID_Y, m_GridIntervalY);
	DDX_Text(pDX, IDC_EDIT_GRID_X, m_GridIntervalX);
	DDX_Check(pDX, IDC_CHKSHOWAREA, m_iShowArea);
}


BEGIN_MESSAGE_MAP(CAutoCadParms, CDialogEx)
	ON_EN_UPDATE(IDC_EDIT_VALUE, &CAutoCadParms::OnEnUpdateEditValue)
	ON_NOTIFY(NM_HOVER, IDC_LIST_ANOTSCALES, &CAutoCadParms::OnNMHoverListAnotscales)
	ON_NOTIFY(LVN_ITEMCHANGED, IDC_LIST_ANOTSCALES, &CAutoCadParms::OnLvnItemchangedListAnotscales)
	ON_NOTIFY(LVN_HOTTRACK, IDC_LIST_ANOTSCALES, &CAutoCadParms::OnLvnHotTrackListAnotscales)
	ON_NOTIFY(NM_CLICK, IDC_LIST_ANOTSCALES, &CAutoCadParms::OnNMClickListAnotscales)
	ON_BN_CLICKED(ID_DXFHELP, &CAutoCadParms::OnBnClickedDxfhelp)
	ON_EN_CHANGE(IDC_EDIT_BORDER, &CAutoCadParms::OnEnChangeEditBorder)
	ON_EN_CHANGE(IDC_EDIT_VALUE2, &CAutoCadParms::OnEnChangeEditValue2)
	ON_EN_CHANGE(IDC_EDIT_PLANNO, &CAutoCadParms::OnEnChangeEditPlanno)
	ON_EN_CHANGE(IDC_EDIT_SURVNAME, &CAutoCadParms::OnEnChangeEditSurvname)
	ON_EN_CHANGE(IDC_EDIT_TITLE, &CAutoCadParms::OnEnChangeEditTitle)
	ON_EN_CHANGE(IDC_EDIT_LOCALITY, &CAutoCadParms::OnEnChangeEditLocality)
	ON_EN_CHANGE(IDC_EDIT_LGA, &CAutoCadParms::OnEnChangeEditLga)
	ON_EN_CHANGE(IDC_EDIT_SPR, &CAutoCadParms::OnEnChangeEditSpr)
	ON_EN_CHANGE(IDC_EDIT_DATE, &CAutoCadParms::OnEnChangeEditDate)
    ON_BN_CLICKED(IDC_CHKSHOWAREA, &CAutoCadParms::OnBnClickedChkshowarea)
    ON_EN_CHANGE(IDC_EDIT_GRID_Y, &CAutoCadParms::OnEnChangeEditGridY)
    ON_EN_CHANGE(IDC_EDIT_GRID_X, &CAutoCadParms::OnEnChangeEditGridX)
    ON_EN_CHANGE(IDC_EDIT_REFPLAN, &CAutoCadParms::OnEnChangeEditRefPlan)
    ON_EN_CHANGE(IDC_EDIT_DESIGNATE, &CAutoCadParms::OnEnChangeEditDesignate)
    ON_CBN_SELCHANGE(IDC_COMBO2, &CAutoCadParms::OnCbnSelchangeCombo2)
    ON_CBN_EDITCHANGE(IDC_COMBO2, &CAutoCadParms::OnCbnEditchangeCombo2)
    ON_CBN_SELCHANGE(IDC_COMBO1, &CAutoCadParms::OnCbnSelchangeCombo1)
    ON_CBN_EDITCHANGE(IDC_COMBO1, &CAutoCadParms::OnCbnEditchangeCombo1)
END_MESSAGE_MAP()

// CAutoCadParms message handlers

BOOL CAutoCadParms::OnInitDialog()
{
	CDialogEx::OnInitDialog();
	
	CStringArray sa;
	sa.Add(_T("Anotation Item"));
	sa.Add(_T("Value"));
	sa.Add(_T("Layer"));
	SetColumns(&m_AnoScalesListBox, sa);
	// TODO:  Add extra initialization here
	InitParameters();
		DWORD dwTime = m_AnoScalesListBox.GetHoverTime();
			if (dwTime == -1)
				m_AnoScalesListBox.SetHoverTime(50);
	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE
}

void CAutoCadParms::OnOK()
{
	// TODO: Add your specialized code here and/or call the base class
	m_dbTextSize  = s2d(m_AnoScalesListBox.GetItemText(0, 1));
	m_beaconIdTextSize  = s2d(m_AnoScalesListBox.GetItemText(1, 1));
	m_coordTextSize  = s2d(m_AnoScalesListBox.GetItemText(2, 1));
	m_PlanNoTextSize  = s2d(m_AnoScalesListBox.GetItemText(3, 1));
	m_SurNameTextSize  = s2d(m_AnoScalesListBox.GetItemText(4, 1));
	m_TitleTextSize  = s2d(m_AnoScalesListBox.GetItemText(5, 1));
	m_DateTextSize  = s2d(m_AnoScalesListBox.GetItemText(6, 1));
	m_TitleBuddyTextSize  = s2d(m_AnoScalesListBox.GetItemText(7, 1));
	m_PointStyle  = s2d(m_AnoScalesListBox.GetItemText(8, 1));
	m_OrientTextSize  = s2d(m_AnoScalesListBox.GetItemText(9, 1));
	m_ScaleTextSize  = s2d(m_AnoScalesListBox.GetItemText(10, 1));
	m_OrPlanItemsTextSize  = s2d(m_AnoScalesListBox.GetItemText(11, 1));
	m_AreaListingTextSize  = s2d(m_AnoScalesListBox.GetItemText(12, 1));
	m_AreaTextSize  = s2d(m_AnoScalesListBox.GetItemText(13, 1));
	m_BorderGap  = s2d(m_AnoScalesListBox.GetItemText(14, 1));

	CDialogEx::OnOK();
}

void CAutoCadParms::OnEnChangeEditBorder()
{
	UpdateData();
	if(m_iSelected > 13)
		return;

	// TODO:  Add your control notification handler code here
}

void CAutoCadParms::SetParameters(float Scale)
{
	if(m_iSelected > 14)
		return;

	CString s;

	s.Format(_T("%5.2f"), m_BorderGap);
		SetOneItem(s, 14);

		s.Format(_T("%5.2f"), 1.2*Scale /500.0);
		SetOneItem(s, 13);

		s.Format(_T("%5.2f"), 1.2*Scale /500.0);
		SetOneItem(s, 12);

		s.Format(_T("%5.2f"), 1.0*Scale /500.0);
		SetOneItem(s, 11);

		s.Format(_T("%5.2f"), 1.2*Scale /500.0);
		SetOneItem(s, 10);

		s.Format(_T("%5.2f"), 0.8*Scale /500.0);
		SetOneItem(s, 9);

		s.Format(_T("%5.2f"), 1.5*Scale /500.0);
		SetOneItem(s, 8);

		s.Format(_T("%5.2f"), 1.5*Scale /500.0);
		SetOneItem(s, 7);

		s.Format(_T("%5.2f"), 2.0*Scale /500.0);
		SetOneItem(s, 6);


		s.Format(_T("%5.2f"), 1.5*Scale /500.0);
		SetOneItem(s, 5);

		// Name Of Surveyor
		s.Format(_T("%5.2f"), 1.5*Scale /500.0);
		SetOneItem(s, 4);


		// Plan No.
		s.Format(_T("%5.2f"), 1.5*Scale /500.0);
		SetOneItem(s, 3);


		// Coordinates
		s.Format(_T("%5.2f"), 1.5*Scale /500.0);
		SetOneItem(s, 2);

		// Beacon Id
		s.Format(_T("%5.2f"), 1.2*Scale /500.0);
		SetOneItem(s, 1);

		// Distance And bearing
		s.Format(_T("%5.2f"), 2.0*Scale /500.0);
		SetOneItem(s, 0);
}

void CAutoCadParms::InitParameters(float Scale)
{
	if(m_iSelected > 14)
		return;

	CStringArray sa;
	CString s;

		sa.SetSize(0);
		sa.Add(_T("Map Border Gap"));// 12
		s.Format(_T("%5.2f"), m_BorderGap);
		sa.Add(s);// 13
		sa.Add(_T("0"));// 13
		InsertOneItem(sa);

		sa.SetSize(0);
		sa.Add(_T("Other Plan Texts"));// 12
		s.Format(_T("%5.2f"), 1.2*Scale /500.0);
		sa.Add(s);// 12
		sa.Add(_T("0"));// 12
		InsertOneItem(sa);

		sa.SetSize(0);
		sa.Add(_T("Area Listing Texts"));// 12
		s.Format(_T("%5.2f"), 1.2*Scale /500.0);
		sa.Add(s);// 12
		sa.Add(_T("0"));// 13
		InsertOneItem(sa);

		sa.SetSize(0);
		sa.Add(_T("Area Texts"));// 12
		s.Format(_T("%5.2f"), 1.2*Scale /500.0);
		sa.Add(s);// 12
		sa.Add(_T("0"));// 13
		InsertOneItem(sa);

		sa.SetSize(0);
		sa.Add(_T("Scale Text")); //11
		s.Format(_T("%5.2f"), 1.0*Scale /500.0);
		sa.Add(s);
		sa.Add(_T("0"));// 13
		InsertOneItem(sa);

		sa.SetSize(0);
		sa.Add(_T("Orientation Text"));//10
		s.Format(_T("%5.2f"), 1.2*Scale /500.0);
		sa.Add(s);
		sa.Add(_T("0"));// 13
		InsertOneItem(sa);

		sa.SetSize(0);
		sa.Add(_T("Point Style"));//9
		s.Format(_T("%5.2f"), 0.8*Scale /500.0);
		sa.Add(s);
		sa.Add(_T("0"));// 13
		InsertOneItem(sa);

		sa.SetSize(0);
		sa.Add(_T("Title Buddy"));//8
		s.Format(_T("%5.2f"), 1.5*Scale /500.0);
		sa.Add(s);
		sa.Add(_T("0"));// 13
		InsertOneItem(sa);


		sa.SetSize(0);
		sa.Add(_T("Date"));//7
		s.Format(_T("%5.2f"), 1.5*Scale /500.0);
		sa.Add(s);
		sa.Add(_T("0"));// 13
		InsertOneItem(sa);

		sa.SetSize(0);
		sa.Add(_T("Title"));//6
		s.Format(_T("%5.2f"), 2.0*Scale /500.0);
		sa.Add(s);
		sa.Add(_T("0"));// 13
		InsertOneItem(sa);


		sa.SetSize(0);
		sa.Add(_T("Name Of Surveyor"));//5
		s.Format(_T("%5.2f"), 1.5*Scale /500.0);
		sa.Add(s);
		sa.Add(_T("0"));// 13
		InsertOneItem(sa);


		sa.SetSize(0);
		sa.Add(_T("Plan No."));// 4
		s.Format(_T("%5.2f"), 1.5*Scale /500.0);
		sa.Add(s);
		sa.Add(_T("0"));// 13
		InsertOneItem(sa);


		sa.SetSize(0);
		sa.Add(_T("Coordinates")); // 3
		s.Format(_T("%5.2f"), 1.5*Scale /500.0);
		sa.Add(s);
		sa.Add(_T("0"));// 13
		InsertOneItem(sa);

		sa.SetSize(0);
		sa.Add(_T("Beacon Id"));// 2
		s.Format(_T("%5.2f"), 1.2*Scale /500.0);
		sa.Add(s);
		sa.Add(_T("0"));// 13
		InsertOneItem(sa);

		sa.SetSize(0);
		sa.Add(_T("Distance And bearing"));// 1
		s.Format(_T("%5.2f"), 2.0*Scale /500.0);
		sa.Add(s);
		sa.Add(_T("0"));// 13
		InsertOneItem(sa);
}
void CAutoCadParms::InsertOneItem(CStringArray& sa)
{
	int Nelem = sa.GetSize();
	LVITEM lvitem;

	for(int i = 0; i < Nelem; i++)
	{
		lvitem.mask = LVIF_TEXT;
		lvitem.iItem = 0;
		lvitem.iSubItem = i;
		lvitem.pszText = sa[i].GetBuffer();
		if(!i)
			m_AnoScalesListBox.InsertItem(&lvitem);
		else
            m_AnoScalesListBox.SetItem(&lvitem);
	}
	m_AnoScalesListBox.SetHotItem(0);

}
void CAutoCadParms::SetOneItem(CString CurrentValue, int iItem, int iSubItem)
{
	LVITEM lvitem;

	lvitem.mask = LVIF_TEXT;
	lvitem.iItem = iItem;
	lvitem.iSubItem = iSubItem;
	lvitem.pszText = CurrentValue.GetBuffer();
    m_AnoScalesListBox.SetItem(&lvitem);
}

void CAutoCadParms::OnEnUpdateEditValue()
{
	m_iSelected = (int)m_AnoScalesListBox.GetFirstSelectedItemPosition()-1;
	if(m_iSelected < 0 || m_iSelected > 14)
		return;
	UpdateData();
	SetOneItem(m_CurrentValue, m_iSelected);

	// TODO:  Add your control notification handler code here
}
void CAutoCadParms::OnEnChangeEditValue2()
{
	m_iSelected = (int)m_AnoScalesListBox.GetFirstSelectedItemPosition()-1;
	if(m_iSelected < 0 || m_iSelected > 14)
		return;
	UpdateData();
	SetOneItem(m_CurrentValue2, m_iSelected, 2);

	// TODO:  Add your control notification handler code here
}
void CAutoCadParms::OnEnChangeEditRefPlan()
{
	UpdateData();

	// TODO:  Add your control notification handler code here
}
void CAutoCadParms::OnEnChangeEditDesignate()
{
	UpdateData();

	// TODO:  Add your control notification handler code here
}

void CAutoCadParms::OnNMHoverListAnotscales(NMHDR *pNMHDR, LRESULT *pResult)
{
	// TODO: Add your control notification handler code here
	if((int)m_AnoScalesListBox.GetFirstSelectedItemPosition() - 1 != -1)
		m_iSelected = (int)m_AnoScalesListBox.GetFirstSelectedItemPosition() - 1;
	*pResult = 0;
}

void CAutoCadParms::OnLvnItemchangedListAnotscales(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLISTVIEW pNMLV = reinterpret_cast<LPNMLISTVIEW>(pNMHDR);
	// TODO: Add your control notification handler code here
		if(pNMHDR->idFrom != IDC_LIST_ANOTSCALES)
		return;
		m_iSelected = pNMLV->iItem;
	*pResult = 0;
}

void CAutoCadParms::OnLvnHotTrackListAnotscales(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLISTVIEW pNMLV = reinterpret_cast<LPNMLISTVIEW>(pNMHDR);
	// TODO: Add your control notification handler code here
	if(pNMHDR->idFrom != IDC_LIST_ANOTSCALES)
		return;
	m_iSelected = pNMLV->iItem;
	*pResult = 0;
}

void CAutoCadParms::OnNMClickListAnotscales(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<LPNMITEMACTIVATE>(pNMHDR);
	// TODO: Add your control notification handler code here
	if((int)m_AnoScalesListBox.GetFirstSelectedItemPosition() - 1 != -1)
		m_iSelected = (int)m_AnoScalesListBox.GetFirstSelectedItemPosition() - 1;
	*pResult = 0;
}


void CAutoCadParms::OnBnClickedDxfhelp()
{
	CString s = AfxGetApp()->m_pszHelpFilePath;
	s += "::/afx_dxf.htm";
	::HtmlHelp(NULL, s,	HH_DISPLAY_TOPIC,	0);
}


void CAutoCadParms::OnEnChangeEditPlanno()
{
	UpdateData();

	// TODO:  Add your control notification handler code here
}


void CAutoCadParms::OnEnChangeEditSurvname()
{
	UpdateData();

	// TODO:  Add your control notification handler code here
}


void CAutoCadParms::OnEnChangeEditTitle()
{
	UpdateData();

	// TODO:  Add your control notification handler code here
}


void CAutoCadParms::OnEnChangeEditLocality()
{
	UpdateData();

	// TODO:  Add your control notification handler code here
}


void CAutoCadParms::OnEnChangeEditLga()
{
	UpdateData();

	// TODO:  Add your control notification handler code here
}


void CAutoCadParms::OnEnChangeEditSpr()
{
	UpdateData();

	// TODO:  Add your control notification handler code here
}


void CAutoCadParms::OnEnChangeEditDate()
{
	UpdateData();

	// TODO:  Add your control notification handler code here
}


void CAutoCadParms::OnBnClickedChkshowarea()
    {

//    if(m_iShowArea == BST_CHECKED)
//        m_ShowArea = true;
//    else if(m_iShowArea == BST_UNCHECKED)
//        m_ShowArea = false;

    // TODO: Add your control notification handler code here
        m_ShowArea = m_ShowAreaBtn.GetCheck();
    }


void CAutoCadParms::OnEnChangeEditGridY()
    {
	UpdateData();

    // TODO:  Add your control notification handler code here
    }


void CAutoCadParms::OnEnChangeEditGridX()
    {
	UpdateData();

    // TODO:  Add your control notification handler code here
    }


void CAutoCadParms::OnCbnSelchangeCombo2()
    {
	UpdateData();
    // TODO: Add your control notification handler code here
       int i = m_ScaleComboCtrl.GetCurSel();
       m_ScaleComboCtrl.GetLBText(i, m_ScaleText);
	SetParameters(s2d(m_ScaleText));
    }


void CAutoCadParms::OnCbnEditchangeCombo2()
    {
    // TODO: Add your control notification handler code here
	UpdateData();
       int i = m_ScaleComboCtrl.GetCurSel();
       m_ScaleComboCtrl.GetLBText(i, m_ScaleText);
	SetParameters(s2d(m_ScaleText));
    }


void CAutoCadParms::OnCbnSelchangeCombo1()
    {
    	UpdateData();
       int i = m_UnitComboCtrl.GetCurSel();
       m_UnitComboCtrl.GetLBText(i, m_DistanceUnit);
    }


void CAutoCadParms::OnCbnEditchangeCombo1()
    {
       int i = m_UnitComboCtrl.GetCurSel();
       m_UnitComboCtrl.GetLBText(i, m_DistanceUnit);
    }
