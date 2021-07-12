#include "stdafx.h"
#include "Resource.h"
#include "..\TopoGraphicxGIS.h"
#include "Dms.h"
#include "tpms.h"
#include "CTriangleSolution.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CIntersection dialog


CTriangleSolution::CTriangleSolution(CWnd* pParent /*=NULL*/)
	: CDialogEx(CTriangleSolution::IDD, pParent)
	, m_SideA(0)
	, m_SideB(0)
	, m_SideC(0)
	, m_AngleA(_T(""))
	, m_AngleB(_T(""))
	, m_AngleC(_T(""))
	, m_DrawCanvas(CMyStatic::Triangle)
{
	//{{AFX_DATA_INIT(CSatStation)
	//}}AFX_DATA_INIT
}


void CTriangleSolution::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CSatStation)
	//DDX_Control(pDX, IDC_STATIC_A, m_StaACtrl);
	//}}AFX_DATA_MAP
	DDX_Control(pDX, IDC_EDIT_ANGLEA, m_editAngleA);
	DDX_Control(pDX, IDC_EDIT_ANGLEB, m_editAngleB);
	DDX_Control(pDX, IDC_EDIT_ANGLEC, m_editAngleC);
	DDX_Control(pDX, IDC_EDIT_SIDEA, m_editSideA);
	DDX_Control(pDX, IDC_EDIT_SIDEB, m_editSideB);
	DDX_Control(pDX, IDC_EDIT_SIDEC, m_editSideC);
	DDX_Text(pDX, IDC_EDIT_SIDEA, m_SideA);
	DDX_Text(pDX, IDC_EDIT_SIDEB, m_SideB);
	DDX_Text(pDX, IDC_EDIT_SIDEC, m_SideC);
	DDX_Text(pDX, IDC_EDIT_ANGLEA, m_AngleA);
	DDX_Text(pDX, IDC_EDIT_ANGLEB, m_AngleB);
	DDX_Text(pDX, IDC_EDIT_ANGLEC, m_AngleC);
	DDX_Control(pDX, IDC_RADIO_DMS, m_RadioDms);
	DDX_Control(pDX, IDC_RADIO_DEGREES, m_RadioDegrees);
	DDX_Control(pDX, IDC_RADIO_RADIAN, m_RadioRadian);
	DDX_Control(pDX, IDC_RADIO_GRAD, m_RadioGrad);
	DDX_Control(pDX, IDC_STATIC_2Sols, m_StcSoluCtrl);
	DDX_Control(pDX, IDC_CHK_SOL1, m_Solution1);
	DDX_Control(pDX, IDC_CHK_SOL2, m_Solution2);
	DDX_Control(pDX, IDC_STATIC_3ASOLN, m_DrawCanvas);
}


BEGIN_MESSAGE_MAP(CTriangleSolution, CDialogEx)
	//{{AFX_MSG_MAP(CTriangleSolution)
	//}}AFX_MSG_MAP
	ON_EN_CHANGE(IDC_EDIT_SIDEA, &CTriangleSolution::OnChangeEditSidea)
	ON_EN_CHANGE(IDC_EDIT_SIDEB, &CTriangleSolution::OnChangeEditSideb)
	ON_EN_CHANGE(IDC_EDIT_SIDEC, &CTriangleSolution::OnChangeEditSidec)
	ON_EN_CHANGE(IDC_EDIT_ANGLEA, &CTriangleSolution::OnChangeEditAnglea)
	ON_EN_CHANGE(IDC_EDIT_ANGLEB, &CTriangleSolution::OnEnChangeEditAngleb)
	ON_EN_CHANGE(IDC_EDIT_ANGLEC, &CTriangleSolution::OnEnChangeEditAnglec)
	ON_BN_CLICKED(IDOK, &CTriangleSolution::OnBnClickedOk)
	ON_BN_CLICKED(IDC_BTN_HELP, &CTriangleSolution::OnBnClickedBtnHelp)
	ON_BN_CLICKED(IDC_CHK_SOL1, &CTriangleSolution::OnBnClickedChkSol1)
	ON_BN_CLICKED(IDC_CHK_SOL2, &CTriangleSolution::OnBnClickedChkSol2)
	ON_WM_PAINT()
END_MESSAGE_MAP()

BOOL CTriangleSolution::OnInitDialog()
{
	
	CDialogEx::OnInitDialog();
	m_RadioDms.SetCheck(true);

	m_DrawCanvas.Invalidate();
	// TODO: Add extra initialization here
	return TRUE;  // return TRUE unless you set the focus to a control
				  // EXCEPTION: OCX Property Pages should return FALSE
}

/////////////////////////////////////////////////////////////////////////////
// CTriangleSolution message handlers
void CTriangleSolution::OnChangeEditSidea()
{
	UpdateData();
	CString a;
	m_editSideA.GetWindowTextW(a);
	m_SideA = s2d(a);
	SufficientCondition();
	m_StcSoluCtrl.SetWindowText(m_SideA <= m_SideB ? _T("One Solution Available") : _T("Two Solution Available"));
	if (m_SideA <= m_SideB)
	{
		m_Solution1.SetCheck(true);
		m_Solution2.SetCheck(false);
	}
	else
	{
		m_Solution2.SetCheck(true);
		m_Solution1.SetCheck(false);

	}
}


void CTriangleSolution::OnChangeEditSideb()
{
	UpdateData();
	CString b;
	m_editSideB.GetWindowTextW(b);
	m_SideB = s2d(b);
	SufficientCondition();
}


void CTriangleSolution::OnChangeEditSidec()
{
	UpdateData();
	CString c;
	m_editSideC.GetWindowTextW(c);
	m_SideC = s2d(c);
	SufficientCondition();

	// TODO:  Add your control notification handler code here
}


void CTriangleSolution::OnChangeEditAnglea()
{
	UpdateData();
	if (m_AngleA.IsEmpty())
		return;
	if (m_RadioDms.GetCheck() == BST_CHECKED)
	{
		CDms dms(m_AngleA);
		m_dAngleA = dms.radian;
	}
	else if (m_RadioDegrees.GetCheck() == BST_CHECKED)
	{
		m_dAngleA = s2d(m_AngleA) * (PI / 180.0);
	}
	else if (m_RadioRadian.GetCheck() == BST_CHECKED)
	{
		m_dAngleA = s2d(m_AngleA);
	}
	else if (m_RadioGrad.GetCheck() == BST_CHECKED)
	{
		m_dAngleA = s2d(m_AngleA) * (PI / 200.0);
	}
	SufficientCondition();
}

void CTriangleSolution::OnEnChangeEditAngleb()
{
	UpdateData();
	if (m_AngleB.IsEmpty())
		return;
	if (m_RadioDms.GetCheck() == BST_CHECKED)
	{
		CDms dms(m_AngleB);
		m_dAngleB = dms.radian;
	}
	else if (m_RadioDegrees.GetCheck() == BST_CHECKED)
	{
		m_dAngleB = s2d(m_AngleB) * (PI / 180.0);
	}
	else if (m_RadioRadian.GetCheck() == BST_CHECKED)
	{
		m_dAngleB = s2d(m_AngleB);
	}
	else if (m_RadioGrad.GetCheck() == BST_CHECKED)
	{
		m_dAngleB = s2d(m_AngleB) * (PI / 200.0);
	}
	SufficientCondition();
}

void CTriangleSolution::OnEnChangeEditAnglec()
{
	UpdateData();
	if (m_AngleC.IsEmpty())
		return;
	if (m_RadioDms.GetCheck() == BST_CHECKED)
	{
		CDms dms(m_AngleC);
		m_dAngleC = dms.radian;
	}
	else if (m_RadioDegrees.GetCheck() == BST_CHECKED)
	{
		m_dAngleC = s2d(m_AngleC) * (PI / 180.0);
	}
	else if (m_RadioRadian.GetCheck() == BST_CHECKED)
	{
		m_dAngleC = s2d(m_AngleC);
	}
	else if (m_RadioGrad.GetCheck() == BST_CHECKED)
	{
		m_dAngleC = s2d(m_AngleC) * (PI / 200.0);
	}
	SufficientCondition();
}

void CTriangleSolution::SufficientCondition()
{
	CString a, b, c;
	m_editSideA.GetWindowTextW(a);
	m_editSideC.GetWindowTextW(b);
	m_editSideC.GetWindowTextW(c);

	if (!a.IsEmpty() && !b.IsEmpty() && !c.IsEmpty())
	{
		//m_abc = true;
		// Given sides a, b, c get angles A, B, C
		TriangleSolutionabc(m_SideA, m_SideB, m_SideC, m_dAngleA, m_dAngleB, m_dAngleC);
	}
	else if (!m_AngleA.IsEmpty() && !b.IsEmpty() && !m_AngleC.IsEmpty())
	{
		//m_AbC = true;
		// Given sides b and angles A, C get sides a, c angle B
		TriangleSolutionAbC(m_SideA, m_SideB, m_SideC, m_dAngleA, m_dAngleB, m_dAngleC);
	}
	else if (!b.IsEmpty() && !m_AngleA.IsEmpty() && !m_AngleB.IsEmpty())
	{
		//m_bAB = true;
		// Given sides b and angles A, B get sides a, c angle C
		TriangleSolutionbAB(m_SideA, m_SideB, m_SideC, m_dAngleA, m_dAngleB, m_dAngleC);
	}
	else if (!b.IsEmpty() && !m_AngleA.IsEmpty() && !c.IsEmpty())
	{
		//m_bAc = true;
		// Given sides b, c and angle A get side a, angles B, C
		TriangleSolutionbAc(m_SideA, m_SideB, m_SideC, m_dAngleA, m_dAngleB, m_dAngleC);
	}
	else if (!b.IsEmpty() && !c.IsEmpty() && !m_AngleB.IsEmpty())
	{
		//m_bcB = true;
		// Given sides b, c and angle B get side a, angles A, C
		TriangleSolutionbcB(m_SideA, m_SideB, m_SideC, m_dAngleA, m_dAngleB, m_dAngleC);
	}
}

/*
                     A
                     *
                   *   *
                 *       *c
             b *           *
             *               *
           *         a         *
        C * * * * * * * * * * * *B
*/

void CTriangleSolution::TriangleSolutionabc(double &a, double &b, double &c, double &A, double &B, double &C)
{
	double P = (a + b + c) / 2.0;
	C = 2.0 * acos(sqrt(P * (P - c) / (a * c)));
	B = 2.0 * acos(sqrt(P * (P - b) / c * a));
	A = acos(-cos(B + C));

}
void CTriangleSolution::TriangleSolutionAbC(double &a, double &b, double &c, double &A, double &B, double &C)
{
	B = acos(-cos(C + A));
	c = b * sin(C) / sin(B);
	a = b * cos(C) + c * cos(B);

}
void CTriangleSolution::TriangleSolutionbAB(double &a, double &b, double &c, double &A, double &B, double &C)
{
	C = acos(-cos(A + B));
	c = b * sin(C) / sin(B);
	a = b * cos(C) + c * cos(B);

}
void CTriangleSolution::TriangleSolutionbAc(double &a, double &b, double &c, double &A, double &B, double &C)
{
	a = (pow(b, 2.0) + pow(c, 2.0) - 2.0 * b * c * cos(A));
	double P = (a + b + c) / 2.0;
	C = 2.0 * acos(sqrt(P * (P - c) / (a * c)));
	B = 2.0 * acos(sqrt(P * (P - b) / c * a));

}
void CTriangleSolution::TriangleSolutionbcB(double &a, double &b, double &c, double &A, double &B, double &C)
{
	if (b > c)
	{
		C = asin(c * sin(B) / b);
		A = acos(-cos(B + C));
		a = b * cos(C) + c * cos(B);
		double D3 = C;
		double D4 = B;
	}

}
void CTriangleSolution::OnBnClickedRadioGrad()
{
	// TODO: Add your control notification handler code here
}


void CTriangleSolution::OnBnClickedOk()
{
	
	m_Point.Append(_T("a:"));
	m_Point.Append(d2s(m_SideA));
	m_Point.Append(_T("b:"));
	m_Point.Append(d2s(m_SideB));
	m_Point.Append(_T("c:"));
	m_Point.Append(d2s(m_SideC));
/*
	if (m_RadioDms.GetCheck() == BST_CHECKED)
	{
		CDms dms(m_AngleA);
		m_dAngleA = dms.radian;
	}
	else if (m_RadioDegrees.GetCheck() == BST_CHECKED)
	{
		m_dAngleA = s2d(m_AngleA) * (PI / 180.0);
	}
	else if (m_RadioRadian.GetCheck() == BST_CHECKED)
	{
		m_dAngleA = s2d(m_AngleA);
	}
	else if (m_RadioGrad.GetCheck() == BST_CHECKED)
	{
		m_dAngleA = s2d(m_AngleA) * (PI / 200.0);
	}
*/
	CDms dms(m_AngleA);
	m_Point.Append(_T("A:"));
	m_Point.Append(d2s(dms.degrees));
	dms.rtodms(m_dAngleB);
	m_Point.Append(_T("B:"));
	m_Point.Append(d2s(dms.degrees));
	dms.rtodms(m_dAngleC);
	m_Point.Append(_T("C:"));
	m_Point.Append(d2s(dms.degrees));
	// TODO: Add your control notification handler code here
	CDialogEx::OnOK();
}


void CTriangleSolution::OnBnClickedBtnHelp()
{
	try
	{
		CString s = ((CTopoGraphicxGISApp*)AfxGetApp())->m_helpPath;
		s.Append(_T("::/hid_tools_3Angle.htm"));
		::HtmlHelp(NULL, s, HH_DISPLAY_TOPIC, 0);
	}
	catch (CException &e)
	{
		MessageBox(L"Help not available for topic");
		return;
	}
}


void CTriangleSolution::OnBnClickedChkSol1()
{
	m_StcSoluCtrl.SetWindowText(_T("One Solution Available"));
}


void CTriangleSolution::OnBnClickedChkSol2()
{
	m_StcSoluCtrl.SetWindowText(_T("Two Solution Available"));
}

void CTriangleSolution::OnPaint() 
{

	CPaintDC dc(this); // device context for painting
	// Do not call CDialog::OnPaint() for painting messages
}

void CTriangleSolution::UpdateCanvas()
{
	/*
						 A
						 *
					   *   *
					 *       *c
				 b *           *
				 *               *
			   *         a         *
			B * * * * * * * * * * * *C
	
	m_SideA (a)
    m_SideB(b)
    m_SideC(c)
	Assume a value for point c = 0.0
*/
	double aA = sqrt(pow( m_SideB, 2.0) - pow(0.5 * m_SideA, 2.0));
	CPoint3d p3d;
	p3d.xx = 0.5 * m_SideA;// point A(x,y)
	p3d.yy = aA;
	m_DrawCanvas.SetData(0, p3d);
	p3d.xx = 0.0;// point B
	p3d.yy = 0.0;
	m_DrawCanvas.SetData(1, p3d);
	p3d.xx = m_SideA;// point C
	p3d.yy = 0.0;
	m_DrawCanvas.SetData(2, p3d);
	p3d.xx = 0.5 * m_SideA;// point A(x,y)
	p3d.yy = aA;
	m_DrawCanvas.SetData(3, p3d);
	p3d.xx = 0;// complement A
	p3d.yy = 0;
	m_DrawCanvas.SetData(4, p3d);
	m_DrawCanvas.Invalidate();

}
