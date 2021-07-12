#pragma once
#include <afxdialogex.h>
#include "resource.h"

#ifdef TPMS_IMPL
#define CLASS_DECL_TPMS __declspec(dllexport)
#else
#define CLASS_DECL_TPMS __declspec(dllimport)
#endif

class  CLASS_DECL_TPMS COneInput :	public CDialogEx
{
	DECLARE_DYNAMIC(COneInput)

public:
	COneInput(CWnd* pParent = NULL);   // standard constructor
	~COneInput();
	enum { IDD = IDD_DIALOG_1INPUT};

	DECLARE_MESSAGE_MAP()
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual BOOL OnInitDialog();
public:
	CEdit m_editOneInput;
	CStatic m_itemName;
	CString m_OneInput;
	afx_msg void OnChangeEdit1inp();
};

