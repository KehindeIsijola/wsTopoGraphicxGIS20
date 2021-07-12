#include <afx.h>		// MFC templates
#include <afxtempl.h>		// MFC templates
#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#ifdef TPMS_IMPL
   #define CLASS_DECL_TPMS   __declspec(dllexport)
#else
	#define CLASS_DECL_TPMS   __declspec(dllimport)
#endif
	
class CLASS_DECL_TPMS CPointDataObj : public CObject
{
public:
	CPointDataObj();
//	DECLARE_SERIAL(CPointDataObj)

// Attributes
public:
	CString PointId;
	CString Northing;
	CString Easting;
	CString Height;
	CString Location;
	CString Notes;
	long Data;
	int ListNo;

// Operations
public:
	void FormatPointDataObj(CString& str);

// Implementation
public:
	virtual ~CPointDataObj();
//	virtual void Serialize(CArchive& ar);
};

typedef CTypedPtrArray<CObArray,CPointDataObj*> CPointArray;
