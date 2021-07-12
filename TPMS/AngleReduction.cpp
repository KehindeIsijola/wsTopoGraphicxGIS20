#include "stdafx.h"
#include "Resource.h"
#include "..\TopoGraphicxGIS.h"
#include "Dms.h"
#include "tpms.h"
#include "AngleReduction.h"
#include <math.h>

CAngleReduction::CAngleReduction(CWnd* pParent /*=NULL*/)
	: CDialogEx(CAngleReduction::IDD, pParent)
	, m_DrawCanvas(CMyStatic::Reduction)
	, m_strBS(_T(""))
	, m_strFS(_T(""))
	, m_strMeasured(_T("3.0"))
{
	//{{AFX_DATA_INIT(CSatStation)
	//}}AFX_DATA_INIT
}

void CAngleReduction::DoDataExchange(CDataExchange* pDX)
{
	// TODO: Add your specialized code here and/or call the base class

	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_EDIT_BS, m_editBS);
	DDX_Control(pDX, IDC_EDIT_FS, m_editFS);
	DDX_Control(pDX, IDC_STATIC_ARED, m_DrawCanvas);
	DDX_Text(pDX, IDC_EDIT_BS, m_strBS);
	DDX_Text(pDX, IDC_EDIT_FS, m_strFS);
	DDX_Control(pDX, IDC_RADIO_DMS, m_RadioDms);
	DDX_Control(pDX, IDC_RADIO_RADIAN, m_RadioRadian);
	DDX_Control(pDX, IDC_RADIO_DEGREES, m_RadioDegrees);
	DDX_Control(pDX, IDC_RADIO_GRAD, m_RadioGrad);
	DDX_Control(pDX, IDC_EDIT_MEASURED, m_editMeasured);
	DDX_Text(pDX, IDC_EDIT_MEASURED, m_strMeasured);
}

BEGIN_MESSAGE_MAP(CAngleReduction, CDialogEx)
	ON_EN_CHANGE(IDC_EDIT_BS, &CAngleReduction::OnEnChangeEditBs)
	ON_EN_CHANGE(IDC_EDIT_FS, &CAngleReduction::OnEnChangeEditFs)
END_MESSAGE_MAP()


BOOL CAngleReduction::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  Add extra initialization here
	m_DrawCanvas.Invalidate();
	m_editBS.SetMask(_T("###°##'##.###\""));
	m_editFS.SetMask(_T("###°##'##.###\""));

	return TRUE;  // return TRUE unless you set the focus to a control
				  // EXCEPTION: OCX Property Pages should return FALSE
}


void CAngleReduction::OnEnChangeEditBs()
{
	UpdateData();
	if (m_strBS.IsEmpty())
		return;

	if (m_RadioDms.GetCheck() == BST_CHECKED)
	{
		CDms dms(m_strBS);
		m_dAngleA = dms.radian;
		CDms ma(GetMeasured(m_dAngleA, m_dAngleB));
		m_editMeasured.SetWindowText(ma.m_sResult);
	}
	else if (m_RadioDegrees.GetCheck() == BST_CHECKED)
	{
		m_dAngleA = s2d(m_strBS) * (PI / 180.0);
		CDms ma(GetMeasured(m_dAngleA, m_dAngleB));
		m_editMeasured.SetWindowText(d2s(ma.degrees));
	}
	else if (m_RadioRadian.GetCheck() == BST_CHECKED)
	{
		m_dAngleA = s2d(m_strBS);
		CDms ma(GetMeasured(m_dAngleA, m_dAngleB));
		m_editMeasured.SetWindowText(d2s(ma.radian));
	}
	else if (m_RadioGrad.GetCheck() == BST_CHECKED)
	{
		m_dAngleA = s2d(m_strBS) * (PI / 200.0);
		CDms ma(GetMeasured(m_dAngleA, m_dAngleB));
		m_editMeasured.SetWindowText(d2s(ma.grad));
	}
}

double CAngleReduction::GetMeasured(double AngleA, double AngleB)
{
	double meas = AngleB - AngleA;
	if (meas < 0.0)
		meas += 2.0*PI;
	return meas;
}

void CAngleReduction::OnEnChangeEditFs()
{
	UpdateData();
	if (m_strFS.IsEmpty())
		return;
	if (m_RadioDms.GetCheck() == BST_CHECKED)
	{
		CDms dms(m_strFS);
		m_dAngleB = dms.radian;
		CDms ma(GetMeasured(m_dAngleA, m_dAngleB));
		m_editMeasured.SetWindowText(ma.m_sResult);
	}
	else if (m_RadioDegrees.GetCheck() == BST_CHECKED)
	{
		m_dAngleB = s2d(m_strFS) * (PI / 180.0);
		CDms ma(GetMeasured(m_dAngleA, m_dAngleB));
		m_editMeasured.SetWindowText(d2s(ma.degrees));
	}
	else if (m_RadioRadian.GetCheck() == BST_CHECKED)
	{
		m_dAngleB = s2d(m_strFS);
		CDms ma(GetMeasured(m_dAngleA, m_dAngleB));
		m_editMeasured.SetWindowText(d2s(ma.radian));
	}
	else if (m_RadioGrad.GetCheck() == BST_CHECKED)
	{
		m_dAngleB = s2d(m_strFS) * (PI / 200.0);
		CDms ma(GetMeasured(m_dAngleA, m_dAngleB));
		m_editMeasured.SetWindowText(d2s(ma.grad));
	}
}

void CAngleReduction::DrawCanvas()
{
	/*
						 A
						 *
					   *   
					 *       
				   *           
				 *               
			   *                  
			B * * * * * * * * * * * *C
*/
	m_DrawCanvas.SetAngle(s2d(m_strMeasured));
	m_DrawCanvas.Invalidate();

}
