// RegisterSet.cpp : implementation of the CRegister2Set class
//

#include "stdafx.h"
#include "TopoGraphicxGIS.h"
#include "RegisterSet.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CRegisterSet implementation

// code generated on Wednesday, August 02, 2006, 11:12 PM

IMPLEMENT_DYNAMIC(CRegisterSet, CRecordset)

CRegisterSet::CRegisterSet(CDatabase* pdb)
	: CRecordset(pdb)
{
	m_ID = 0;
	m_nDefaultType = OpenType::snapshot;
	m_pDatabase = pdb;
}

//#error Security Issue: The connection string may contain a password
// The connection string below may contain plain text passwords and/or
// other sensitive information. Please remove the #error after reviewing
// the connection string for any security related issues. You may want to
// store the password in some other form or use a different user authentication.
CString CRegisterSet::GetDefaultConnect()
{
	return _T("ODBC");
}

CString CRegisterSet::GetDefaultSQL()
{
	return _T("[Table1]");
}

//void CRegisterSet::DoFieldExchange(CFieldExchange* pFX)
//{
//	pFX->SetFieldType(CFieldExchange::outputColumn);
// Macros such as RFX_Text() and RFX_Int() are dependent on the
// type of the member variable, not the type of the field in the database.
// ODBC will try to automatically convert the column value to the requested type
//	RFX_Long(pFX, _T("[ID]"), m_ID);
//}
/////////////////////////////////////////////////////////////////////////////
// CRegisterSet diagnostics

#ifdef _DEBUG
void CRegisterSet::AssertValid() const
{
	CRecordset::AssertValid();
}

void CRegisterSet::Dump(CDumpContext& dc) const
{
	CRecordset::Dump(dc);
}
#endif //_DEBUG

int CRegisterSet::UpdateDynaRowSet(int iRows, char* szUpdate)
{
/*	
CString     WorkingString;
	long        RecordCount = 0;
	CColumnInfo*    pColInfo;

	// NOTE: this assumes the RecordCount is set previous to
	// entry to this function

	// Move cursor back to previous row.
	for (RecordCount = 0; RecordCount < iRows; RecordCount++)
	{
		DynaRowSet->MovePrev();
		if (DynaRowSet->IsBOF())
			return FALSE;
	}

	// Now start moving forward, Editing as we go.
	for (RecordCount = 0; RecordCount < iRows; RecordCount++)
	{
		// Is Recordset empty?
		if ((DynaRowSet->IsEOF()) || (DynaRowSet->IsBOF()))
		{
			LogError("UpdateSQL(): No Rows found to Update!");
			return FALSE;
		}
		// Is it an updateable Recordset?
		if (!DynaRowSet->CanUpdate())
		{
			LogError("UpdateSQL(): Recordset is not Updateable!");
			return FALSE;
		}
		// Set recordset for Edit mode.
		DynaRowSet->Edit();

		// Get the first field of the record.
		pColInfo = (CColumnInfo*)DynaRowSet->m_ColumnList.GetAt(0);

		WorkingString = *(CString*)pColInfo->pData;
		*(CString*)pColInfo->pData += szUpdate + " ";

		// Dirty the field indicator so to force the Update().
		DynaRowSet->SetFieldDirty((CString*)pColInfo->pData, TRUE)
			;
		// Attempt to update the row.
		if (!DynaRowSet->Update())
		{
			LogError("UpdateSQL(): Update failed!");
			return FALSE;
		}
		// Move to next record.
		DynaRowSet->MoveNext();
	}
	*/
	return TRUE;
}

BOOL CRegisterSet::PrepareToOpen(UINT nOpenType, LPCSTR lpszSQL, DWORD dwOptions)
{
	m_nOpenType = nOpenType;
	m_dwOptions = dwOptions;
	m_Query = lpszSQL;
	m_pDatabase->Open((LPCTSTR)lpszSQL, NULL, NULL, _T("ODBC"));
	MakeColumnListFromQuery();

	return TRUE;
}

BOOL CRegisterSet::MakeColumnListFromQuery()
{
	BOOL       bRtn = FALSE; // Assume we'll fail; allow reselect
	RETCODE    rc;         // Return code from ODBC functions
	CColumnInfo*   pColInfo;   // Data type output for each column
	int        index;      // Index for columns
	short      iCols;      // the number of columns in this query
	HSTMT      hStmt;      // allocated and used in this function


	// check if this object was constructed sans open CDatabase
	if ((m_hstmt == SQL_NULL_HSTMT) || (!m_pDatabase->IsOpen()))
		ThrowDBException(SQL_INVALID_HANDLE);
	//  <<--< it was, so toss cookies...

// safe to continue, so create a meta-data only query
	ReplaceWhereClause();
	// Get a HSTMT for use in this function
	rc = SQLAllocHandle(SQL_HANDLE_DBC, m_pDatabase->m_hdbc, &hStmt);
//	rc = ::SQLAllocStmt(m_pDatabase->m_hdbc, &hStmt);
	if(rc == SQL_ERROR)
//	if (SQL_NOTSUCCESSFUL(rc))
	{
		DecodeSQLError(rc, m_pDatabase->m_hdbc, hStmt, THIS_FILE, __LINE__);
		goto cleanup;
	}

	// Execute the query and retrieve the results
	rc = ::SQLExecDirect(hStmt,	(SQLWCHAR*)m_QueryNoWhere.GetBuffer(m_QueryNoWhere.GetLength()), m_QueryNoWhere.GetLength());
	if(rc == SQL_ERROR)
//	if (SQL_NOTSUCCESSFUL(rc))
	{
		DecodeSQLError(rc, m_pDatabase->m_hdbc, hStmt, THIS_FILE, __LINE__);
		m_QueryNoWhere.ReleaseBuffer();
		goto cleanup;
	}
	m_QueryNoWhere.ReleaseBuffer();

	// how many columns are there in this select?
	rc = ::SQLNumResultCols(hStmt, &iCols);
	if(rc == SQL_ERROR)
//	if (SQL_NOTSUCCESSFUL(rc))
	{
		DecodeSQLError(rc, m_pDatabase->m_hdbc, hStmt, THIS_FILE, __LINE__);
		goto cleanup;
	}

	// make the CPtrArray large enough to hold all of the
	// CColumnInfo *'s
	// m_ColumnList.SetSize(iCols);

   // now loop through the column set gathering facts about each one
   // to store in a CColumnInfo class for each column. All the
   // CColumnInfo classes will be added to the m_ColumnList 
	for (index = 0; index < iCols; index++)
	{
		pColInfo = new CColumnInfo;
		if (pColInfo == NULL)
			goto cleanup;
		pColInfo->nColInRslt = index + 1;

		// get the SQL_xxx type (and related info) for the column
		rc = ::SQLDescribeCol(hStmt,
			(UWORD)(index + 1),
			NULL,
			0,
			NULL,
			&pColInfo->fSqlType,
			&pColInfo->cbPrecision,
			&pColInfo->ibScale,
			&pColInfo->fNullable);
		if(rc == SQL_ERROR)
	//	if (SQL_NOTSUCCESSFUL(rc))
		{
			DecodeSQLError(rc, m_pDatabase->m_hdbc, hStmt, THIS_FILE, __LINE__);
			goto cleanup;
		}

		// Get the named type of the column for mapping
		//
		rc = ::SQLColAttributes(hStmt,
			(UWORD)(index + 1),
			SQL_COLUMN_TYPE_NAME,
			&pColInfo->szNamedType,
			sizeof(pColInfo->szNamedType),
			NULL,
			NULL);
		if(rc == SQL_ERROR)
	//	if (SQL_NOTSUCCESSFUL(rc))
		{
			DecodeSQLError(rc, m_pDatabase->m_hdbc, hStmt, THIS_FILE, __LINE__);
			goto cleanup;// < / u>< / b>< / p>

		}

		// Get the display size in case this column gets converted to char
		//
		rc = ::SQLColAttributes(hStmt,
			(UWORD)(index + 1),
			SQL_COLUMN_DISPLAY_SIZE,
			NULL,
			sizeof(pColInfo->cbDspSize),
			NULL,
			&pColInfo->cbDspSize);
		if(rc == SQL_ERROR)
	//	if (SQL_NOTSUCCESSFUL(rc))
		{
			DecodeSQLError(rc, m_pDatabase->m_hdbc, hStmt, THIS_FILE, __LINE__);
			goto cleanup;
		}

		// Get the name of this column
		//
		rc = ::SQLColAttributes(hStmt,
			(UWORD)(index + 1),
			SQL_COLUMN_NAME,
			&pColInfo->szColumnName,
			sizeof(pColInfo->szColumnName),
			NULL,
			NULL);
		if(rc == SQL_ERROR)
	//	if (SQL_NOTSUCCESSFUL(rc))
		{
			DecodeSQLError(rc, m_pDatabase->m_hdbc, hStmt, THIS_FILE, __LINE__);
			goto cleanup;
		}

		// Get the name of the table containing this column
		//
		rc = ::SQLColAttributes(hStmt,
			(UWORD)(index + 1),
			SQL_COLUMN_TABLE_NAME,
			&pColInfo->szFromTable,
			sizeof(pColInfo->szFromTable),
			NULL,
			NULL);
		if(rc == SQL_ERROR)
	//	if (SQL_NOTSUCCESSFUL(rc))
		{
			DecodeSQLError(rc, m_pDatabase->m_hdbc, hStmt, THIS_FILE, __LINE__);
			goto cleanup;
		}

		// now that we have all the info we need on this column
		// finish up by allocating storage for this column's local
		// member variable and adding the finished CColumnInfo to
		// the column list
		if (!AllocStorageForColumnVar(pColInfo))
			goto cleanup;

		if (!(MapColumnSQLTypeToCType(pColInfo))
			|| !(GetCreateParamCount(pColInfo)))
			goto cleanup;

		m_ColumnList.Add(pColInfo);
		m_nFields++;
//		AddColumnInfoToList(pColInfo);
	}
	// if we get here, all went well
	if (GenerateTableCreationString())
		bRtn = TRUE;
	// Clean up the statement handle
	//
cleanup:
	SQLFreeStmt(hStmt, SQL_CLOSE);
	SQLFreeStmt(hStmt, SQL_UNBIND);
	return bRtn;
}


void CRegisterSet::DoFieldExchange(CFieldExchange* pFX)
{
#define MAX_READ  32767

	UINT     kounter = 0;
	CColumnInfo* pColInfo;

	//{{AFX_FIELD_MAP(CColumns)
	//}}AFX_FIELD_MAP
	pFX->SetFieldType(CFieldExchange::outputColumn);

	while (kounter < m_nFields)
	{
		pColInfo = (CColumnInfo *)m_ColumnList.GetAt(kounter);
		switch (pColInfo->fSqlType)
		{
			// character family
		case SQL_CHAR:
		case SQL_VARCHAR:
			RFX_Text(pFX, (LPCTSTR)pColInfo->szColumnName, ((LPSTR)pColInfo->pData), (int)pColInfo->cbDspSize);
			break;
		case SQL_LONGVARCHAR:
			RFX_Text(pFX, (LPCTSTR)pColInfo->szColumnName, ((LPSTR)pColInfo->pData),MAX_READ);
			break;
			// Integer family
		case SQL_BIT:
			RFX_Bool(pFX, (LPCTSTR)pColInfo->szColumnName, *((BOOL *)pColInfo->pData));
			break;
		case SQL_TINYINT:
			RFX_Byte(pFX, (LPCTSTR)pColInfo->szColumnName, *((BYTE *)(pColInfo->pData)));
			break;
		case SQL_SMALLINT:
		case SQL_INTEGER:
			RFX_Int(pFX, (LPCTSTR)pColInfo->szColumnName, *((int *)(pColInfo->pData)));
			break;
		case SQL_REAL:
			RFX_Single(pFX, (LPCTSTR)pColInfo->szColumnName, *((float *)(pColInfo->pData)));
			break;
		case SQL_FLOAT:
		case SQL_DOUBLE:
			RFX_Double(pFX, (LPCTSTR)pColInfo->szColumnName, *((double *)(pColInfo->pData)));
			break;
		default:
			//...
			//More cases in source file
			;
		}
	}
}

BOOL  CRegisterSet::ReplaceWhereClause()
{
	int n = m_Query.ReverseFind('W');
	m_QueryNoWhere = m_Query.Left(n);
	m_QueryNoWhere =+ _T("WHERE 1 = 0");
	return TRUE;

}
void  CRegisterSet::AddColumnInfoToList(CColumnInfo* pColInfo)
{
	m_ColumnList.Add(pColInfo);
	m_nFields++;
	// Get the next column's information
//	DynaRowSet->MoveNext();

}
BOOL  CRegisterSet::AllocStorageForColumnVar(CColumnInfo* pColInfo)
{
	// Allocate an object of the appropriate type to store
 // the column data
	switch (pColInfo->fSqlType)
	{
	case SQL_BIT:
		pColInfo->pData = (void *)new BOOL;
		break;

	case SQL_TINYINT:
		pColInfo->pData = (void *)new BYTE;
		break;

	case SQL_SMALLINT:
		pColInfo->pData = (void *)new int;
		break;
	case SQL_CHAR:
	case SQL_VARCHAR:
		pColInfo->pData = (void *)new CString();
		break;
	case SQL_LONGVARCHAR:
		pColInfo->pData = (void *)new CString();
		break;
	case SQL_WLONGVARCHAR:
		break;
	case SQL_DECIMAL:
	case SQL_NUMERIC:
		pColInfo->pData = (void *)new double();
		break;
	case SQL_REAL:
	case SQL_FLOAT:
		pColInfo->pData = (void *)new float();
		break;
	case SQL_DOUBLE:
	case SQL_BIGINT:
	case SQL_BINARY:
	case SQL_VARBINARY:
	case SQL_LONGVARBINARY://?
		pColInfo->pData = (void *)new double();
	case SQL_WCHAR:
		break;
	default:

		ASSERT(FALSE);
	}
	return TRUE;

}
BOOL  CRegisterSet::MapColumnSQLTypeToCType(CColumnInfo* pColInfo)
{
/*
	switch (pColInfo->fSqlType)
	{
	case SQL_BIGINT:
		pColInfo->fCType = long;
	case SqlDbType.Binary:
	case SqlDbType.Image:
	case SqlDbType.Timestamp:
	case SqlDbType.VarBinary:
		return typeof(byte[]);

	case SqlDbType.Bit:
		return typeof(bool ? );

	case SqlDbType.Char:
	case SqlDbType.NChar:
	case SqlDbType.NText:
	case SqlDbType.NVarChar:
	case SqlDbType.Text:
	case SqlDbType.VarChar:
	case SqlDbType.Xml:
		return typeof(string);
	case SqlDbType.DateTime:
	case SqlDbType.SmallDateTime:
	case SqlDbType.Date:
	case SqlDbType.Time:
	case SqlDbType.DateTime2:
		return typeof(DateTime ? );

	case SqlDbType.Decimal:
	case SqlDbType.Money:
	case SqlDbType.SmallMoney:
		return typeof(decimal ? );

	case SqlDbType.Float:
		return typeof(double ? );

	case SqlDbType.Int:
		return typeof(int ? );

	case SqlDbType.Real:
		return typeof(float ? );

	case SqlDbType.UniqueIdentifier:
		return typeof(Guid ? );
	case SqlDbType.SmallInt:
		return typeof(short ? );

	case SqlDbType.TinyInt:
		return typeof(byte ? );

	case SqlDbType.Variant:
	case SqlDbType.Udt:
		return typeof(object);

	case SqlDbType.Structured:
		return typeof(DataTable);

	case SqlDbType.DateTimeOffset:
		return typeof(DateTimeOffset ? );

	default:
		throw new ArgumentOutOfRangeException("sqlType");
	}
	*/
	return TRUE;
}

BOOL CRegisterSet::OpenDynamicRowset(CString*)
{
	return 1;
}

LPCSTR  CRegisterSet::GetInsertString(char*)
{
	return (LPCSTR)0;
}

BOOL  CRegisterSet::GetCreateParamCount(CColumnInfo* pColInfo)
{
	return TRUE;
}
BOOL  CRegisterSet::GenerateTableCreationString(void)
{
	CString Attributes = _T("");
	for (int i = 0; i < m_ColumnList.GetCount(); i++)
	{
		CColumnInfo *ci = (CColumnInfo*)m_ColumnList[i];
		CString s = _T("[");
		s.Append((wchar_t*)ci->szColumnName); s.Append(_T("]"));

		Attributes =+s;
	}
	return TRUE;

}
void  CRegisterSet::DecodeSQLError(RETCODE retCode, HDBC hdbc, HSTMT hstmt, LPSTR pszFile, UINT uiLine)
{

}
BOOL CRegisterSet::Open(UINT nOpenType, LPCSTR lpszSQL, DWORD dwOptions)
{
		return CRecordset::Open(nOpenType, (LPCTSTR)lpszSQL, dwOptions);
}
/*
// Function to convert the data in pData to Cstring.
CString CRegisterSet::GetData(CColumnInfo* pColInfo)
{
	CString csTemp;
	CString strBuffer;
	CString *pSet;

	switch (pColInfo->fSqlType)
	{
	case SQL_BIT:
		strBuffer = *((BOOL *)(pColInfo->pData)) ? _T("TRUE") :	_T("FALSE");
		csTemp = strBuffer;
		break;

	case SQL_TINYINT:
	{
		char *pBuffer = strBuffer.GetBuffer(32);
		_itoa(*((BYTE *)(pColInfo->pData)), pBuffer, 10);
	}
	strBuffer.ReleaseBuffer();
	csTemp = strBuffer;

	break;

	case SQL_SMALLINT:
	case SQL_INTEGER:
	{
		char *pBuffer = strBuffer.GetBuffer(32);
		_itoa(*((int *)(pColInfo->pData)), pBuffer, 10);
	}
	strBuffer.ReleaseBuffer();
	csTemp = strBuffer;
	break;

	case SQL_REAL:
	{
		char *pBuffer = strBuffer.GetBuffer(32);
		sprintf(pBuffer, "%#f", *((float *)(pColInfo->pData)));
	}
	strBuffer.ReleaseBuffer();
	csTemp = strBuffer;
	break;

	case SQL_FLOAT:
	case SQL_DOUBLE:
	{
		char *pBuffer = strBuffer.GetBuffer(32);
		sprintf(pBuffer, "%#f", *((double *)(pColInfo->pData)));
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

void CRegisterSet::RefreshData()
{
	VARIANT var;
	CRect rect;
	LVITEM lvitem;
	int iActualItem = 0;

	POSITION rPos;
	CString csTemp;
	CColumnInfo *pData = NULL;

	VariantInit(&var);
	var.vt = VT_ERROR;
	var.scode = DISP_E_PARAMNOTFOUND;

	if (!m_pSet->IsOpen())
		return;


	// Get pointer to CDynaSet's CColumnData list.
	CPtrList *pList = &m_pSet->m_pList;

	m_lstData.GetWindowRect(&rect);

	rPos = pList->GetHeadPosition();
	pData = (CColumnInfo *)pList->GetNext(rPos);
	// Navigate through the CCOlumnData to get the field names.
	// Set the columns header text as field names.
	for (int nCol = 0; nCol < (int)m_pSet->m_nFields; nCol++)
	{
		csTemp = pData->szColumnName;// .AllocSysString();

		m_lstData.InsertColumn(0, csTemp, LVCFMT_LEFT, rect.Width() * 1 / 3,
			0);

		if (rPos)
			pData = (CColumnInfo *)pList->GetNext(rPos);
		else
			pData = NULL;
	}

	// Navigate through the recordset.
	for (int iItem = 0; m_pSet->IsEOF() != TRUE < 20; iItem++) // insert
							// the items and subitems into the list view.
	{
		// Get the first element.
		rPos = pList->GetHeadPosition();
		pData = (CColumnInfo *)pList->GetNext(rPos);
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
				iActualItem = m_lstData.InsertItem(&lvitem); // insert new
															 // item.
			else
				m_lstData.SetItem(&lvitem); // modify existing item
											// (the sub-item text).

			if (rPos)
				pData = (CColumnInfo *)pList->GetNext(rPos);
			else
				pData = NULL;
		}
		m_pSet->MoveNext();
	}

}
*/