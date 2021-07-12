#pragma once
#include "CDMap.h"


// CProjectionSelectionDialog dialog

class CProjectionSelectionDialog : public CDialogEx
{
	DECLARE_DYNAMIC(CProjectionSelectionDialog)

public:
	CProjectionSelectionDialog(CWnd* pParent = nullptr);   // standard constructor
	virtual ~CProjectionSelectionDialog();

// Dialog Data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DLG_PROJECTION_SELECTION };
#endif
	/// <summary>
	/// Checks the necessary files and initializes app
	/// </summary>
private:
	bool Initialize();

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	CEdit m_editCoordSystem;
	CString m_strCoordSystem;
	CTreeCtrl m_treeProjectionCtrl;
	virtual BOOL OnInitDialog();
	virtual BOOL OnNotify(WPARAM wParam, LPARAM lParam, LRESULT* pResult);
	CDMap m_mapcs;
	CEdit m_editcs_ctrl;
};
