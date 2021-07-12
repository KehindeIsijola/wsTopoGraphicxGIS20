// CreateShapeFile.cpp : implementation file
//

#include "stdafx.h"
#include "TopoGraphicxGIS.h"
#include "CreateShapeFile.h"
#include "afxdialogex.h"
#include "LayerAttribFields.h"


// CreateShapeFile dialog

IMPLEMENT_DYNAMIC(CreateShapeFile, CDialogEx)

CreateShapeFile::CreateShapeFile(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_SHAPE_FILE, pParent)
	, m_strEditFilePath(_T(""))
	, m_strBrowsePath(_T(""))
	, m_strEditFileName(_T("myShapefile.shp"))
	, m_dXMax(0)
	, m_dXMin(0)
	, m_dYMax(0)
	, m_dYMin(0)
	, m_nShapeType(1)
	, m_thisExt(_T(".shp"))
{
	
}

CreateShapeFile::~CreateShapeFile()
{
}

void CreateShapeFile::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_EDIT_SHAPEFILE, m_editShapeFilePath);
	DDX_Text(pDX, IDC_EDIT_SHAPEFILE, m_strEditFileName);
	DDX_Control(pDX, IDC_MFCEDITBROWSE1, m_PathBrowseCtrl);
	DDX_Text(pDX, IDC_MFCEDITBROWSE1, m_strBrowsePath);
	DDX_Control(pDX, IDC_STATIC_FP, m_FullPath);
	DDX_Control(pDX, IDC_XMAX, m_edXMax);
	DDX_Control(pDX, IDC_XMIN, m_edXMin);
	DDX_Control(pDX, IDC_YMAX, m_edYMax);
	DDX_Control(pDX, IDC_YMIN, m_edYMin);
	DDX_Text(pDX, IDC_XMAX, m_dXMax);
	DDX_Text(pDX, IDC_XMIN, m_dXMin);
	DDX_Text(pDX, IDC_YMAX, m_dYMax);
	DDX_Text(pDX, IDC_YMIN, m_dYMin);
	DDX_Control(pDX, IDC_RAD_REGULAR, m_radRegularGeometriy);
	DDX_Control(pDX, IDC_RAD_Z, m_radGeometryZ);
	DDX_Control(pDX, IDC_RAD_M, m_radGeometryM);
	DDX_Control(pDX, IDC_CHK_POINT, m_chkPoint);
	DDX_Control(pDX, IDC_CHK_POLYLINE, m_chkPolyline);
	DDX_Control(pDX, IDC_CHK_POLYGON, m_chkPolygon);
	DDX_Control(pDX, IDC_CHK_MULTILINE, m_chkMultiline);
}


BEGIN_MESSAGE_MAP(CreateShapeFile, CDialogEx)
	ON_BN_CLICKED(AFX_IDC_BROWSE, &CreateShapeFile::OnBnClickedIdcBrowse)
	ON_EN_CHANGE(IDC_EDIT_SHAPEFILE, &CreateShapeFile::OnEnChangeEditShapefile)
	ON_BN_CLICKED(IDOK, &CreateShapeFile::OnBnClickedOk)
	ON_EN_CHANGE(IDC_MFCEDITBROWSE1, &CreateShapeFile::OnEnChangeMfceditbrowse1)
	ON_EN_UPDATE(IDC_MFCEDITBROWSE1, &CreateShapeFile::OnEnUpdateMfceditbrowse1)
	ON_EN_CHANGE(IDC_XMIN, &CreateShapeFile::OnEnChangeXmin)
	ON_EN_CHANGE(IDC_XMAX, &CreateShapeFile::OnEnChangeXmax)
	ON_EN_CHANGE(IDC_YMIN, &CreateShapeFile::OnEnChangeYmin)
	ON_EN_CHANGE(IDC_YMAX, &CreateShapeFile::OnEnChangeYmax)
	ON_EN_UPDATE(IDC_XMIN, &CreateShapeFile::OnEnUpdateXmin)
	ON_EN_UPDATE(IDC_XMAX, &CreateShapeFile::OnEnUpdateXmax)
	ON_EN_UPDATE(IDC_YMIN, &CreateShapeFile::OnEnUpdateYmin)
	ON_EN_UPDATE(IDC_YMAX, &CreateShapeFile::OnEnUpdateYmax)
	ON_WM_CHAR()
	ON_BN_CLICKED(IDC_CHK_POINT, &CreateShapeFile::OnBnClickedChkPoint)
	ON_BN_CLICKED(IDC_CHK_POLYLINE, &CreateShapeFile::OnBnClickedChkPolyline)
	ON_BN_CLICKED(IDC_CHK_POLYGON, &CreateShapeFile::OnBnClickedChkPolygon)
	ON_BN_CLICKED(IDC_CHK_MULTILINE, &CreateShapeFile::OnBnClickedChkMultiline)
	ON_BN_CLICKED(IDC_RAD_REGULAR, &CreateShapeFile::OnBnClickedRadRegular)
	ON_BN_CLICKED(IDC_RAD_Z, &CreateShapeFile::OnBnClickedRadZ)
	ON_BN_CLICKED(IDC_RAD_M, &CreateShapeFile::OnBnClickedRadM)
END_MESSAGE_MAP()


// CreateShapeFile message handlers


BOOL CreateShapeFile::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  Add extra initialization here
	m_chkPoint.SetCheck(1);
	m_radRegularGeometriy.SetCheck(1);
	m_PathBrowseCtrl.EnableFolderBrowseButton();
	m_editShapeFilePath.SetFocus();
	return FALSE;  // return TRUE unless you set the focus to a control
				  // EXCEPTION: OCX Property Pages should return FALSE
}


void CreateShapeFile::OnBnClickedIdcBrowse()
{

	// TODO: Add your control notification handler code here
}


void CreateShapeFile::OnEnChangeEditShapefile()
{
	UpdateData();
	if (!m_strBrowsePath.IsEmpty())
	{
		m_strEditFilePath = m_strBrowsePath + L"\\" + m_strEditFileName;
		m_FullPath.SetWindowText(m_strEditFilePath);

	}

	// TODO:  Add your control notification handler code here
}



void CreateShapeFile::OnBnClickedOk()
{
	if ( m_strEditFileName.IsEmpty() || m_strBrowsePath.IsEmpty() || (m_nShapeType == -1) )
	{
		return;
	}

	// file must have either .shp or .csv extension
	if (m_strEditFilePath.Right(4).CompareNoCase(m_thisExt) != 0 )
		return;

	CLayerAttribFields lfs;
	if (lfs.DoModal() == IDOK)
	{
		m_FieldTypes.Append(lfs.m_FieldTypes);
		m_FieldNames.Append(lfs.m_FieldNames);
		m_Precision.Append(lfs.m_Precision);
		m_FieldWidth.Append(lfs.m_FieldWidth);
		m_DefaultValues.Append(lfs.m_DefaultValues);

	}

		// TODO: Add your control notification handler code here
	CDialogEx::OnOK();
}


void CreateShapeFile::OnEnChangeMfceditbrowse1()
{
	UpdateData();
	if(!m_strEditFileName.IsEmpty())
	{
		m_strEditFilePath = m_strBrowsePath + L"\\" + m_strEditFileName;
		m_FullPath.SetWindowText(m_strEditFilePath);

	}

}

void CreateShapeFile::OnEnUpdateMfceditbrowse1()
{
	UpdateData();
	if (!m_strEditFileName.IsEmpty())
	{
		m_strEditFilePath = m_strBrowsePath + L"\\" + m_strEditFileName;
		m_FullPath.SetWindowText(m_strEditFilePath);

	}

// TODO:  Add your control notification handler code here
}


void CreateShapeFile::OnEnChangeXmin()
{
	UpdateData();
	// TODO:  If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialogEx::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.

	// TODO:  Add your control notification handler code here
}


void CreateShapeFile::OnEnChangeXmax()
{
	UpdateData();
	// TODO:  If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialogEx::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.

	// TODO:  Add your control notification handler code here
}


void CreateShapeFile::OnEnChangeYmin()
{
	UpdateData();
	// TODO:  If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialogEx::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.

	// TODO:  Add your control notification handler code here
}


void CreateShapeFile::OnEnChangeYmax()
{
	UpdateData();
	// TODO:  If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialogEx::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.

	// TODO:  Add your control notification handler code here
}


void CreateShapeFile::OnEnUpdateXmin()
{
	UpdateData();
	// TODO:  If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialogEx::OnInitDialog()
	// function to send the EM_SETEVENTMASK message to the control
	// with the ENM_UPDATE flag ORed into the lParam mask.

	// TODO:  Add your control notification handler code here
}


void CreateShapeFile::OnEnUpdateXmax()
{
	UpdateData();
	// TODO:  If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialogEx::OnInitDialog()
	// function to send the EM_SETEVENTMASK message to the control
	// with the ENM_UPDATE flag ORed into the lParam mask.

	// TODO:  Add your control notification handler code here
}


void CreateShapeFile::OnEnUpdateYmin()
{
	UpdateData();
	// TODO:  If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialogEx::OnInitDialog()
	// function to send the EM_SETEVENTMASK message to the control
	// with the ENM_UPDATE flag ORed into the lParam mask.

	// TODO:  Add your control notification handler code here
}


void CreateShapeFile::OnEnUpdateYmax()
{
	UpdateData();
	// TODO:  If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialogEx::OnInitDialog()
	// function to send the EM_SETEVENTMASK message to the control
	// with the ENM_UPDATE flag ORed into the lParam mask.

	// TODO:  Add your control notification handler code here
}


void CreateShapeFile::OnChar(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	/*
	if (GetFocus() == &m_edXMax | GetFocus() == &m_edYMax | GetFocus() == &m_edXMin | GetFocus() == &m_edYMin)
	{
		if (isalpha(nChar))
			return;
	}
	*/
	if ( (GetDlgCtrlID() == IDC_XMIN) | (GetDlgCtrlID() == IDC_YMIN) | (GetDlgCtrlID() == IDC_XMAX) | (GetDlgCtrlID() == IDC_YMAX))
	{
	if (isalpha(nChar))
		return;
    }

	// TODO: Add your message handler code here and/or call default

	CDialogEx::OnChar(nChar, nRepCnt, nFlags);
}


void CreateShapeFile::OnBnClickedChkPoint()
{
	// TODO: Add your control notification handler code here
	m_chkPolyline.SetCheck(!m_chkPoint.GetCheck());
	m_chkPolygon.SetCheck(!m_chkPoint.GetCheck());
	m_chkMultiline.SetCheck(!m_chkPoint.GetCheck());
	m_nShapeType = 1;
	if (m_radGeometryZ.GetCheck())
		m_nShapeType = +10;
	else if (m_radGeometryM.GetCheck())
		m_nShapeType = +20;
}


void CreateShapeFile::OnBnClickedChkPolyline()
{
	// TODO: Add your control notification handler code here
    m_chkPoint.SetCheck(!m_chkPolyline.GetCheck());
	m_chkPolygon.SetCheck(!m_chkPolyline.GetCheck());
	m_chkMultiline.SetCheck(!m_chkPolyline.GetCheck());
	m_nShapeType = 3;
	if (m_radGeometryZ.GetCheck())
		m_nShapeType = +10;
	else if (m_radGeometryM.GetCheck())
		m_nShapeType = +20;
}


void CreateShapeFile::OnBnClickedChkPolygon()
{
	// TODO: Add your control notification handler code here
	m_chkPoint.SetCheck(!m_chkPolygon.GetCheck());
	m_chkPolyline.SetCheck(!m_chkPolygon.GetCheck());
	m_chkMultiline.SetCheck(!m_chkPolygon.GetCheck());
	m_nShapeType = 5;
	if (m_radGeometryZ.GetCheck())
		m_nShapeType = +10;
	else if (m_radGeometryM.GetCheck())
		m_nShapeType = +20;
}


void CreateShapeFile::OnBnClickedChkMultiline()
{
	// TODO: Add your control notification handler code here
	m_chkPoint.SetCheck(!m_chkMultiline.GetCheck());
	m_chkPolyline.SetCheck(!m_chkMultiline.GetCheck());
	m_chkPolygon.SetCheck(!m_chkMultiline.GetCheck());

	m_nShapeType = 8;
	if (m_radGeometryZ.GetCheck())
		m_nShapeType = +10;
	else if (m_radGeometryM.GetCheck())
		m_nShapeType = +20;
}


void CreateShapeFile::OnBnClickedRadRegular()
{
	// TODO: Add your control notification handler code here
	if (m_chkPoint.GetCheck() == BST_CHECKED)
		m_nShapeType = 1;
	else if(m_chkPolyline.GetCheck() == BST_CHECKED)
		m_nShapeType = 3;
	else if(m_chkPolygon.GetCheck() == BST_CHECKED)
		m_nShapeType = 5;
	else if(m_chkMultiline.GetCheck() == BST_CHECKED)
		m_nShapeType = 8;

	if (m_radGeometryZ.GetCheck())
		m_nShapeType = +10;
	else if (m_radGeometryM.GetCheck())
		m_nShapeType = +20;
}


void CreateShapeFile::OnBnClickedRadZ()
{
	// TODO: Add your control notification handler code here
	if (m_chkPoint.GetCheck() == BST_CHECKED)
		m_nShapeType = 1;
	else if (m_chkPolyline.GetCheck() == BST_CHECKED)
		m_nShapeType = 3;
	else if (m_chkPolygon.GetCheck() == BST_CHECKED)
		m_nShapeType = 5;
	else if (m_chkMultiline.GetCheck() == BST_CHECKED)
		m_nShapeType = 8;

	if (m_radGeometryZ.GetCheck())
		m_nShapeType = +10;
	else if (m_radGeometryM.GetCheck())
		m_nShapeType = +20;
}


void CreateShapeFile::OnBnClickedRadM()
{
	// TODO: Add your control notification handler code here
	if (m_chkPoint.GetCheck() == BST_CHECKED)
		m_nShapeType = 1;
	else if (m_chkPolyline.GetCheck() == BST_CHECKED)
		m_nShapeType = 3;
	else if (m_chkPolygon.GetCheck() == BST_CHECKED)
		m_nShapeType = 5;
	else if (m_chkMultiline.GetCheck() == BST_CHECKED)
		m_nShapeType = 8;

	if (m_radGeometryZ.GetCheck())
		m_nShapeType = +10;
	else if (m_radGeometryM.GetCheck())
		m_nShapeType = +20;
}
