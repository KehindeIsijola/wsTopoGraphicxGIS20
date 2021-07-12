// UserEntry.cpp : implementation file
//

#include "stdafx.h"
#include "Users.h"
#include "UserEntry.h"


// CUserEntry dialog

IMPLEMENT_DYNAMIC(CUserEntry, CDialog)
CUserEntry::CUserEntry(CWnd* pParent /*=NULL*/)
	: CDialog(CUserEntry::IDD, pParent)
	, m_UserName(_T(""))
	, m_Tel(_T(""))
	, m_Email(_T(""))
	, m_uAdd(_T(""))
	, m_AccessCode(_T(""))
	, m_ProductKey(_T(""))
	, m_newEntry(_T(""))
	, m_pParent(pParent)
{
	Create(IDD, pParent);
}

CUserEntry::~CUserEntry()
{
}

void CUserEntry::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_EDIT1, m_UserNameCtrl);
	DDX_Control(pDX, IDC_EDIT2, m_TelCtrl);
	DDX_Control(pDX, IDC_EDIT3, m_EmailCtrl);
	DDX_Control(pDX, IDC_EDIT4, m_uAddCtrl);
	DDX_Control(pDX, IDC_EDIT5, m_AccessCodeCtrl);
	DDX_Control(pDX, IDC_EDIT6, m_ProductKeyCtrl);
	DDX_Text(pDX, IDC_EDIT1, m_UserName);
	DDX_Text(pDX, IDC_EDIT2, m_Tel);
	DDX_Text(pDX, IDC_EDIT3, m_Email);
	DDX_Text(pDX, IDC_EDIT4, m_uAdd);
	DDX_Text(pDX, IDC_EDIT5, m_AccessCode);
	DDX_Text(pDX, IDC_EDIT6, m_ProductKey);
	DDV_MaxChars(pDX, m_UserName, 260);
	DDV_MaxChars(pDX, m_Tel, 260);
	DDV_MaxChars(pDX, m_Email, 260);
	DDV_MaxChars(pDX, m_uAdd, 260);
	DDV_MaxChars(pDX, m_AccessCode, 260);
	DDV_MaxChars(pDX, m_ProductKey, 260);
}


BEGIN_MESSAGE_MAP(CUserEntry, CDialog)
	ON_EN_CHANGE(IDC_EDIT1, OnEnChangeEdit1)
	ON_EN_CHANGE(IDC_EDIT2, OnEnChangeEdit2)
	ON_EN_CHANGE(IDC_EDIT3, OnEnChangeEdit3)
	ON_EN_CHANGE(IDC_EDIT4, OnEnChangeEdit4)
	ON_EN_CHANGE(IDC_EDIT5, OnEnChangeEdit5)
	ON_EN_CHANGE(IDC_EDIT6, OnEnChangeEdit6)
	ON_BN_CLICKED(IDC_BTNUPDVIEW, OnBnClickedBtnupdview)
	ON_BN_CLICKED(IDC_BTN_CLEARALL, OnBnClickedBtnClearall)
	ON_BN_CLICKED(IDC_BUTTON1, &CUserEntry::OnBnClickedButton1)
END_MESSAGE_MAP()

// CUserEntry message handlers

void CUserEntry::OnEnChangeEdit1()
{
    UpdateData();
	// TODO:  Add your control notification handler code here
}

void CUserEntry::OnEnChangeEdit2()
{

    UpdateData();
}

void CUserEntry::OnEnChangeEdit3()
{
	// with the ENM_CHANGE flag ORed into the mask.

    UpdateData();
}

void CUserEntry::OnEnChangeEdit4()
{

    UpdateData();
}

void CUserEntry::OnEnChangeEdit5()
{
	// accesscode
    UpdateData();
}

void CUserEntry::OnEnChangeEdit6()
{
    UpdateData();

}

void CUserEntry::OnBnClickedBtnupdview()
{
   UpdateData();
	m_ProductKey.Append("\n");
    m_newEntry.Empty();
	m_newEntry.Append(m_UserName); m_newEntry.Append(",");
	m_newEntry.Append(m_Tel);	m_newEntry.Append(",");
	m_newEntry.Append(m_uAdd);	m_newEntry.Append(",");
	m_newEntry.Append(m_Email); m_newEntry.Append(",");
	m_newEntry.Append(m_AccessCode); m_newEntry.Append(",");
	m_newEntry.Append(m_ProductKey);

	m_UserName.Insert(0, _T("UserName:"));
	m_userRecords.Add(m_UserName);
	m_Tel.Insert(0, _T("Tel:"));
	m_userRecords.Add(m_Tel);
	m_uAdd.Insert(0, _T("Add:"));
	m_userRecords.Add(m_uAdd);
	m_Email.Insert(0, _T("Email:"));
	m_userRecords.Add(m_Email);
	m_AccessCode.Insert(0, _T("AccessCode:"));
	m_userRecords.Add(m_AccessCode);

	if(!m_newEntry.IsEmpty())
		m_pParent->SendMessage(WM_COPYDATA);
}

void CUserEntry::OnBnClickedBtnClearall()
{
    m_newEntry.Empty();
	m_ProductKey.Empty();
	m_uAdd.Empty();
	m_Email.Empty();
	m_Tel.Empty();
 	m_UserName.Empty();
	m_AccessCode.Empty();
    UpdateData(FALSE);
}

void CUserEntry::PostNcDestroy()
{
	// TODO: Add your specialized code here and/or call the base class
	delete this;
//	CDialog::PostNcDestroy();
}

void CUserEntry::AutoGen(void)
{
//	static int f = 130;
	CWinApp* pApp = AfxGetApp();
	DWORD seed = pApp->GetProfileInt(TEXT("AppCode"), TEXT("Seed"), 0);
	CString rn;
	srand(seed);
	int n;
	m_AccessCode.Empty();

	for(;;)
	{// first 4 chars, sum to be divisible by 5
		n= rand();
		rn.Format("%d",n);
		rn.Trim();
		if(SumDivisibleBy(rn, 5))
			break;
	  }
	m_AccessCode+=rn.Left(4);

	srand(n);
		for(;;)
		{// second 4 chars, sum to be divisible by 2
		n=rand();
		rn.Format("%d",n);
		rn.Trim();
		if(SumDivisibleBy(rn, 2))
			break;
	  }
        m_AccessCode+=rn.Left(4);

	srand(n);
	for(;;)
	{// third 4 chars, sum to be divisible by 7
		n=rand();
		rn.Format("%d",n);
		rn.Trim();
		if(SumDivisibleBy(rn, 7))
			break;
	  }
	m_AccessCode+=rn.Left(4);

	srand(n);
	for(;;)
	{// last 4 chars, sum to be divisible by 4
		n=rand();
		rn.Format("%d",n);
		rn.Trim();
		if(SumDivisibleBy(rn, 4))
			break;
	  }
	m_AccessCode+=rn.Left(4);
	m_AccessCode.Trim();
	seed=n;
	pApp->WriteProfileInt(TEXT("AppCode"), TEXT("Seed"), (LONG)seed);

}

bool CUserEntry::SumDivisibleBy(CString s, int num)
{
    CString str;
    int n = 0;
    char* ch;

		for (int i = 0; i < 4/*s.GetLength()*/; i++)
		{
            str = s.Mid(i, 1);
	        n += strtol((char*)str.GetBuffer(str.GetLength()), &ch, 10);
	        str.ReleaseBuffer();
		}
		if(n%num != 0)
		    return false;
        return true;
}

void CUserEntry::OnBnClickedButton1()
{
	AutoGen();
	UpdateData(false);
// TODO: Add your control notification handler code here
}
