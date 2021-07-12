// UserEllipsoid.cpp : implementation file
//

#include "stdafx.h"
#include "Resource.h"
#include "UserEllipsoid.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CUserEllipsoid dialog


CUserEllipsoid::CUserEllipsoid(CWnd* pParent /*=NULL*/)
	: CDialog(CUserEllipsoid::IDD, pParent)
{
	//{{AFX_DATA_INIT(CUserEllipsoid)
	m_EllName = _T("");
	m_Flattening = _T("");
	m_SMA = _T("");
	//}}AFX_DATA_INIT
}


void CUserEllipsoid::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CUserEllipsoid)
	DDX_Text(pDX, IDC_EDIT_ENAME, m_EllName);
	DDX_Text(pDX, IDC_EDIT_FLAT, m_Flattening);
	DDX_Text(pDX, IDC_EDIT_SMA, m_SMA);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CUserEllipsoid, CDialog)
	//{{AFX_MSG_MAP(CUserEllipsoid)
	ON_EN_CHANGE(IDC_EDIT_ENAME, OnChangeEditEname)
	ON_EN_CHANGE(IDC_EDIT_FLAT, OnChangeEditFlat)
	ON_EN_CHANGE(IDC_EDIT_SMA, OnChangeEditSma)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CUserEllipsoid message handlers

void CUserEllipsoid::OnChangeEditEname() 
{
	UpdateData();	
}

void CUserEllipsoid::OnChangeEditFlat() 
{
	UpdateData();
	
}

void CUserEllipsoid::OnChangeEditSma() 
{
	UpdateData();	
	
}
