#pragma once
#include "msflexgrid.h"

#define IDC_BUTTON_CLOSEEXCEL           1200

// CExelDialog dialog

#ifdef TPMS_IMPL
   #define CLASS_DECL_TPMS __declspec(dllexport)
#else
   #define CLASS_DECL_TPMS __declspec(dllimport)
#endif

class  CLASS_DECL_TPMS CExelDialog : public CDialogEx
{
	DECLARE_DYNAMIC(CExelDialog)

public:
	CExelDialog(CWnd* pParent = NULL);   // standard constructor
	virtual ~CExelDialog();

// Dialog Data
	enum { IDD = IDD_EXCEL_DIALOG };
	int RunExcel(CMSFlexGrid* exTable, CWordArray selectedColumns, int travTable = 1);
	void QuitExcel();
protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual void PostNcDestroy();
	afx_msg void OnClickedCloseExcel();

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedButtonHelp();
};
