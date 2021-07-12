// AngularOutput.cpp : implementation file
//

#include "stdafx.h"
#include "Resource.h"
#include "AngularOutput.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CAngularOutput dialog


CAngularOutput::CAngularOutput(CWnd* pParent /*=NULL*/)
	: CDialog(CAngularOutput::IDD, pParent)
{
	//{{AFX_DATA_INIT(CAngularOutput)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}


void CAngularOutput::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CAngularOutput)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CAngularOutput, CDialog)
	//{{AFX_MSG_MAP(CAngularOutput)
		// NOTE: the ClassWizard will add message map macros here
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CAngularOutput message handlers
BOOL CAngularOutput::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}
