// DatabaseTable.cpp : implementation file
//

#include "stdafx.h"
#include "TopoGraphicxGIS.h"
#include "RegisterSet.h"
#include "DatabaseTable.h"
#include "afxdialogex.h"


// CDatabaseTable dialog

IMPLEMENT_DYNAMIC(CDatabaseTable, CDialogEx)

CDatabaseTable::CDatabaseTable(CDatabase *db, CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_DLG_SRDATABASE, pParent)
	, m_EditFieldsValue(_T(""))
	, m_EditFilter(_T(""))
	, m_EditQueryValue(_T(""))
	, m_LsbCommands(_T(""))
	, m_LsbFields(_T(""))
	, m_LsbTable(_T(""))
	, m_pSet(NULL)
	, m_db(NULL)
	, m_pList(NULL)
	, m_SQLQuery(_T("SELECT *"))
{
	m_db = db;
}

CDatabaseTable::~CDatabaseTable()
{
}

void CDatabaseTable::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	//  DDX_Control(pDX, IDC_EDIT_FIELDSVALUE, m_EditFieldCtrl);
	DDX_Text(pDX, IDC_EDIT_FIELDSVALUE, m_EditFieldsValue);
	DDX_Control(pDX, IDC_EDIT_FIELDSVALUE, m_EditFieldsValueCtrl);
	DDX_Control(pDX, IDC_EDIT_FILTER, m_EditFilterCtrl);
	DDX_Text(pDX, IDC_EDIT_FILTER, m_EditFilter);
	DDX_Control(pDX, IDC_EDIT_QUERYVALUE, m_EditQueryValueCtrl);
	DDX_Text(pDX, IDC_EDIT_QUERYVALUE, m_EditQueryValue);
	DDX_Control(pDX, IDC_LIST_COMMANDS, m_LsbCommandsCtrl);
	DDX_LBString(pDX, IDC_LIST_COMMANDS, m_LsbCommands);
	DDX_Control(pDX, IDC_LIST_FIELDS, m_LsbFieldsCtrl);
	DDX_LBString(pDX, IDC_LIST_FIELDS, m_LsbFields);
	DDX_Control(pDX, IDC_LIST_TABLE, m_LsbTableCtrl);
	DDX_LBString(pDX, IDC_LIST_TABLE, m_LsbTable);
	DDX_Control(pDX, IDC_RECORDSET, m_TableViewCtrl);
}


BEGIN_MESSAGE_MAP(CDatabaseTable, CDialogEx)
	ON_BN_CLICKED(IDC_BUTTON_ADD, &CDatabaseTable::OnBnClickedButtonAdd)
	ON_BN_CLICKED(IDC_BUTTON_UPDATE, &CDatabaseTable::OnBnClickedButtonUpdate)
	ON_BN_CLICKED(IDC_BUTTON_REFRESH, &CDatabaseTable::OnBnClickedButtonRefresh)
	ON_BN_CLICKED(IDC_BUTTON_DELETE, &CDatabaseTable::OnBnClickedButtonDelete)
	ON_BN_CLICKED(IDC_BUTTON_CLOSE, &CDatabaseTable::OnBnClickedButtonClose)
	ON_EN_CHANGE(IDC_EDIT_QUERYVALUE, &CDatabaseTable::OnEnChangeEditQueryvalue)
	ON_EN_CHANGE(IDC_EDIT_FILTER, &CDatabaseTable::OnEnChangeEditFilter)
	ON_EN_CHANGE(IDC_EDIT_FIELDSVALUE, &CDatabaseTable::OnEnChangeEditFieldsvalue)
END_MESSAGE_MAP()


// CDatabaseTable message handlers


void CDatabaseTable::OnBnClickedButtonAdd()
{
	// TODO: Add your control notification handler code here
}


void CDatabaseTable::OnBnClickedButtonUpdate()
{
	// TODO: Add your control notification handler code here
}


void CDatabaseTable::OnBnClickedButtonRefresh()
{
	RefreshData();
}


void CDatabaseTable::OnBnClickedButtonDelete()
{
	// TODO: Add your control notification handler code here
}


void CDatabaseTable::OnBnClickedButtonClose()
{
	// TODO: Add your control notification handler code here
	m_pSet->Close();
}


BOOL CDatabaseTable::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	m_pSet = new CRegisterSet(m_db);
	m_pSet->PrepareToOpen(CRecordset::snapshot, (LPCSTR)m_SQLQuery.GetBuffer(), CRecordset::none);
	// TODO:  Add extra initialization here

	return TRUE;  // return TRUE unless you set the focus to a control
				  // EXCEPTION: OCX Property Pages should return FALSE
}


void CDatabaseTable::OnEnChangeEditQueryvalue()
{
	// TODO:  If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialogEx::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.

	// TODO:  Add your control notification handler code here
	UpdateData();
}


void CDatabaseTable::OnEnChangeEditFilter()
{
	// TODO:  If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialogEx::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.

	// TODO:  Add your control notification handler code here
	UpdateData();
}


void CDatabaseTable::OnEnChangeEditFieldsvalue()
{
	// TODO:  If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialogEx::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.

	// TODO:  Add your control notification handler code here
	UpdateData();
}

CString CDatabaseTable::GetData(CColumnInfo* pColInfo)
{
	CString csTemp;
	CString strBuffer;
	CString *pSet;

	switch (pColInfo->fSqlType)
	{
	case SQL_BIT:
		strBuffer = *((BOOL *)(pColInfo->pData)) ? _T("TRUE") : _T("FALSE");
		csTemp = strBuffer;
		break;

	case SQL_TINYINT:
	{
		char *pBuffer = (char*)strBuffer.GetBuffer(32);
		_itoa_s(*((BYTE *)(pColInfo->pData)), pBuffer, 32, 10);
	}
	strBuffer.ReleaseBuffer();
	csTemp = strBuffer;

	break;

	case SQL_SMALLINT:
	case SQL_INTEGER:
	{
		char *pBuffer = (char*)strBuffer.GetBuffer(32);
		_itoa_s(*((int *)(pColInfo->pData)), pBuffer, 32, 10);
	}
	strBuffer.ReleaseBuffer();
	csTemp = strBuffer;
	break;

	case SQL_REAL:
	{
		char *pBuffer = (char*)strBuffer.GetBuffer(32);
		sprintf_s(pBuffer, 32, "%#f", *((float *)(pColInfo->pData)));
	}
	strBuffer.ReleaseBuffer();
	csTemp = strBuffer;
	break;

	case SQL_FLOAT:
	case SQL_DOUBLE:
	{
		char *pBuffer = (char*)strBuffer.GetBuffer(32);
		sprintf_s(pBuffer, 32, "%#f", *((double *)(pColInfo->pData)));
		//_sprintf_l(pBuffer, "%#f", *((double *)(pColInfo->pData)));
	}
	strBuffer.ReleaseBuffer();
	csTemp = strBuffer;
	break;

	case SQL_DATE:
	case SQL_TIME:
	case SQL_TIMESTAMP:
		strBuffer = ((CTime *)(pColInfo->pData))->Format("%c");
		csTemp = strBuffer;
		break;

	case SQL_BINARY:
	case SQL_VARBINARY:
		csTemp = "Binary Field";
		break;

	case SQL_DECIMAL:   // ODBC default xfer type
	case SQL_NUMERIC:   // ODBC default xfer type
	case SQL_CHAR:
	case SQL_VARCHAR:
		pSet = (CString *)(pColInfo->pData);
		csTemp = *pSet;
		break;

	case SQL_LONGVARCHAR:
	case SQL_LONGVARBINARY:
		csTemp = "Longvarchar or Longvarbinary";
		break;

	default:
		ASSERT(FALSE);
	}
	return csTemp;
}

void CDatabaseTable::RefreshData()
{
	VARIANT var;
	CRect rect;
	LVITEM lvitem;
	int iActualItem = 0;

	//POSITION rPos;
	int rPos;
//	int index;
	CString csTemp;
	CColumnInfo *pData = NULL;

	VariantInit(&var);
	var.vt = VT_ERROR;
	var.scode = DISP_E_PARAMNOTFOUND;

	if (!m_pSet->IsOpen())
		return;


	// Get pointer to CDynaSet's CColumnInfo list.
	CPtrArray *pList = &m_pSet->m_ColumnList;

	m_TableViewCtrl.GetWindowRect(&rect);

//	rPos = pList->GetHeadPosition();
	rPos = 0;
//	pData = (CColumnInfo *)pList->GetNext(rPos);
	pData = (CColumnInfo *)pList->GetAt(rPos);
	// Navigate through the CCOlumnData to get the field names.
	// Set the columns header text as field names.
	for (int nCol = 0; nCol < (int)m_pSet->m_nFields; nCol++)
	{
		csTemp = pData->szColumnName;// .AllocSysString();

		m_TableViewCtrl.InsertColumn(0, csTemp, LVCFMT_LEFT, rect.Width() * 1 / 3,
			0);

		if (rPos)
			pData = (CColumnInfo *)pList->GetAt(rPos);
		else
			pData = NULL;
		rPos++;
	}

	// Navigate through the recordset.
	for (int iItem = 0; !m_pSet->IsEOF()/* == (BOOL)FALSE < 20*/; iItem++) // insert
							// the items and subitems into the list view.
	{
		// Get the first element.
	//	rPos = pList->GetHeadPosition();
		rPos = 0;
		//pData = (CColumnInfo *)pList->GetNext(rPos);
		pData = (CColumnInfo *)pList->GetAt(rPos);
		// Navigate through the column list
		// and put the data to the list control.
		for (int iSubItem = 0; iSubItem < (int)m_pSet->m_nFields;
			iSubItem++)
		{

			lvitem.mask = LVIF_TEXT | (iSubItem == 0 ? LVIF_IMAGE : 0);
			lvitem.iItem = (iSubItem == 0) ? iItem : iActualItem;
			lvitem.iSubItem = iSubItem;

			csTemp = GetData(pData);
			// calculate the main and sub-item strings
			// for the current item.
			(lvitem.pszText) = csTemp.GetBuffer(csTemp.GetLength());

			if (iSubItem == 0)
				iActualItem = m_TableViewCtrl.InsertItem(&lvitem); // insert new
															 // item.
			else
				m_TableViewCtrl.SetItem(&lvitem); // modify existing item
											// (the sub-item text).

			if (rPos)
				pData = (CColumnInfo *)pList->GetAt(rPos);
			else
				pData = NULL;
		}
		m_pSet->MoveNext();
		rPos++;
	}

}

