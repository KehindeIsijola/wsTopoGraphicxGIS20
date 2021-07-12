// AngleFormats.cpp : implementation file
//

#include "stdafx.h"
#include "..\TopoGraphicxGIS.h"
#include "TPMS.h"
#include "AngleFormats.h"
//GRDFORMAT(dp, ...) {"f %s %d %s %d %s",	_T("%"), 12+ dp, _T("."), dp, _T("f\"")};
//#define GRDFORMAT(dp, ...) { printf(dp, __VA_ARGS__); }


// CAngleFormats dialog

IMPLEMENT_DYNCREATE(CAngleFormats, CPropertyPage)

CAngleFormats::CAngleFormats()
	: CPropertyPage(CAngleFormats::IDD)
	, m_Format(_T("180° 00' 00\""))
	, m_angFormat(_T("%03d° %02d\' %02.0f\""))
	, m_dddp(0)
	, m_raddp(0)
	, m_graddp(0)
	, m_dms(1)
	, m_dd(0)
	, m_radian(0)
	, m_grad(0)
{

}

CAngleFormats::~CAngleFormats()
{
}

void CAngleFormats::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_STATIC_AOT, m_ExplanationCtrl);
	DDX_Control(pDX, IDC_COMBO_DMS, m_ComboBox);
	DDX_Control(pDX, IDC_EDITDD, m_dpddEditCtrl);
	DDX_Control(pDX, IDC_EDITRAD, m_radEditCtrl);
	DDX_Control(pDX, IDC_EDITGRAD, m_gradEditCtrl);
	DDX_Control(pDX, IDC_EDITFORMAT, m_FormatStrCtrl);
	DDX_Control(pDX, IDC_RADIODMS, m_dmsCtrl);
	DDX_Control(pDX, IDC_RADIODD, m_ddCtrl);
	DDX_Control(pDX, IDC_RADIORAD, m_radianCtrl);
	DDX_Control(pDX, IDC_RADIOGRAD, m_gradCtrl);
	DDX_Text(pDX, IDC_EDITFORMAT, m_Format);
	DDX_Text(pDX, IDC_EDITDD, m_dddp);
	DDX_Text(pDX, IDC_EDITRAD, m_raddp);
	DDX_Text(pDX, IDC_EDITGRAD, m_graddp);
}


BEGIN_MESSAGE_MAP(CAngleFormats, CPropertyPage)
	ON_EN_CHANGE(IDC_EDITDD, &CAngleFormats::OnEnChangeEditdd)
	ON_EN_CHANGE(IDC_EDITRAD, &CAngleFormats::OnEnChangeEditrad)
	ON_EN_CHANGE(IDC_EDITGRAD, &CAngleFormats::OnEnChangeEditgrad)
	ON_BN_CLICKED(IDC_RADIODMS, &CAngleFormats::OnBnClickedRadiodms)
	ON_BN_CLICKED(IDC_RADIODD, &CAngleFormats::OnBnClickedRadiodd)
	ON_BN_CLICKED(IDC_RADIORAD, &CAngleFormats::OnBnClickedRadiorad)
	ON_BN_CLICKED(IDC_RADIOGRAD, &CAngleFormats::OnBnClickedRadiograd)
	ON_CBN_SELCHANGE(IDC_COMBO_DMS, &CAngleFormats::OnCbnSelchangeComboDms)
	ON_EN_CHANGE(IDC_EDITFORMAT, &CAngleFormats::OnEnChangeEditformat)
	ON_CBN_DBLCLK(IDC_COMBO_DMS, &CAngleFormats::OnCbnDblclkComboDms)
	ON_BN_CLICKED(IDC_BUTTON_HELP, &CAngleFormats::OnBnClickedButtonHelp)
END_MESSAGE_MAP()


// CAngleFormats message handlers

BOOL CAngleFormats::OnInitDialog()
{
	CPropertyPage::OnInitDialog();
	m_strFormats.Add(_T("%03d° %02d\' %02.0f\""));
	m_strFormats.Add(_T("%03d° %02d\' %03.1f\""));
	m_strFormats.Add(_T("%03d° %02d\' %04.2f\""));
	m_strFormats.Add(_T("%03d° %02d\' %05.3f\""));
	m_strFormats.Add(_T("%03d° %02d\' %06.4f\""));
	m_strFormats.Add(_T("%03d° %02d\' %07.5f\""));
	m_strFormats.Add(_T("%03d° %02d\' %08.6f\""));
	m_strFormats.Add(_T("%03d° %02d\' %09.7f\""));
	m_strFormats.Add(_T("%03d° %02d\' %010.8f\""));
	m_strFormats.Add(_T("%03d° %02d\' %011.9f\""));
	m_strFormats.Add(_T("%03d° %02d\' %012.10f\""));
	m_strFormats.Add(_T("%03d° %02d\' %013.11f\""));
	m_strFormats.Add(_T("%03d° %02d\' %014.12f\""));
	m_ComboBox.SetCurSel(0);
	m_dmsCtrl.SetCheck(m_dms);
	m_ddCtrl.SetCheck(m_dd);
	m_radianCtrl.SetCheck(m_radian);
	m_gradCtrl.SetCheck(m_grad);

	m_ExplanationCtrl.EnableWindow();
	m_ComboBox.EnableWindow(m_dms);
	m_dpddEditCtrl.EnableWindow(m_dd);
	m_radEditCtrl.EnableWindow(m_radian);
	m_gradEditCtrl.EnableWindow(m_grad);
	CString str;
	int dmsdp = 0;
	str.Format(IDS_ANGLE_IN_DMS, dmsdp);
	GetDlgItem (IDC_STATIC_AOT)->SetWindowText(str);	// TODO:  Add extra initialization here

	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE
}


void CAngleFormats::OnEnChangeEditdd()
{
	UpdateData();
	double d = 180.000000;
	m_Format.Format((m_angFormat = DFORMAT(m_graddp)), d);m_Format.Trim();
	CString str;
	str.Format(IDS_ANGLE_IN_GRAD, m_dddp);
	GetDlgItem (IDC_STATIC_AOT)->SetWindowText(str);	// TODO:  Add extra initialization here
	UpdateData(false);

	// TODO:  Add your control notification handler code here
}


void CAngleFormats::OnEnChangeEditrad()
{
	UpdateData();

	CString s1, s2;
	double rad = 180.0*DEGREE_TO_RADIAN;
	m_Format.Format((m_angFormat = RFORMAT(m_graddp)), rad);m_Format.Trim();
	CString str;
	str.Format(IDS_ANGLE_IN_GRAD, m_raddp);
	GetDlgItem (IDC_STATIC_AOT)->SetWindowText(str);	// TODO:  Add extra initialization here
	UpdateData(false);

	// TODO:  Add your control notification handler code here
}


void CAngleFormats::OnEnChangeEditgrad()
{
	UpdateData();

	CString s1, s2;
	double grad = 180.0 * DEGREE_TO_GRAD;
	m_Format.Format((m_angFormat = GFORMAT(m_graddp)), grad);m_Format.Trim();
	CString str;
	str.Format(IDS_ANGLE_IN_GRAD, m_graddp);
	GetDlgItem (IDC_STATIC_AOT)->SetWindowText(str);	// TODO:  Add extra initialization here
	UpdateData(false);
	// TODO:  Add your control notification handler code here
}


void CAngleFormats::OnBnClickedRadiodms()
{
	UpdateData();
	m_dmsCtrl.SetCheck(m_dms=true);
	m_ddCtrl.SetCheck(m_dd=false);
	m_radianCtrl.SetCheck(m_radian=false);
	m_gradCtrl.SetCheck(m_grad=false);

	m_ComboBox.EnableWindow(m_dms);
	m_dpddEditCtrl.EnableWindow(m_dd);
	m_radEditCtrl.EnableWindow(m_radian);
	m_gradEditCtrl.EnableWindow(m_grad);
	OnCbnSelchangeComboDms();
}


void CAngleFormats::OnBnClickedRadiodd()
{
	// TODO: Add your control notification handler code here
	UpdateData();
	m_dmsCtrl.SetCheck(m_dms=false);
	m_ddCtrl.SetCheck(m_dd=true);
	m_radianCtrl.SetCheck(m_radian=false);
	m_gradCtrl.SetCheck(m_grad=false);

	m_ComboBox.EnableWindow(m_dms);
	m_dpddEditCtrl.EnableWindow(m_dd);
	m_radEditCtrl.EnableWindow(m_radian);
	m_gradEditCtrl.EnableWindow(m_grad);
}


void CAngleFormats::OnBnClickedRadiorad()
{
	// TODO: Add your control notification handler code here
	UpdateData();
	m_dmsCtrl.SetCheck(m_dms=false);
	m_ddCtrl.SetCheck(m_dd=false);
	m_radianCtrl.SetCheck(m_radian=true);
	m_gradCtrl.SetCheck(m_grad=false);

	m_ComboBox.EnableWindow(m_dms);
	m_dpddEditCtrl.EnableWindow(m_dd);
	m_radEditCtrl.EnableWindow(m_radian);
	m_gradEditCtrl.EnableWindow(m_grad);
}


void CAngleFormats::OnBnClickedRadiograd()
{
	// TODO: Add your control notification handler code here
	UpdateData();
	m_dmsCtrl.SetCheck(m_dms=false);
	m_ddCtrl.SetCheck(m_dd=false);
	m_radianCtrl.SetCheck(m_radian=false);
	m_gradCtrl.SetCheck(m_grad=true);

	m_ComboBox.EnableWindow(m_dms);
	m_dpddEditCtrl.EnableWindow(m_dd);
	m_radEditCtrl.EnableWindow(m_radian);
	m_gradEditCtrl.EnableWindow(m_grad);
}


void CAngleFormats::OnCbnSelchangeComboDms()
{
	int nSel = m_ComboBox.GetCurSel();
	m_angFormat = m_strFormats[nSel];
	int d = 180, m = 0;
	float s = 0.0;
	m_Format.Format(m_angFormat, d, m, s);
	CString str;
	str.Format(IDS_ANGLE_IN_DMS, nSel);
	GetDlgItem (IDC_STATIC_AOT)->SetWindowText(str);	// TODO:  Add extra initialization here
	UpdateData(false);
}


void CAngleFormats::OnEnChangeEditformat()
{
	UpdateData();

	// TODO:  Add your control notification handler code here
}



void CAngleFormats::OnCbnDblclkComboDms()
{
	OnCbnSelchangeComboDms();
}


void CAngleFormats::OnBnClickedButtonHelp()
{
	CString s = ((CTopoGraphicxGISApp*)AfxGetApp())->m_pszHelpFilePath;
	s.Append(_T("::/hid_afx_project_details.htm"));
	::HtmlHelp(NULL, s, HH_DISPLAY_TOPIC,0);
}
