// RecordSelector.cpp : implementation file
//

#include "stdafx.h"
#include "Resource.h"
#include "RowSelector.h"
#include "tpms.h"
#include "..\TopoGraphicxGIS.h"


// CRowSelector dialog

IMPLEMENT_DYNAMIC(CRowSelector, CDialog)
CRowSelector::CRowSelector(CWnd* pParent /*=NULL*/)
	: CDialog(CRowSelector::IDD, pParent)
	, m_RowsNo(_T(""))
	, m_RowsID(_T(""))
{
}

CRowSelector::~CRowSelector()
{
}

void CRowSelector::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_EDIT_ROWSID, m_RowsIDCtrl);
	DDX_Control(pDX, IDC_EDIT_ROWSNO, m_RowsNoCtrl);
	DDX_Text(pDX, IDC_EDIT_ROWSID, m_RowsID);
	DDX_Text(pDX, IDC_EDIT_ROWSNO, m_RowsNo);
}


BEGIN_MESSAGE_MAP(CRowSelector, CDialog)
	ON_EN_CHANGE(IDC_EDIT_ROWSNO, OnEnChangeEditRowsNo)
	ON_EN_CHANGE(IDC_EDIT_ROWSID, OnEnChangeEditRowsID)
	ON_BN_CLICKED(IDOK, OnBnClickedOk)
	ON_BN_CLICKED(IDC_BUTTON_HELP, OnBnClickedButtonHelp)
END_MESSAGE_MAP()


// CRowSelector message handlers

void CRowSelector::OnEnChangeEditRowsNo()
{
	UpdateData();

	// TODO:  Add your control notification handler code here
}

void CRowSelector::OnEnChangeEditRowsID()
{
	UpdateData();

	// TODO:  Add your control notification handler code here
}

BOOL CRowSelector::OnInitDialog()
{
	CDialog::OnInitDialog();
	// TODO:  Add extra initialization here

	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE
}

void CRowSelector::GetRowNumbers(void)
{
	int l, nDash, nComa, nComa2, n1, n2;
	CString s1, s2, c, selection = m_RowsNo;
// Remove token
	if(m_RowsNo.IsEmpty())
		return;
	l = m_RowsNo.GetLength()- 1;// last index
	nComa = m_RowsNo.Find(_T(","), l);// check if last char is a comma
	m_RowsNo.Replace(_T("TO"), _T("-")); // replace TO phrace with hyphen
	nDash = m_RowsNo.Find(_T("-"), l);// check if last char is a dash
	if(nDash != -1 || nComa != -1)// last char is either a comma or dash
		m_RowsNo = m_RowsNo.Left(l);// remove 
	selection = m_RowsNo;
	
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

void CRowSelector::GetRowIds(void)
{
	int l, nDash, nComa, nComa2;
	CString s1, s2, c, selection = m_RowsID;
// Remove token
	if(m_RowsID.IsEmpty())
		return;
	l = m_RowsID.GetLength()- 1;// last index
	nComa = m_RowsID.Find(_T(","), l);// check if last char is a comma
	m_RowsID.Replace(_T("TO"), _T("-")); // replace TO phrace with hyphen
	nDash = m_RowsID.Find(_T("-"), l);// check if last char is a dash
	if(nDash != -1 || nComa != -1)// last char is either a comma or dash
		m_RowsID = m_RowsID.Left(l);// remove 
	selection = m_RowsID;
	
	m_IdSel.RemoveAll();// clear receptacle for row ids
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
			m_IdSel.Add(s1);
			m_IdSel.Add(s2);
		}
		else if(nComa != -1)
		{
			s1 = selection.Left(nComa);
			nComa2 = nComa;
			m_IdSel.Add(s1);
		}

		nComa2++;
		selection = selection.Right(selection.GetLength() - nComa2);

	}
}

void CRowSelector::OnBnClickedOk()
{
	// TODO: Add your control notification handler code here
	GetRowNumbers();
	GetRowIds();
	OnOK();
}

void CRowSelector::OnBnClickedButtonHelp()
{
	CString s = ((CTopoGraphicxGISApp*)AfxGetApp())->m_pszHelpFilePath;
	s.Append(_T("::/hid_RowSelector.htm"));
	::HtmlHelp(NULL, s, HH_DISPLAY_TOPIC,0);
	// TODO: Add your control notification handler code here
}


