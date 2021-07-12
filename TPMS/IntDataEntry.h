#pragma once
#include "afxwin.h"
#include "resource.h"

#ifdef TPMS_IMPL
   #define CLASS_DECL_TPMS __declspec(dllexport)
#else
   #define CLASS_DECL_TPMS __declspec(dllimport)
#endif


// CIndDataEntry dialog

class  CLASS_DECL_TPMS CIntDataEntry : public CDialog
{
	DECLARE_DYNAMIC(CIntDataEntry)

public:
	CIntDataEntry(CWnd* pParent = NULL);   // standard constructor
	virtual ~CIntDataEntry();

// Dialog Data
	enum { IDD = IDD_DLG_INTINP };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	CEdit intDataCtrl;
	int m_intData;
	CStatic m_DataHeader;
};
