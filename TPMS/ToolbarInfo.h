#if !defined(AFX_TOOLBARINFO_H_)
#define AFX_AFX_TOOLBARINFO_H_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
#include <afxtempl.h>		// MFC templates
// Toolbarinfo.h : header file
//
#ifdef TPMS_IMPL
   #define CLASS_DECL_TPMS   __declspec(dllexport)
#else
   #define CLASS_DECL_TPMS   __declspec(dllimport)
#endif

/////////////////////////////////////////////////////////////////////////////
// CToolbars dialog
class CLASS_DECL_TPMS CToolbarsInfo
{

public:
	CToolbarsInfo();
	CToolbarsInfo(LPCTSTR strName, BOOL checked, UINT toolID);
	void SetToolsInfo(LPCTSTR strName, BOOL checked, UINT toolID);
	
public:
	CString m_strName;
	BOOL m_checked;
	UINT m_toolID;

};

typedef	CArray<CToolbarsInfo, CToolbarsInfo&> tiArray;

#endif // !defined(AFX_TOOLBARINFO_H_)
