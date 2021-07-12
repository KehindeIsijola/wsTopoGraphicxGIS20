#pragma once

using namespace _MapWinGIS;

// CAttributeDialog dialog

class CAttributeDialog : public CDialogEx
{
	DECLARE_DYNAMIC(CAttributeDialog)

public:
	CAttributeDialog(IShapefilePtr sf, long shapeIndex = 0, CWnd* pParent = NULL );   // standard constructor
	virtual ~CAttributeDialog();

// Dialog Data
	enum { IDD = IDD_ATTRIBUTES_DIALOG };
	CListCtrl	m_List;
    private: 
        IShapefilePtr _sf;
 //       IOgrLayerPtr layer;
        int _shapeIndex;

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnInitDialog();

	DECLARE_MESSAGE_MAP()
	void InsertItems();
	void SetCell(HWND hWnd1, CString value, int nRow, int nCol);
	CString GetItemText(HWND hWnd, int nItem, int nSubItem) const;
    void Populate();
   CString GetDefaultValue(_MapWinGIS::FieldType type);
   CString GetShortFieldType(_MapWinGIS::FieldType type);
    bool Save();

	int nItem, nSubItem;


	//}}AFX_DATA

// Implementation
protected:
	HICON m_hIcon;

	// Generated message map functions
	//{{AFX_MSG(CMultipleColumnsDlg)
//	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
//	afx_msg HCURSOR OnQueryDragIcon();
	afx_msg void OK();
	afx_msg void OnOK();
	afx_msg void OnExit();
	afx_msg void OnClickList(NMHDR* pNMHDR, LRESULT* pResult);
    afx_msg void OnBnClickedButton3();
    };
