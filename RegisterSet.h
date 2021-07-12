// RegisterSet.h: interface of the CRegisterSet class
//
#include "Resource.h"
#include <afxdb.h>        // ODBC

#pragma once
// Column descriptor class
class CColumnInfo {
public:
	// Following is information from the source column
	//
	SWORD fSqlType; // SQL_xxxx type of column
	SWORD fCType; // Mapped C type
	//
	SQLUINTEGER cbPrecision;
	SQLSMALLINT ibScale;
	SQLSMALLINT fNullable;
		SQLINTEGER cbDspSize;
		int nColInRslt;

		const char * szColumnName;
		const char * szFromTable;
		const char * szNamedType;

		CString *pColInfo;
		void * pData; // Memory for the transfer 
};

// code generated on Wednesday, August 02, 2006, 11:12 PM

class CRegisterSet : public CRecordset
{
public:
	CRegisterSet(CDatabase* pDatabase = NULL);
	DECLARE_DYNAMIC(CRegisterSet)
	BOOL PrepareToOpen(UINT nOpenType,	LPCSTR lpszSQL,	DWORD dwOptions);
	BOOL OpenDynamicRowset(CString*);
	LPCSTR  GetInsertString(char*);

// Field/Param Data
	// members
public:
	CPtrArray m_ColumnList;
private:
	UINT m_nOpenType;
	DWORD m_dwOptions;
	CString   m_Query;
	CString   m_QueryNoWhere;
	CString   m_TableSchema;
	LPSTR     m_pcInsertBuffer;
	int       m_iBufferSize;
	int       m_iBufferInc;
	int       m_iBufferSafety;
	BOOL      m_bWasPrepared;

// The string types below (if present) reflect the actual data type of the
// database field - CStringA for ANSI datatypes and CStringW for Unicode
// datatypes. This is to prevent the ODBC driver from performing potentially
// unnecessary conversions.  If you wish, you may change these members to
// CString types and the ODBC driver will perform all necessary conversions.
// (Note: You must use an ODBC driver version that is version 3.5 or greater
// to support both Unicode and these conversions).

	long	m_ID;
	int UpdateDynaRowSet(int iRows, char* szUpdate);

// Overrides
	// Wizard generated virtual function overrides
	public:
	virtual CString GetDefaultConnect();	// Default connection string

	virtual CString GetDefaultSQL(); 	// default SQL for Recordset
	virtual void DoFieldExchange(CFieldExchange* pFX);	// RFX support

	// Implementation
private:
	int   LongBinary(CLongBinary*, char*);
	BOOL  ReplaceWhereClause();
	void  AddColumnInfoToList(CColumnInfo* pColInfo);
	BOOL  AllocStorageForColumnVar(CColumnInfo* pColInfo);
	BOOL  MapColumnSQLTypeToCType(CColumnInfo* pColInfo);
	BOOL  GetCreateParamCount(CColumnInfo* pColInfo);
	BOOL  GenerateTableCreationString(void);
	BOOL  MakeColumnListFromQuery();
	void  DecodeSQLError(RETCODE retCode, HDBC hdbc, HSTMT hstmt, LPSTR pszFile, UINT uiLine);
	CString GetData(CColumnInfo* pColInfo);
	void RefreshData();

		// Implementation
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:
	virtual BOOL Open(UINT nOpenType, LPCSTR lpszSQL, DWORD dwOptions);

};

