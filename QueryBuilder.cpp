// CQueryBuilder.cpp : implementation file
//

#include "stdafx.h"
#include "TopoGraphicxGIS.h"
#include "RegisterSet.h"
#include "QueryBuilder.h"
#include "afxdialogex.h"


// CQueryBuilder dialog

IMPLEMENT_DYNAMIC(CQueryBuilder, CDialogEx)

CQueryBuilder::CQueryBuilder(CDatabase* pDb, CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_DLG_QUERYBUILDER, pParent)
	, m_SQLString(_T(""))
	, m_Attributes(_T(""))
	, m_WHERE(_T("WHERE"))
{
	
	CODBCFieldInfo odbcInfo;
	CString str;
	//	_T("WHERE 1 = 0")
	pDb->OpenEx(_T("SELECT * FROM * WHERE 1 = 0"), CDatabase::openReadOnly);
	m_pRSet = new CRecordset(pDb);

	for (int nF = 0; nF < m_pRSet->GetODBCFieldCount(); nF++)
	{
		m_pRSet->GetODBCFieldInfo(nF, odbcInfo);
		m_FieldsListCtrl.AddString(odbcInfo.m_strName);
	}

}

CQueryBuilder::~CQueryBuilder()
{
}

void CQueryBuilder::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_EDIT_QUERY, m_SQLStringCtrl);
	DDX_Text(pDX, IDC_EDIT_QUERY, m_SQLString);
	DDX_Control(pDX, IDC_LIST_FIELDS, m_FieldsListCtrl);
	DDX_Control(pDX, IDC_LIST_VALUES, m_ValuesListCtrl);
	DDX_Control(pDX, IDC_EDIT1, m_SampleSQL);
}


BEGIN_MESSAGE_MAP(CQueryBuilder, CDialogEx)
	ON_BN_CLICKED(IDC_BTN_LESSTHAN, &CQueryBuilder::OnBnClickedBtnLessthan)
	ON_BN_CLICKED(IDC_BTN_LESSTHANEQUALTO, &CQueryBuilder::OnBnClickedBtnLessthanequalto)
	ON_BN_CLICKED(IDC_BTN_GREATERTHANEQUALTO, &CQueryBuilder::OnBnClickedBtnGreaterthanequalto)
	ON_BN_CLICKED(IDC_BTN_GREATERTHAN, &CQueryBuilder::OnBnClickedBtnGreaterthan)
	ON_BN_CLICKED(IDC_BTN_EQUAL, &CQueryBuilder::OnBnClickedBtnEqual)
	ON_BN_CLICKED(IDC_BTN_LESSEQUAL, &CQueryBuilder::OnBnClickedBtnLessequal)
	ON_BN_CLICKED(IDC_BTN_AND, &CQueryBuilder::OnBnClickedBtnAnd)
	ON_BN_CLICKED(IDC_BTN_OR, &CQueryBuilder::OnBnClickedBtnOr)
	ON_BN_CLICKED(IDC_BTN_NOT, &CQueryBuilder::OnBnClickedBtnNot)
	ON_BN_CLICKED(IDC_BTN_OPENBRAC, &CQueryBuilder::OnBnClickedBtnOpenbrac)
	ON_BN_CLICKED(IDC_BTN_CLOSEBRAC, &CQueryBuilder::OnBnClickedBtnClosebrac)
	ON_BN_CLICKED(IDC_CHK_SHOWVALUES, &CQueryBuilder::OnBnClickedChkShowvalues)
	ON_BN_CLICKED(IDC_CHK_UPDATEVALUES, &CQueryBuilder::OnBnClickedChkUpdatevalues)
	ON_BN_CLICKED(IDC_BTN_SELECT, &CQueryBuilder::OnBnClickedBtnSelect)
	ON_BN_CLICKED(IDC_BTN_CLEAR, &CQueryBuilder::OnBnClickedBtnClear)
	ON_BN_CLICKED(IDOK, &CQueryBuilder::OnBnClickedOk)
	ON_BN_CLICKED(IDCANCEL, &CQueryBuilder::OnBnClickedCancel)
	ON_EN_CHANGE(IDC_EDIT_QUERY, &CQueryBuilder::OnEnChangeEditQuery)
	ON_LBN_SELCHANGE(IDC_LIST_FIELDS, &CQueryBuilder::OnLbnSelchangeListFields)
	ON_LBN_SELCHANGE(IDC_LIST_VALUES, &CQueryBuilder::OnLbnSelchangeListValues)
END_MESSAGE_MAP()


// CQueryBuilder message handlers

void CQueryBuilder::ComposeQuery()
{
	m_SQLString.Append(_T("SELECT * FROM "));
	m_SQLString.Append(m_Attributes);
	m_SQLString.Append(m_WHERE);
	UpdateData(0);
}

void CQueryBuilder::OnBnClickedBtnLessthan()
{
	CString str;
	GetWindowText(str);
	m_WHERE += str;
	ComposeQuery();
		// TODO: Add your control notification handler code here
}


void CQueryBuilder::OnBnClickedBtnLessthanequalto()
{
	CString str;
	GetWindowText(str);
	m_WHERE += str;
	ComposeQuery();
}


void CQueryBuilder::OnBnClickedBtnGreaterthanequalto()
{
	CString str;
	GetWindowText(str);
	m_WHERE += str;
	ComposeQuery();
}


void CQueryBuilder::OnBnClickedBtnGreaterthan()
{
	CString str;
	GetWindowText(str);
	m_WHERE += str;
	ComposeQuery();
}


void CQueryBuilder::OnBnClickedBtnEqual()
{
	CString str;
	GetWindowText(str);
	m_WHERE += str;
	ComposeQuery();
}


void CQueryBuilder::OnBnClickedBtnLessequal()
{
	CString str;
	GetWindowText(str);
	m_WHERE += str;
	ComposeQuery();
}


void CQueryBuilder::OnBnClickedBtnAnd()
{
	CString str;
	GetWindowText(str);
	m_WHERE += str;
	ComposeQuery();
}


void CQueryBuilder::OnBnClickedBtnOr()
{
	CString str;
	GetWindowText(str);
	m_WHERE += str;
	ComposeQuery();
}


void CQueryBuilder::OnBnClickedBtnNot()
{
	CString str;
	GetWindowText(str);
	m_WHERE += str;
	ComposeQuery();
}


void CQueryBuilder::OnBnClickedBtnOpenbrac()
{
	CString str;
	GetWindowText(str);
	m_WHERE += str;
	ComposeQuery();
}


void CQueryBuilder::OnBnClickedBtnClosebrac()
{
	CString str;
	GetWindowText(str);
	m_WHERE += str;
	ComposeQuery();
}


void CQueryBuilder::OnBnClickedChkShowvalues()
{
}


void CQueryBuilder::OnBnClickedChkUpdatevalues()
{
}


void CQueryBuilder::OnBnClickedBtnSelect()
{
}


void CQueryBuilder::OnBnClickedBtnClear()
{
	m_SQLString = _T("");
	m_Attributes = _T("");
	m_WHERE = _T("WHERE");
	ComposeQuery();
}


void CQueryBuilder::OnBnClickedOk()
{
	// TODO: Add your control notification handler code here
	ComposeQuery();
	CDialogEx::OnOK();
}


void CQueryBuilder::OnBnClickedCancel()
{
	// TODO: Add your control notification handler code here
	m_SQLString = _T("");
	m_Attributes = _T("");
	m_WHERE = _T("WHERE");
	ComposeQuery();
	CDialogEx::OnCancel();
}


BOOL CQueryBuilder::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  Add extra initialization here
	CODBCFieldInfo odbcInfo;
	CString str;
	for (int nF = 0; nF < m_pRSet->GetODBCFieldCount(); nF++)
	{
		m_pRSet->GetODBCFieldInfo(nF, odbcInfo);
		m_FieldsListCtrl.AddString(odbcInfo.m_strName);
	}
	CString strSQL = _T("SELECT[ALL | DISTINCT] field-list FROM table-list[WHERE search-condition][ORDER BY column-list[ASC | DESC]]");
	m_SampleSQL.SetWindowText(strSQL);
//	m_SampleSQL.SetCueBanner(strSQL);

	return TRUE;  // return TRUE unless you set the focus to a control
				  // EXCEPTION: OCX Property Pages should return FALSE
}


void CQueryBuilder::OnEnChangeEditQuery()
{
	// TODO:  If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialogEx::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.

	// TODO:  Add your control notification handler code here
	UpdateData();
	m_SQLString = _T("");
	m_Attributes = _T("");
	m_WHERE = _T("WHERE");
	ComposeQuery();

}


void CQueryBuilder::OnLbnSelchangeListFields()
{
	// TODO: Add your control notification handler code here
	CString str;
	m_FieldsListCtrl.GetText(m_FieldsListCtrl.GetCurSel(), str);
	m_Attributes += str;
}


void CQueryBuilder::OnLbnSelchangeListValues()
{
	CString str;
	int cRec = m_FieldsListCtrl.GetCurSel();
	m_FieldsListCtrl.GetText(cRec, str);
	m_Attributes += str;
	// TODO: Add your control notification handler code here
	{



			// Create and open a database object; 
			// do not load the cursor library

		// Create and open a recordset object 
		// directly from CRecordset. Note that a 
		// table must exist in a connected database. 
		// Use forwardOnly type recordset for best 
		// performance, since only MoveNext is required
		m_pRSet->Open(CRecordset::forwardOnly, _T("SELECT * FROM *"));

		// Create a CDBVariant object to 
		// store field data
		CDBVariant varValue;

		// Loop through the recordset, 
		// using GetFieldValue and 
		// GetODBCFieldCount to retrieve 
		// data in all columns 
		short nFields = m_pRSet->GetODBCFieldCount();
		while (!m_pRSet->IsEOF())
		{
		//	for (short index = 0; index < nFields; index++)
			{
				m_pRSet->GetFieldValue(cRec, varValue);
				// do something with varValue
			}
			m_ValuesListCtrl.AddString(varValue.m_pstring->GetString());
			m_pRSet->MoveNext();
		}
	}
}
