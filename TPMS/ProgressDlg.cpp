// ProgressDlg.cpp : implementation file
//

#include "stdafx.h"
#include "TPMS.h"
#include "ProgressDlg.h"


// CProgressDlg dialog

IMPLEMENT_DYNAMIC(CProgressDlg, CDialog)

CProgressDlg::CProgressDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CProgressDlg::IDD, pParent)
{
	Create(IDD);

}

CProgressDlg::~CProgressDlg()
{
}

void CProgressDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_PROGRESS1, m_progress);
}


BEGIN_MESSAGE_MAP(CProgressDlg, CDialog)
END_MESSAGE_MAP()
void CProgressDlg::PostNcDestroy() 
{
	// TODO: Add your specialized code here and/or call the base class
	delete this;
	CDialog::PostNcDestroy();
}




// CProgressDlg message handlers

int CProgressDlg::Update(int part, int total)
{
	CString s;
	m_progress.SetRange(0, total);
	m_progress.SetPos(part);
	int val = (int) ((double)part / total * 100);
	s.Format(_T("%i%%"), val);
	m_progress.SetWindowText(s);
	return 0;
}
