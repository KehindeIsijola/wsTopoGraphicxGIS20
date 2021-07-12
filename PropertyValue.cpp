// PropertyValue.cpp : implementation file
//

#include "stdafx.h"
#include "resource.h"
#include "PropertyValue.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CPropertyValue dialog


CPropertyValue::CPropertyValue(CWnd* pParent /*=NULL*/)
	: CDialog(CPropertyValue::IDD, pParent)
{
	//{{AFX_DATA_INIT(CPropertyValue)
	m_PropValue = 0;
	//}}AFX_DATA_INIT
}


void CPropertyValue::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CPropertyValue)
	DDX_Control(pDX, IDC_EDIT_PROPVALUE, m_PropValueCtrl);
	DDX_Text(pDX, IDC_EDIT_PROPVALUE, m_PropValue);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CPropertyValue, CDialog)
	//{{AFX_MSG_MAP(CPropertyValue)
	ON_EN_CHANGE(IDC_EDIT_PROPVALUE, OnChangeEditPropvalue)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CPropertyValue message handlers

void CPropertyValue::OnChangeEditPropvalue() 
{
	UpdateData();// retrieve data
}

double CPropertyValue::GetValue()
{
	return double(m_PropValue);
}
