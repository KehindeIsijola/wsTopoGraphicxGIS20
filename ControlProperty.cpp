// ControlProperty.cpp : implementation file
//

#include "stdafx.h"
#include "Resource.h"
#include "ControlProperty.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CControlProperty dialog


CControlProperty::CControlProperty(CWnd* pParent /*=NULL*/)
	: CDialog(CControlProperty::IDD, pParent)
{
	m_ControlOrderNo = 0;
	m_ControlTypeNo = 1;
	//{{AFX_DATA_INIT(CControlProperty)
	m_ControlDistance = 0;
	m_StaticLength.LoadString(IDS_LENGTH_KM);
	//}}AFX_DATA_INIT
}


void CControlProperty::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CControlProperty)
	DDX_Control(pDX, IDC_EDIT_CONTROL_DIST, m_ControlDistanceCtrl);
	DDX_Control(pDX, IDC_STATIC_LENGHT, m_StaticLengthCtrl);
	DDX_Text(pDX, IDC_EDIT_CONTROL_DIST, m_ControlDistance);
	DDX_Text(pDX, IDC_STATIC_LENGHT, m_StaticLength);
	DDV_MaxChars(pDX, m_StaticLength, 200);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CControlProperty, CDialog)
	//{{AFX_MSG_MAP(CControlProperty)
	ON_BN_CLICKED(IDC_CHECK_FIRSTODER, OnCheckFirstoder)
	ON_BN_CLICKED(IDC_CHECK_HORIZONTAL, OnCheckHorizontal)
	ON_BN_CLICKED(IDC_CHECK_HORVER, OnCheckHorver)
	ON_BN_CLICKED(IDC_CHECK_SECOND, OnCheckSecond)
	ON_BN_CLICKED(IDC_CHECK_THIRD, OnCheckThird)
	ON_BN_CLICKED(IDC_CHECK_VERTICAL, OnCheckVertical)
	ON_EN_CHANGE(IDC_EDIT_CONTROL_DIST, OnChangeEditControlDist)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CControlProperty message handlers

CString CControlProperty::GetOrder()
{
	return m_ControlOrder;
}

CString CControlProperty::GetType()
{
	return m_ControlType;
}

void CControlProperty::OnCheckFirstoder() 
{
	m_ControlOrder = _T("First Order");
	m_ControlOrderNo = 0;
	
}

void CControlProperty::OnCheckHorizontal() 
{
	m_ControlType = _T("Horizontal Control");
	m_ControlTypeNo = 1;
	
}

void CControlProperty::OnCheckHorver() 
{
	m_ControlType = _T("Horizontal and Vertical Control");
	m_ControlTypeNo = 0;
}

void CControlProperty::OnCheckSecond() 
{
	m_ControlOrder = _T("Second Order");
	m_ControlOrderNo = 1;
	
}

void CControlProperty::OnCheckThird() 
{
	m_ControlOrder = _T("Third Order");
	m_ControlOrderNo = 2;
	
}

void CControlProperty::OnCheckVertical() 
{
	m_ControlType = _T("Vertical Control");
	m_ControlTypeNo = 2;
	
}

void CControlProperty::OnChangeEditControlDist() 
{
	UpdateData();// retrive	
}

void CControlProperty::SetPrompt(CString &str)
{
	m_StaticLength = str;
	UpdateData(0);
}

int CControlProperty::GetControlOrderNo()
{
	return m_ControlOrderNo;
}

int CControlProperty::GetControlTypeNo()
{
	return m_ControlTypeNo;
}
