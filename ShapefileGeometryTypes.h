#pragma once


// CShapefileGeometryTypes dialog

class CShapefileGeometryTypes : public CDialogEx
{
	DECLARE_DYNAMIC(CShapefileGeometryTypes)

public:
	CShapefileGeometryTypes(CWnd* pParent = nullptr);   // standard constructor
	virtual ~CShapefileGeometryTypes();

// Dialog Data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DLG_SHAPEFILE_GEOM };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	CListBox m_listGeomTypes;
	virtual void OnOK();
	virtual void OnCancel();
	int m_ShapeType;
	CString m_strShapeType;
	virtual BOOL OnInitDialog();
	CWordArray m_ShapeTypes;
};
