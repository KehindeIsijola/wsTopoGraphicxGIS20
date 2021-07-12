// AngConvert.cpp : implementation file
//

#include "stdafx.h"
#include "TPMS.h"
#include "AngConvert.h"
#include "..\TpSymbols.h"
#include "dms.h"
#include "afxdialogex.h"


// CAngConvert dialog

IMPLEMENT_DYNAMIC(CAngConvert, CDialogEx)

CAngConvert::CAngConvert(CWnd* pParent /*=NULL*/)
	: CDialogEx(CAngConvert::IDD, pParent)
	, m_strDms(_T(""))
	, m_strDd(_T(""))
	, m_strRad(_T(""))
	, m_strGrad(_T(""))
{

}

CAngConvert::~CAngConvert()
{
}

void CAngConvert::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_EDIT_DMS, m_Editdms);
	DDX_Control(pDX, IDC_EDIT_DD, m_Editdd);
	DDX_Control(pDX, IDC_EDIT_RAD, m_Editrad);
	DDX_Control(pDX, IDC_EDIT_GRAD, m_Editgrad);
	DDX_Text(pDX, IDC_EDIT_DMS, m_strDms);
	DDX_Text(pDX, IDC_EDIT_DD, m_strDd);
	DDX_Text(pDX, IDC_EDIT_RAD, m_strRad);
	DDX_Text(pDX, IDC_EDIT_GRAD, m_strGrad);
}


BEGIN_MESSAGE_MAP(CAngConvert, CDialogEx)
	ON_EN_CHANGE(IDC_EDIT_DMS, &CAngConvert::OnEnChangeEditDms)
	ON_EN_CHANGE(IDC_EDIT_DD, &CAngConvert::OnEnChangeEditDd)
	ON_EN_CHANGE(IDC_EDIT_RAD, &CAngConvert::OnEnChangeEditRad)
	ON_EN_CHANGE(IDC_EDIT_GRAD, &CAngConvert::OnEnChangeEditGrad)
	ON_BN_CLICKED(IDC_BUTTON1, &CAngConvert::OnBnClickedButton1)
END_MESSAGE_MAP()


// CAngConvert message handlers


void CAngConvert::OnEnChangeEditDms()
{
	UpdateData();
	CString s = m_strDms;
	CDms dms(s);
	
	// TODO:  Add your control notification handler code here
	m_strDd.Format(_T("%f"), dms.radian * RADIAN_TO_DEGREE);
	m_strRad.Format(_T("%f"), dms.radian);
	m_strGrad.Format(_T("%f"), dms.radian * RADIAN_TO_GRAD);
	UpdateData(false);
}


void CAngConvert::OnEnChangeEditDd()
{
	UpdateData();
	CDms dms(Str2Dbl(m_strDd) * DEGREE_TO_RADIAN);
	
	// TODO:  Add your control notification handler code here
	m_strDms = dms.m_sResult;
	m_strRad.Format(_T("%f"), dms.radian);
	m_strGrad.Format(_T("%f"), dms.radian * RADIAN_TO_GRAD);
	UpdateData(false);

}


void CAngConvert::OnEnChangeEditRad()
{
	UpdateData();
	CDms dms(Str2Dbl(m_strRad));
	
	// TODO:  Add your control notification handler code here
	m_strDd.Format(_T("%f"), dms.radian * RADIAN_TO_DEGREE);
	m_strDms = dms.m_sResult;
	m_strGrad.Format(_T("%f"), dms.radian * RADIAN_TO_GRAD);
	UpdateData(false);

}


void CAngConvert::OnEnChangeEditGrad()
{
	UpdateData();
	CDms dms(Str2Dbl(m_strGrad) * GRAD_TO_RADIAN);
	
	// TODO:  Add your control notification handler code here
	m_strDd.Format(_T("%f"), dms.radian * RADIAN_TO_DEGREE);
	m_strRad.Format(_T("%f"), dms.radian);
	m_strDms = dms.m_sResult;
	UpdateData(false);
}


void CAngConvert::OnBnClickedButton1()
{
	CString s = AfxGetApp()->m_pszHelpFilePath;
	s += "::/afx_anglerconversion.htm";
	::HtmlHelp(NULL, s,	HH_DISPLAY_TOPIC,	0);
}

