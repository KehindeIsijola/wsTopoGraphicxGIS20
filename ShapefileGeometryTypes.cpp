// CShapefileGeometryTypes.cpp : implementation file
//

#include "stdafx.h"
#include "TopoGraphicxGIS.h"
#include "ShapefileGeometryTypes.h"
#include "afxdialogex.h"


// CShapefileGeometryTypes dialog

IMPLEMENT_DYNAMIC(CShapefileGeometryTypes, CDialogEx)

CShapefileGeometryTypes::CShapefileGeometryTypes(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_DLG_SHAPEFILE_GEOM, pParent)
{

	m_ShapeType = 0;
	m_strShapeType = _T("");
}

CShapefileGeometryTypes::~CShapefileGeometryTypes()
{
}

void CShapefileGeometryTypes::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LIST_GEOMETRY_TYPES, m_listGeomTypes);
}


BEGIN_MESSAGE_MAP(CShapefileGeometryTypes, CDialogEx)
END_MESSAGE_MAP()


// CShapefileGeometryTypes message handlers


void CShapefileGeometryTypes::OnOK()
{
	// TODO: Add your specialized code here and/or call the base class
	m_ShapeType = m_ShapeTypes.ElementAt(m_listGeomTypes.GetCurSel());
    m_listGeomTypes.GetText(m_listGeomTypes.GetCurSel(), m_strShapeType);

	CDialogEx::OnOK();
}


void CShapefileGeometryTypes::OnCancel()
{
	// TODO: Add your specialized code here and/or call the base class

	CDialogEx::OnCancel();
}


BOOL CShapefileGeometryTypes::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	m_listGeomTypes.AddString(_T("SHP_NULLSHAPE"));
	m_listGeomTypes.AddString(_T("SHP_POINT"));
	m_listGeomTypes.AddString(_T("SHP_POLYLINE"));
	m_listGeomTypes.AddString(_T("SHP_POLYGON"));
	m_listGeomTypes.AddString(_T("SHP_MULTIPOINT"));
	m_listGeomTypes.AddString(_T("SHP_POINTZ"));
	m_listGeomTypes.AddString(_T("SHP_POLYLINEZ"));
	m_listGeomTypes.AddString(_T("SHP_POLYGONZ"));
	m_listGeomTypes.AddString(_T("SHP_POINTM"));
	m_listGeomTypes.AddString(_T("SHP_POLYLINEM"));
	m_listGeomTypes.AddString(_T("SHP_POLYGONM"));
	m_listGeomTypes.AddString(_T("SHP_MULTIPOINTM"));
	m_listGeomTypes.AddString(_T("SHP_MULTIPATCH"));

	m_ShapeTypes.Add(0);
	m_ShapeTypes.Add(1);
	m_ShapeTypes.Add(3);
	m_ShapeTypes.Add(5);
	m_ShapeTypes.Add(8);
	m_ShapeTypes.Add(11);
	m_ShapeTypes.Add(13);
	m_ShapeTypes.Add(18);
	m_ShapeTypes.Add(21);
	m_ShapeTypes.Add(23);
	m_ShapeTypes.Add(25);
	m_ShapeTypes.Add(28);
	m_ShapeTypes.Add(31);

	// TODO:  Add extra initialization here

	return TRUE;  // return TRUE unless you set the focus to a control
				  // EXCEPTION: OCX Property Pages should return FALSE
}
