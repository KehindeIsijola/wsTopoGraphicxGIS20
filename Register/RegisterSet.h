// RegisterSet.h: interface of the CRegisterSet class
//
#include "Resource.h"
#include <afxdb.h>        // ODBC

#ifdef CREG_IMPL
   #define CLASS_DECL_CREG   __declspec(dllexport)
#else
	#define CLASS_DECL_CREG   __declspec(dllimport)
#endif

#pragma once

// code generated on Wednesday, August 02, 2006, 11:12 PM

class CLASS_DECL_CREG CRegisterSet : public CRecordset
{
public:
	CRegisterSet(CDatabase* pDatabase = NULL);
	DECLARE_DYNAMIC(CRegisterSet)

// Field/Param Data

// The string types below (if present) reflect the actual data type of the
// database field - CStringA for ANSI datatypes and CStringW for Unicode
// datatypes. This is to prevent the ODBC driver from performing potentially
// unnecessary conversions.  If you wish, you may change these members to
// CString types and the ODBC driver will perform all necessary conversions.
// (Note: You must use an ODBC driver version that is version 3.5 or greater
// to support both Unicode and these conversions).

	long	m_ID;
	CString	m_PointId;
	double	m_Northing;
	double	m_Easting;
	double	m_Height;
	CString	m_Location;
	CString	m_Notes;

// Overrides
	// Wizard generated virtual function overrides
	public:
	virtual CString GetDefaultConnect();	// Default connection string

	virtual CString GetDefaultSQL(); 	// default SQL for Recordset
	virtual void DoFieldExchange(CFieldExchange* pFX);	// RFX support

// Implementation
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

};

