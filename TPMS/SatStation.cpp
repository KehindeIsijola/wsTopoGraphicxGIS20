// SatStation.cpp : implementation file
//

#include "stdafx.h"
#include "Resource.h"
#include "tpms.h"
#include "CTriangleSolution.h"
#include "SatStation.h"
#include <cmath>

#pragma warning(disable : 6284) /* Ignore warnings for types macro redefinition */
#pragma warning(disable : 6031) /* Ignore warnings for types macro redefinition */

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CSatStation dialog


CSatStation::CSatStation(CWnd* pParent /*=NULL*/)
	: CDialogEx(CSatStation::IDD, pParent)
	, m_DBtoU(_T(""))
	, m_DAtoU(_T(""))
	, m_DCtoU(_T(""))
	, m_Ue(_T(""))
	, m_Un(_T(""))
	, m_AngleAUB(_T(""))
	, m_AngleBUC(_T(""))
	, m_DrawCanvas(CMyStatic::Resection)
{
	//{{AFX_DATA_INIT(CSatStation)
	m_Ae = _T("");
	m_An = _T("");
	m_Be = _T("");
	m_Bn = _T("");
	m_Ce = _T("");
	m_Cn = _T("");
	m_Point = _T("");
	//  m_StaAC = _T("");
	//  m_StaAE = _T("");
	//  m_StaAN = _T("");
	//  m_StaBC = _T("");
	//  m_StaBE = _T("");
	//  m_StaBN = _T("");
	//  m_StaCE = _T("");
	//  m_StaCN = _T("");
	//}}AFX_DATA_INIT
}


void CSatStation::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CSatStation)
	//DDX_Control(pDX, IDC_STATIC_A, m_StaACtrl);
	DDX_Control(pDX, IDC_EDIT_AN, m_AnCtrl);
	DDX_Control(pDX, IDC_EDIT_AE, m_AeCtrl);
	DDX_Text(pDX, IDC_EDIT_AE, m_Ae);
	DDX_Text(pDX, IDC_EDIT_AN, m_An);
	DDX_Control(pDX, IDC_EDIT_BN, m_BnCtrl);
	DDX_Control(pDX, IDC_EDIT_BE, m_BeCtrl);
	DDX_Text(pDX, IDC_EDIT_BE, m_Be);
	DDX_Text(pDX, IDC_EDIT_BN, m_Bn);
	DDX_Control(pDX, IDC_EDIT_CN, m_CnCtrl);
	DDX_Control(pDX, IDC_EDIT_CE, m_CeCtrl);
	DDX_Text(pDX, IDC_EDIT_CE, m_Ce);
	DDX_Text(pDX, IDC_EDIT_CN, m_Cn);
	DDX_Control(pDX, IDC_EDIT_DBTOU, m_DBtoUCtrl);
	DDX_Control(pDX, IDC_EDIT_DCTOU, m_DCtoUCtrl);
	DDX_Control(pDX, IDC_EDIT_UE, m_UeCtrl);
	DDX_Control(pDX, IDC_EDIT_UN, m_UnCtrl);
	DDX_Text(pDX, IDC_EDIT_DBTOU, m_DBtoU);
	DDX_Control(pDX, IDC_EDIT_DATOU, m_DAtoUCtrl);
	DDX_Text(pDX, IDC_EDIT_DATOU, m_DAtoU);
	DDX_Text(pDX, IDC_EDIT_DCTOU, m_DCtoU);
	DDX_Text(pDX, IDC_EDIT_UE, m_Ue);
	DDX_Text(pDX, IDC_EDIT_UN, m_Un);
	DDX_Text(pDX, IDC_EDIT_ANGLEABU, m_AngleAUB);
	DDX_Text(pDX, IDC_EDIT_ANGLEBUC, m_AngleBUC);
	DDX_Control(pDX, IDC_RADIO_DMS, m_RadioDms);
	DDX_Control(pDX, IDC_RADIO_DEGREES, m_RadioDegrees);
	DDX_Control(pDX, IDC_RADIO_RADIAN, m_RadioRadian);
	DDX_Control(pDX, IDC_EDIT_ANGLEABU, m_AngleAUBCtrl);
	DDX_Control(pDX, IDC_EDIT_ANGLEBUC, m_AngleBUCCtrl);
	DDX_Control(pDX, IDC_CHECK_DD, m_CheckDD);
	DDX_Control(pDX, IDC_CHECK_AA, m_CheckAA);
	DDX_Control(pDX, IDC_RADIO_GRAD, m_RadioGrad);
	DDX_Control(pDX, IDC_STATIC_DRM, m_DrawCanvas);
}


BEGIN_MESSAGE_MAP(CSatStation, CDialogEx)
	//{{AFX_MSG_MAP(CSatStation)
	ON_EN_CHANGE(IDC_EDIT_AE, OnChangeEditAe)
	ON_EN_CHANGE(IDC_EDIT_AN, OnChangeEditAn)
	ON_EN_CHANGE(IDC_EDIT_BE, OnChangeEditBe)
	ON_EN_CHANGE(IDC_EDIT_BN, OnChangeEditBn)
	ON_WM_PAINT()
	ON_EN_CHANGE(IDC_EDIT_BC, OnChangeEditBc)
	ON_EN_CHANGE(IDC_EDIT_AC, OnChangeEditAc)
	ON_BN_CLICKED(IDC_BUTTON_HELP, OnButtonHelp)
	//}}AFX_MSG_MAP
//	ON_STN_CLICKED(IDC_STATIC_DRM, &CSatStation::OnStnClickedStaticDrm)
	ON_EN_CHANGE(IDC_EDIT_CN, &CSatStation::OnEnChangeEditCn)
	ON_EN_CHANGE(IDC_EDIT_CE, &CSatStation::OnEnChangeEditCe)
	ON_EN_CHANGE(IDC_EDIT_DCTOU, &CSatStation::OnEnChangeEditDctou)
	ON_EN_CHANGE(IDC_EDIT_ANGLEABU, &CSatStation::OnEnChangeEditAngleabu)
	ON_EN_CHANGE(IDC_EDIT_ANGLEBUC, &CSatStation::OnEnChangeEditAnglebuc)
	ON_BN_CLICKED(IDC_RADIO_DMS, &CSatStation::OnBnClickedRadioDms)
	ON_BN_CLICKED(IDC_RADIO_DEGREES, &CSatStation::OnBnClickedRadioDegrees)
	ON_BN_CLICKED(IDC_RADIO_RADIAN, &CSatStation::OnBnClickedRadioRadian)
	ON_EN_CHANGE(IDC_EDIT_DATOU, &CSatStation::OnEnChangeEditDatou)
	ON_EN_CHANGE(IDC_EDIT_DBTOU, &CSatStation::OnEnChangeEditDbtou)
	ON_BN_CLICKED(IDC_CHECK_AA, &CSatStation::OnBnClickedCheckAa)
	ON_BN_CLICKED(IDC_CHECK_DD, &CSatStation::OnBnClickedCheckDd)
	ON_BN_CLICKED(IDC_RADIO_GRAD, &CSatStation::OnBnClickedRadioGrad)
	ON_BN_CLICKED(IDOK, &CSatStation::OnBnClickedOk)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CSatStation message handlers

BOOL CSatStation::OnInitDialog() 
{
	CDialogEx::OnInitDialog();
	//	m_StaAC.LoadString(IDS_ATOC);
//	m_StaBC.LoadString(IDS_BTOC);
//	m_StaAE.LoadString(IDS_EASTING_HEADER);
//	m_StaAN.LoadString(IDS_NORTHING_HEADER);
//	m_StaBE.LoadString(IDS_EASTING_HEADER);
//	m_StaBN.LoadString(IDS_NORTHING_HEADER);
//	m_StaCE.LoadString(IDS_EASTING_HEADER);
//	m_StaCN.LoadString(IDS_NORTHING_HEADER);
	m_DrawCanvas.Invalidate();
	CString s;
	s.LoadString(IDS_SATTELITE_ENTRY);
	
	// TODO: Add extra initialization here
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CSatStation::OnChangeEditAe() 
{
	UpdateData();
	double x=0, y=0;
	if (DataIsComplete())
		XU(y, x);
	m_Ue.Format(_T("%f"), x);
	m_Un.Format(_T("%f"), y);
	UpdateData(false);

}

void CSatStation::OnChangeEditAn() 
{
	UpdateData();
	double x=0, y=0;
	if (DataIsComplete())
		XU(y, x);
	m_Ue.Format(_T("%f"), x);
	m_Un.Format(_T("%f"), y);
	UpdateData(false);
	
}

void CSatStation::OnChangeEditBe() 
{
	UpdateData();
	double x=0, y=0;
	if (DataIsComplete())
		XU(y, x);
	m_Ue.Format(_T("%f"), x);
	m_Un.Format(_T("%f"), y);
	UpdateData(false);

}

void CSatStation::OnChangeEditBn() 
{
	UpdateData();
	double x=0, y=0;
	if (DataIsComplete())
		XU(y, x);
	m_Ue.Format(_T("%f"), x);
	m_Un.Format(_T("%f"), y);
	UpdateData(false);

}

void CSatStation::OnChangeEditBc() 
{
	UpdateData();
	double x=0, y=0;
	if (DataIsComplete())
		XU(y, x);
	m_Ue.Format(_T("%f"), x);
	m_Un.Format(_T("%f"), y);
	UpdateData(false);
}

void CSatStation::OnChangeEditAc() 
{
	UpdateData();
	double x=0, y=0;
	if (DataIsComplete())
		XU(y, x);
	m_Ue.Format(_T("%f"), x);
	m_Un.Format(_T("%f"), y);
	UpdateData(false);
}

void CSatStation::OnEnChangeEditDctou()
{

	double x=0, y=0;
	if (DataIsComplete())
		XU(y, x);
	m_Ue.Format(_T("%f"), x);
	m_Un.Format(_T("%f"), y);
}

void CSatStation::OnEnChangeEditDatou()
{
	double x=0, y=0;
	if (DataIsComplete())
		XU(y, x);
	m_Ue.Format(_T("%f"), x);
	m_Un.Format(_T("%f"), y);
}

void CSatStation::OnEnChangeEditDbtou()
{
	double x=0, y=0;
	if (DataIsComplete())
		XU(y, x);
	m_Ue.Format(_T("%f"), x);
	m_Un.Format(_T("%f"), y);
}

void CSatStation::OnEnChangeEditAngleabu()
{

	UpdateData();
	if (m_AngleAUB.IsEmpty())
		return;

	if (m_RadioDms.GetCheck() == BST_CHECKED)
	{
		CDms dms(m_AngleAUB);
		m_dAngleAUB = dms.radian;
	}
	else if (m_RadioDegrees.GetCheck() == BST_CHECKED)
	{
		m_dAngleAUB = s2d(m_AngleAUB) * (PI / 180.0);
	}
	else if (m_RadioRadian.GetCheck() == BST_CHECKED)
	{
		m_dAngleAUB = s2d(m_AngleAUB);
	}
	else if (m_RadioGrad.GetCheck() == BST_CHECKED)
	{
		m_dAngleAUB = s2d(m_AngleAUB) * (PI / 200.0);
	}
	double x, y;
	if (DataIsComplete())
		XU(y, x);
	m_Ue.Format(_T("%f"), x);
	m_Un.Format(_T("%f"), y);
}

void CSatStation::OnEnChangeEditAnglebuc()
{

	UpdateData();
	if (m_AngleBUC.IsEmpty())
		return;

	if (m_RadioDms.GetCheck() == BST_CHECKED)
	{
		CDms dms(m_AngleBUC);
		m_dAngleBUC = dms.radian;
	}
	else if (m_RadioDegrees.GetCheck() == BST_CHECKED)
	{
		m_dAngleBUC = s2d(m_AngleBUC) * (PI / 180.0);
	}
	else if (m_RadioRadian.GetCheck() == BST_CHECKED)
	{
		m_dAngleBUC = s2d(m_AngleBUC);
	}
	else if (m_RadioGrad.GetCheck() == BST_CHECKED)
	{
		m_dAngleBUC = s2d(m_AngleBUC) * (PI / 200.0);
	}
	double x, y;
	if (DataIsComplete())
		XU(y, x);
	m_Ue.Format(_T("%f"), x);
	m_Un.Format(_T("%f"), y);
	UpdateData(false);

}

void CSatStation::OnPaint() 
{
	CPaintDC dc(this); // device context for painting
	// Do not call CDialog::OnPaint() for painting messages
}
bool CSatStation::DataIsComplete()
{
	if (m_Ae.IsEmpty())
		return false;
	if (m_An.IsEmpty())
		return false;

	if (m_Be.IsEmpty())
		return false;
	if (m_Bn.IsEmpty())
		return false;

	if (m_Ce.IsEmpty())
		return false;
	if (m_Cn.IsEmpty())
		return false;

	if (m_CheckDD.GetCheck() == BST_CHECKED)
	{
		if (m_DAtoU.IsEmpty())
			return false;
		if (m_DBtoU.IsEmpty())
			return false;
		if (m_DCtoU.IsEmpty())
			return false;
	}
	else if (m_CheckDD.GetCheck() == BST_CHECKED)
	{
		if (m_AngleAUB.IsEmpty())
			return false;
		if (m_AngleBUC.IsEmpty())
			return false;

	}

	return true;
}

void CSatStation::OnButtonHelp() 
{
	::HtmlHelp(NULL, 	
		_T("Help\\TopoPlan.chm::/afx_satstation.htm"),
		HH_DISPLAY_TOPIC,
		0);
	
}

void CSatStation::OnEnChangeEditCn()
{

	// TODO:  Add your control notification handler code here
}

void CSatStation::OnEnChangeEditCe()
{

	// TODO:  Add your control notification handler code here
}


void CSatStation::XU(double &yu, double &xu)
{
	double ae, an, be, bn, ah, bh, ch, ce, cn, cotA = 0.0, cotB = 0.0;
	double b12, b23, b13, C;
	double E4, E5, E6, K5, U1, U2, U3, U4;
	double A1,A2, A3, A4;
	double B1, B2, B3, B4;
	double C1, C2;

	int I8 = 1;
	if (m_CheckDD.GetCheck() == BST_CHECKED)
	{
		// resection by distance/distance/distance
		ae = s2d(m_Ae);
		an = s2d(m_An);
		be = s2d(m_Be);
		bn = s2d(m_Bn);
		ce = s2d(m_Ce);
		cn = s2d(m_Cn);
		ah = s2d(m_DAtoU);
		bh = s2d(m_DBtoU);
		ch = s2d(m_DCtoU);

		A1 = pow(ae, 2.0) - pow(be, 2.0);
		A2 = pow(be, 2.0) - pow(ce, 2.0);
		A3 = ae - be;
		A4 = be - ce;

		B1 = pow(an, 2.0) - pow(bn, 2.0);
		B2 = pow(bn, 2.0) - pow(cn, 2.0);
		B3 = an - bn;
		B4 = bn - cn;

		C1 = pow(ah, 2.0) - pow(bh, 2.0);
		C2 = pow(bh, 2.0) - pow(ch, 2.0);

	}
	else if (m_CheckAA.GetCheck() == BST_CHECKED)
	{
		Baselines(b12, b23, b13);
		CTriangleSolution ts;
		ts.TriangleSolutionabc(b13, b12, b23, C, m_dAngleAUB, m_dAngleBUC);
		E4 = C < PI ? /*I8 != 1 ?*/ C : 2.0 * PI - C;
		E6 = E5 = 2.0 * PI - E4 - m_dAngleAUB - m_dAngleBUC;
		K5 = b13 * sin(m_dAngleAUB) / (b12 * sin(m_dAngleBUC));
		U1 = atan(sin(E5) / (K5 + cos(E5)));
		if (U1 < 0)
			U1 += PI;
		U4 = E6 - U1;
		U2 = PI - U1 - m_dAngleBUC;
		U3 = PI - U4 - m_dAngleAUB;
		ah = b12 * sin(U2) / sin(m_dAngleAUB);
		bh = b12 * sin(U1) / sin(m_dAngleAUB);
		ch = b13 * sin(U3) / sin(m_dAngleBUC);
		// 3 Circle solution
		ae = s2d(m_Ae);
		an = s2d(m_An);
		be = s2d(m_Be);
		bn = s2d(m_Bn);
		ce = s2d(m_Ce);
		cn = s2d(m_Cn);
		A1 = pow(ae, 2.0) - pow(be, 2.0);
		A2 = pow(be, 2.0) - pow(ce, 2.0);
		A3 = ae - be;
		A4 = be - ce;

		B1 = pow(an, 2.0) - pow(bn, 2.0);
		B2 = pow(bn, 2.0) - pow(cn, 2.0);
		B3 = an - bn;
		B4 = bn - cn;

		C1 = pow(ah, 2.0) - pow(bh, 2.0);
		C2 = pow(bh, 2.0) - pow(ch, 2.0);
	}
	xu = ((A1 + B1 - C1) * B4 - (A2 + B2 - C2) * B3) / (2.0 * (A3 * B4 - A4 * B3));
	yu = ((A1 + B1 - C1) * A4 - (A2 + B2 - C2) * A3) / (2.0 * (B3 * A4 - B4 * A3));
	UpdateCanvas(xu, yu);
}
void CSatStation::Baselines(double &b12, double &b23, double &b13)
{
	double ae, an, be, bn, ah, bh, ch, ce, cn;
	ae = s2d(m_Ae);
	an = s2d(m_An);
	be = s2d(m_Be);
	bn = s2d(m_Bn);
	ce = s2d(m_Ce);
	cn = s2d(m_Cn);
//	ah = s2d(m_DAtoU);
//	bh = s2d(m_DBtoU);
//	ch = s2d(m_DCtoU);
	b12 = sqrt(pow(be - ae, 2.0) + pow(bn - an, 2.0));
	b13 = sqrt(pow(ce - ae, 2.0) + pow(cn - an, 2.0));
	b23 = sqrt(pow(ce - be, 2.0) + pow(cn - bn, 2.0));
}
void CSatStation::ActivateBoxes()
{
/*	m_DAtoUCtrl.EnableWindow(false);
	m_DBtoUCtrl.EnableWindow(false);
	m_DCtoUCtrl.EnableWindow(false);
	m_AngleAUBCtrl.EnableWindow(false);
	m_AngleBUCCtrl.EnableWindow(false);
	*/

	if (m_CheckDD.GetCheck() == BST_CHECKED)
	{
		m_DAtoUCtrl.EnableWindow();
		m_DBtoUCtrl.EnableWindow();
		m_DCtoUCtrl.EnableWindow();
		m_AngleAUBCtrl.EnableWindow(false);
		m_AngleBUCCtrl.EnableWindow(false);
		m_CheckAA.SetCheck(false);

	}
	else if (m_CheckAA.GetCheck() == BST_CHECKED)
	{
		m_DAtoUCtrl.EnableWindow(false);
		m_DBtoUCtrl.EnableWindow(false);
		m_DCtoUCtrl.EnableWindow(false);
		m_AngleAUBCtrl.EnableWindow();
		m_AngleBUCCtrl.EnableWindow();
		m_CheckDD.SetCheck(false);
	}

}


void CSatStation::OnBnClickedRadioDms()
{
	ActivateBoxes();
}


void CSatStation::OnBnClickedRadioDegrees()
{
	ActivateBoxes();
}


void CSatStation::OnBnClickedRadioRadian()
{
	ActivateBoxes();
}


void CSatStation::OnBnClickedCheckAa()
{
	ActivateBoxes();
	// TODO: Add your control notification handler code here
}


void CSatStation::OnBnClickedCheckDd()
{
	ActivateBoxes();
	// TODO: Add your control notification handler code here
}


void CSatStation::OnBnClickedRadioGrad()
{
	ActivateBoxes();
}


void CSatStation::OnBnClickedOk()
{
	m_Point = m_Un;
	m_Point.Append(_T(","));
	m_Point.Append(m_Ue);
	// TODO: Add your control notification handler code here
	CDialogEx::OnOK();
}

void CSatStation::UpdateCanvas(double x, double y)
{
	CPoint3d p3d;
	p3d.xx = x;// point U
	p3d.yy = y;
	m_DrawCanvas.SetData(0, p3d);
	p3d.xx = s2d(m_Ae);// point P
	p3d.yy = s2d(m_An);
	m_DrawCanvas.SetData(1, p3d);
	p3d.xx = s2d(m_Be);// point Q
	p3d.yy = s2d(m_Bn);
	m_DrawCanvas.SetData(2, p3d);
	p3d.xx = s2d(m_Ce);// point R
	p3d.yy = s2d(m_Cn);
	m_DrawCanvas.SetData(3, p3d);
	p3d.xx = x;// back to point U
	p3d.yy = y;
	m_DrawCanvas.SetData(5, p3d);
	p3d.xx = 0;// complement U
	p3d.yy = 0;
	m_DrawCanvas.SetData(4, p3d);
	m_DrawCanvas.Invalidate();
}
