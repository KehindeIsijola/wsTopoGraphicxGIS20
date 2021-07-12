// RegisterSet.cpp : implementation of the CRegister2Set class
//

#include "stdafx.h"
#include "Register.h"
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
	m_PointId = L"";
	m_Northing = 0.0;
	m_Easting = 0.0;
	m_Height = 0.0;
	m_Location = L"";
	m_Notes = L"";
	m_nFields = 7;
	m_nDefaultType = dynaset;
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
	//return _T("[Table1]");
	return _T("[CoordinateBook]");
}

void CRegisterSet::DoFieldExchange(CFieldExchange* pFX)
{
	pFX->SetFieldType(CFieldExchange::outputColumn);
// Macros such as RFX_Text() and RFX_Int() are dependent on the
// type of the member variable, not the type of the field in the database.
// ODBC will try to automatically convert the column value to the requested type
	RFX_Long(pFX, _T("[ID]"), m_ID);
	RFX_Text(pFX, _T("[PointId]"), m_PointId);
	RFX_Double(pFX, _T("[Northing]"), m_Northing);
	RFX_Double(pFX, _T("[Easting]"), m_Easting);
	RFX_Double(pFX, _T("[Height]"), m_Height);
	RFX_Text(pFX, _T("[Location]"), m_Location);
	RFX_Text(pFX, _T("[Notes]"), m_Notes);

}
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

