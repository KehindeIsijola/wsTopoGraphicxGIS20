#pragma once


// CreateShapeFile dialog

class CreateShapeFile : public CDialogEx
{
	DECLARE_DYNAMIC(CreateShapeFile)

public:
	CreateShapeFile(CWnd* pParent = nullptr);   // standard constructor
	virtual ~CreateShapeFile();

// Dialog Data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_SHAPE_FILE };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
	CEdit m_editShapeFilePath;
	CMFCEditBrowseCtrl m_PathBrowseCtrl;
	CString m_strBrowsePath;
public:
	CString m_strShapeType;
	CString m_strEditFilePath;
	CString m_strEditFileName;
	int m_nShapeType;
	CStringArray m_FieldTypes;
	CStringArray m_FieldNames;
	CStringArray m_DefaultValues;
	CWordArray m_Precision;
	CWordArray m_FieldWidth;
	CString m_thisExt;
	virtual BOOL OnInitDialog();
	afx_msg void OnBnClickedIdcBrowse();
	afx_msg void OnEnChangeEditShapefile();
	afx_msg void OnBnClickedOk();
	afx_msg void OnEnChangeMfceditbrowse1();
	afx_msg void OnEnUpdateMfceditbrowse1();
	CStatic m_FullPath;
	CEdit m_edXMax;
	CEdit m_edXMin;
	CEdit m_edYMax;
	CEdit m_edYMin;
	double m_dXMax;
	double m_dXMin;
	double m_dYMax;
	double m_dYMin;
	afx_msg void OnEnChangeXmin();
	afx_msg void OnEnChangeXmax();
	afx_msg void OnEnChangeYmin();
	afx_msg void OnEnChangeYmax();
	afx_msg void OnEnUpdateXmin();
	afx_msg void OnEnUpdateXmax();
	afx_msg void OnEnUpdateYmin();
	afx_msg void OnEnUpdateYmax();
	afx_msg void OnChar(UINT nChar, UINT nRepCnt, UINT nFlags);
	CButton m_radRegularGeometriy;
	CButton m_radGeometryZ;
	CButton m_radGeometryM;
	CButton m_chkPoint;
	CButton m_chkPolyline;
	CButton m_chkPolygon;
	CButton m_chkMultiline;
	afx_msg void OnBnClickedChkPoint();
	afx_msg void OnBnClickedChkPolyline();
	afx_msg void OnBnClickedChkPolygon();
	afx_msg void OnBnClickedChkMultiline();
	afx_msg void OnBnClickedRadRegular();
	afx_msg void OnBnClickedRadZ();
	afx_msg void OnBnClickedRadM();
};
