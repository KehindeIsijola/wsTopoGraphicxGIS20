// RecordSelector.cpp : implementation file
//

#include "stdafx.h"
#include "Resource.h"
#include "RecordSelector.h"
#include "tpms.h"
#include "..\TopoGraphicxGIS.h"


// CRecordSelector dialog

IMPLEMENT_DYNAMIC(CRecordSelector, CDialog)
CRecordSelector::CRecordSelector(CWnd* pParent /*=NULL*/)
	: CDialog(CRecordSelector::IDD, pParent)
	, m_RecListing(_T(""))
	, m_RecordsFrom(_T(""))
	, m_RecordsTo(_T(""))
	, m_nRecordType(0)
	, m_Selection(_T(""))
{
}

CRecordSelector::~CRecordSelector()
{
}

void CRecordSelector::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_EDIT_RECORDS, m_RecListingCtrl);
	DDX_Control(pDX, IDC_EDIT_FROREC, m_RecordsFromCtrl);
	DDX_Control(pDX, IDC_EDIT_TOREC, m_RecordsToCtrl);
	DDX_Text(pDX, IDC_EDIT_RECORDS, m_RecListing);
	DDX_Text(pDX, IDC_EDIT_FROREC, m_RecordsFrom);
	DDX_Text(pDX, IDC_EDIT_TOREC, m_RecordsTo);
}


BEGIN_MESSAGE_MAP(CRecordSelector, CDialog)
	ON_EN_CHANGE(IDC_EDIT_RECORDS, OnEnChangeEditRecords)
	ON_EN_CHANGE(IDC_EDIT_FROREC, OnEnChangeEditFrorec)
	ON_EN_CHANGE(IDC_EDIT_TOREC, OnEnChangeEditTorec)
	ON_BN_CLICKED(IDC_RADIO_ALL, OnBnClickedRadioAll)
	ON_BN_CLICKED(IDC_RADIO_LIST, OnBnClickedRadioList)
	ON_BN_CLICKED(IDC_RADIO_RANGE, OnBnClickedRadioRange)
	ON_BN_CLICKED(IDOK, OnBnClickedOk)
	ON_BN_CLICKED(IDC_BUTTON_HELP, OnBnClickedButtonHelp)
	ON_BN_CLICKED(IDC_RADIO_SELECTED, OnBnClickedRadioSelected)
END_MESSAGE_MAP()


// CRecordSelector message handlers

void CRecordSelector::OnEnChangeEditRecords()
{
	UpdateData();
	if(!m_RecListing.IsEmpty())
        m_Selection = m_RecListing;
	// TODO:  Add your control notification handler code here
}

void CRecordSelector::OnEnChangeEditFrorec()
{
	UpdateData();
	if(!m_RecordsFrom.IsEmpty())
	{
	m_Selection = m_RecordsFrom;
	m_Selection.Append(_T(" - "));
	}
	if(!m_RecordsTo.IsEmpty())
		m_Selection.Append(m_RecordsTo);

	// TODO:  Add your control notification handler code here
}

void CRecordSelector::OnEnChangeEditTorec()
{
	UpdateData();
	if(!m_RecordsFrom.IsEmpty())
	{
	m_Selection = m_RecordsFrom;
	m_Selection.Append(_T(" - "));
	}
	if(!m_RecordsTo.IsEmpty())
		m_Selection.Append(m_RecordsTo);

	// TODO:  Add your control notification handler code here
}

void CRecordSelector::OnBnClickedRadioAll()
{
	// TODO: Add your control notification handler code here
	m_nRecordType = 0;
	m_RecListingCtrl.EnableWindow(FALSE);
	m_RecordsToCtrl.EnableWindow(FALSE);
	m_RecordsFromCtrl.EnableWindow(FALSE);
}

void CRecordSelector::OnBnClickedRadioList()
{
	// TODO: Add your control notification handler code here
	m_nRecordType = 1;
	m_RecListingCtrl.EnableWindow();
	m_RecordsToCtrl.EnableWindow(FALSE);
	m_RecordsFromCtrl.EnableWindow(FALSE);

}

void CRecordSelector::OnBnClickedRadioRange()
{
	// TODO: Add your control notification handler code here
	m_nRecordType = 2;
	m_RecListingCtrl.EnableWindow(FALSE);
	m_RecordsToCtrl.EnableWindow();
	m_RecordsFromCtrl.EnableWindow();
}
void CRecordSelector::OnBnClickedRadioSelected()
{
	// TODO: Add your control notification handler code here
	m_nRecordType = 3;
	m_RecListingCtrl.EnableWindow(FALSE);
	m_RecordsToCtrl.EnableWindow(FALSE);
	m_RecordsFromCtrl.EnableWindow(FALSE);
}

BOOL CRecordSelector::OnInitDialog()
{
	CDialog::OnInitDialog();
	CString s;

	CheckDlgButton(IDC_RADIO_ALL, TRUE);
	s.LoadString(IDS_RECORDS_ALL);
	GetDlgItem(IDC_RADIO_ALL)->SetWindowText(s);
	s.LoadString(IDS_RECORDS_LIST);
	GetDlgItem(IDC_RADIO_LIST)->SetWindowText(s);
	s.LoadString(IDS_RECORDS_FROM);
	GetDlgItem(IDC_RADIO_RANGE)->SetWindowText(s);
	s.LoadString(IDS_TO);
	GetDlgItem(IDC_STATIC_TOREC)->SetWindowText(s);
	s.LoadString(IDS_STATIC_LIST);
	GetDlgItem(IDC_STATIC_LIST)->SetWindowText(s);
	// TODO:  Add extra initialization here

	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE
}

void CRecordSelector::GetRowNumbers(void)
{
	int l, nDash, nComa, nComa2, n1, n2;
	CString s1, s2, c, selection = m_Selection;
// Remove token
	if(m_Selection.IsEmpty())
		return;
	l = m_Selection.GetLength()- 1;// last index
	nComa = m_Selection.Find(_T(","), l);// check if last char is a comma
	m_Selection.Replace(_T("TO"), _T("-")); // replace TO phrace with hyphen
	nDash = m_Selection.Find(_T("-"), l);// check if last char is a dash
	if(nDash != -1 || nComa != -1)// last char is either a comma or dash
		m_Selection = m_Selection.Left(l);// remove 

	m_RowSel.RemoveAll();// clear receptacle for rows
	while(!selection.IsEmpty());
	{
		s1.Empty();	s2.Empty();
		nDash = selection.Find('-');// get first hypen
		nComa = selection.Find(',');// get first comma
		if(nComa == -1 && nDash == -1)// if no dash or comman,
			nComa = selection.GetLength();// take whole expression

		if(nDash != -1)// for first dash
		{
			s1 = selection.Left(nDash);// first number
			nComa2 = selection.Find(',', nDash);// next comma?
			if(nComa2 == -1 && selection.GetLength() > nDash)//none
				nComa2 = selection.GetLength();// take whole length
			nDash++;
			s2 = selection.Mid(nDash, nComa2 - nDash);// 2nd number
		}
		else if(nComa != -1)
		{
			s1 = selection.Left(nComa);
			nComa2 = nComa;
		}

		n1 = s2i(s1);// first number
		n2 = s2i(s2);// second number
		WORD word = n1;
		do 
		{ 
			m_RowSel.Add(word);
			word++;
		}while( word <= n2);

		nComa2++;
		selection = selection.Right(selection.GetLength() - nComa2);

	}
}

void CRecordSelector::OnBnClickedOk()
{
	// TODO: Add your control notification handler code here
	GetRowNumbers();
	OnOK();
}

void CRecordSelector::OnBnClickedButtonHelp()
{
	CString s = ((CTopoGraphicxGISApp*)AfxGetApp())->m_pszHelpFilePath;
	s.Append(_T("::/hid_Register_RecordSelector.htm"));
	::HtmlHelp(NULL, s, HH_DISPLAY_TOPIC,0);
	// TODO: Add your control notification handler code here
}


