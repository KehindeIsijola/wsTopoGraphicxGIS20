// filenewd.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CFileNewDialog dialog
// Get the best document template for the named file

//#include "afxcmn.h"
class CFileNewDialog : public CDialog
{
//protected:
public:
	CMultiDocTemplate*   m_pSelectedTemplate;

public:
// Dialog Data
	//{{AFX_DATA(CFileNewDialog)
	enum { IDD = IDD_FILENEWDIALOG };
	CListCtrl    m_listbox;
	int     m_nSel;
	//}}AFX_DATA

	CFileNewDialog(CWnd* pParent = NULL);
	~CFileNewDialog();
// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CFileNewDialog)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

protected:
	CImageList m_ImageList;
	void OnOK();
	//{{AFX_MSG(CFileNewDialog)
	virtual BOOL OnInitDialog();
	afx_msg void OnDblclkDatedialogList();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
public:
//	afx_msg void OnLvnHotTrackListDoctype(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnLvnColumnclickListDoctype(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnLvnItemActivateListDoctype(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnNMDblclkListDoctype(NMHDR *pNMHDR, LRESULT *pResult);
	void GetTemplate(void);
	afx_msg void OnNMClickListDoctype(NMHDR *pNMHDR, LRESULT *pResult);
};

