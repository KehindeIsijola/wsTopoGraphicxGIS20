#include "stdafx.h"
#include "Resource.h"
#include "..\TopoGraphicxGIS.h"
#include "CIntersection.h"
#include "CTriangleSolution.h"
#include "Dms.h"
#include "Geometry.h"
#include "tpms.h"
#include <cmath>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CIntersection dialog


CIntersection::CIntersection(CWnd* pParent /*=NULL*/)
	: CDialogEx(CIntersection::IDD, pParent)
	, m_Ae(_T(""))
	, m_An(_T(""))
	, m_Be(_T(""))
	, m_Bn(_T(""))
	, m_Ue(_T(""))
	, m_Un(_T(""))
	, m_Ue2(_T(""))
	, m_Un2(_T(""))
	, m_BAtoU(_T(""))
	, m_BBtoU(_T(""))
	, m_DAtoU(_T(""))
	, m_DBtoU(_T(""))
	, m_AngleA(_T(""))
	, m_AngleB(_T(""))
	, nIntersectionMethod(0)
	, m_AngularUnit(0)
	, m_DriCanvas(CMyStatic::Intersection)
{
	m_Point = _T("");
	m_Point2 = _T("");
}


void CIntersection::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CSatStation)
	//DDX_Control(pDX, IDC_STATIC_A, m_StaACtrl);
	//}}AFX_DATA_MAP
	DDX_Control(pDX, IDC_EDIT_AE, m_AeCtrl);
	DDX_Text(pDX, IDC_EDIT_AE, m_Ae);
	DDX_Control(pDX, IDC_EDIT_AN, m_AnCtrl);
	DDX_Text(pDX, IDC_EDIT_AN, m_An);
	DDX_Control(pDX, IDC_EDIT_BE, m_BeCtrl);
	DDX_Text(pDX, IDC_EDIT_BE, m_Be);
	DDX_Control(pDX, IDC_EDIT_BN, m_BnCtrl);
	DDX_Text(pDX, IDC_EDIT_BN, m_Bn);
	DDX_Control(pDX, IDC_EDIT_UE, m_UeCtrl);
	DDX_Text(pDX, IDC_EDIT_UE, m_Ue);
	DDX_Control(pDX, IDC_EDIT_UN, m_UnCtrl);
	DDX_Text(pDX, IDC_EDIT_UN, m_Un);
	DDX_Control(pDX, IDC_EDIT_UE2, m_Ue2Ctrl);
	DDX_Text(pDX, IDC_EDIT_UE2, m_Ue2);
	DDX_Control(pDX, IDC_EDIT_UN2, m_Un2Ctrl);
	DDX_Text(pDX, IDC_EDIT_UN2, m_Un2);
	DDX_Control(pDX, IDC_EDIT_BATOU, m_BAtoUCtrl);
	DDX_Text(pDX, IDC_EDIT_BATOU, m_BAtoU);
	DDX_Control(pDX, IDC_EDIT_BBTOU, m_BBtoUCtrl);
	DDX_Text(pDX, IDC_EDIT_BBTOU, m_BBtoU);
	DDX_Control(pDX, IDC_EDIT_DATOU, m_DAtoUCtrl);
	DDX_Text(pDX, IDC_EDIT_DATOU, m_DAtoU);
	DDX_Control(pDX, IDC_EDIT_DBTOU, m_DBtoUCtrl);
	DDX_Text(pDX, IDC_EDIT_DBTOU, m_DBtoU);
	DDX_Control(pDX, IDC_EDIT_ANGLEATA, m_AngleACtrl);
	DDX_Text(pDX, IDC_EDIT_ANGLEATA, m_AngleA);
	DDX_Control(pDX, IDC_EDIT_ANGLEATB, m_AngleBCtrl);
	DDX_Text(pDX, IDC_EDIT_ANGLEATB, m_AngleB);
	DDX_Control(pDX, IDC_CHECK_DD, m_CheckDD);
	DDX_Control(pDX, IDC_CHECK_BB, m_CheckBB);
	DDX_Control(pDX, IDC_CHECK_BD, m_CheckBD);
	DDX_Control(pDX, IDC_CHECK_BA, m_CheckBA);
	DDX_Control(pDX, IDC_CHECK_AA, m_CheckAA);
	DDX_Control(pDX, IDC_CHECK_DMS, m_CheckDms);
	DDX_Control(pDX, IDC_CHECK_GRAD, m_CheckGrad);
	DDX_Control(pDX, IDC_CHECK_RADIAN, m_CheckRadian);
	DDX_Control(pDX, IDC_CHECK_DEGREES, m_CheckDegrees);
	DDX_Control(pDX, IDC_STATIC_DRI, m_DriCanvas);
}


BEGIN_MESSAGE_MAP(CIntersection, CDialogEx)
	//{{AFX_MSG_MAP(CIntersection)
	//}}AFX_MSG_MAP
	ON_EN_CHANGE(IDC_EDIT_ANGLEATB, &CIntersection::OnEnChangeEditAngleatb)
	ON_EN_CHANGE(IDC_EDIT_BBTOU, &CIntersection::OnEnChangeEditBbtou)
	ON_EN_CHANGE(IDC_EDIT_DBTOU, &CIntersection::OnEnChangeEditDbtou)
	ON_EN_CHANGE(IDC_EDIT_BE, &CIntersection::OnEnChangeEditBe)
	ON_EN_CHANGE(IDC_EDIT_BN, &CIntersection::OnEnChangeEditBn)
	ON_EN_CHANGE(IDC_EDIT_ANGLEATA, &CIntersection::OnEnChangeEditAngleata)
	ON_EN_CHANGE(IDC_EDIT_BATOU, &CIntersection::OnEnChangeEditBatou)
	ON_EN_CHANGE(IDC_EDIT_DATOU, &CIntersection::OnEnChangeEditDatou)
	ON_EN_CHANGE(IDC_EDIT_AE, &CIntersection::OnEnChangeEditAe)
	ON_EN_CHANGE(IDC_EDIT_AN, &CIntersection::OnEnChangeEditAn)
	ON_BN_CLICKED(IDC_CHECK_DD, &CIntersection::OnBnClickedCheckDd)
	ON_BN_CLICKED(IDC_CHECK_BB, &CIntersection::OnBnClickedCheckBb)
	ON_BN_CLICKED(IDC_CHECK_BA, &CIntersection::OnBnClickedCheckBa)
	ON_BN_CLICKED(IDC_CHECK_AA, &CIntersection::OnBnClickedCheckAa)
	ON_BN_CLICKED(IDC_CHECK_BD, &CIntersection::OnBnClickedCheckBd)
	ON_BN_CLICKED(IDC_CHECK_DMS, &CIntersection::OnBnClickedCheckDms)
	ON_BN_CLICKED(IDC_CHECK_DEGREES, &CIntersection::OnBnClickedCheckDegrees)
	ON_BN_CLICKED(IDC_CHECK_RADIAN, &CIntersection::OnBnClickedCheckRadian)
	ON_BN_CLICKED(IDC_CHECK_GRAD, &CIntersection::OnBnClickedCheckGrad)
	ON_BN_CLICKED(IDOK, &CIntersection::OnBnClickedOk)
	ON_BN_CLICKED(IDC_BTN_HELP, &CIntersection::OnBnClickedBtnHelp)
	ON_WM_PAINT()
END_MESSAGE_MAP()

BOOL CIntersection::OnInitDialog()
{

	CDialogEx::OnInitDialog();
	// TODO: Add extra initialization here
	m_CheckDms.SetCheck(true);
	m_CheckDD.SetCheck(true);
	m_DriCanvas.Invalidate();

//	m_bCtrl.SetFocus();
	return TRUE;  // return TRUE unless you set the focus to a control
				  // EXCEPTION: OCX Property Pages should return FALSE
}

/////////////////////////////////////////////////////////////////////////////
// CIntersection message handlers


void CIntersection::OnEnChangeEditAngleatb()
{
	UpdateData();
	if (m_AngleB.IsEmpty())
		return;
	if (m_CheckDms.GetCheck() == BST_CHECKED)
	{
	    CDms dms(m_AngleB);
	    m_AngleAtB = dms.radian;
	}
	else if (m_CheckDegrees.GetCheck() == BST_CHECKED)
	{
		m_AngleAtB = s2d(m_AngleB) * (PI / 180.0);
	}
	else if (m_CheckRadian.GetCheck() == BST_CHECKED)
	{
		m_AngleAtB = s2d(m_AngleB);
	}
	else if (m_CheckGrad.GetCheck() == BST_CHECKED)
	{
		m_AngleAtB = s2d(m_AngleB) * (PI / 200.0);
	}

	// TODO:  Add your control notification handler code here
}

void CIntersection::OnEnChangeEditAngleata()
{

	UpdateData();
	if (m_AngleA.IsEmpty())
		return;
	if (m_CheckDms.GetCheck() == BST_CHECKED)
	{
		CDms dms(m_AngleA);
		m_AngleAtA = dms.radian;
	}
	else if (m_CheckDegrees.GetCheck() == BST_CHECKED)
	{
		m_AngleAtA = s2d(m_AngleA) * (PI / 180.0);
	}
	else if (m_CheckRadian.GetCheck() == BST_CHECKED)
	{
		m_AngleAtA = s2d(m_AngleA);
	}
	else if (m_CheckGrad.GetCheck() == BST_CHECKED)
	{
		m_AngleAtA = s2d(m_AngleA) * (PI / 200.0);
	}
}

void CIntersection::OnEnChangeEditBbtou()
{
	UpdateData();
	if (m_BBtoU.IsEmpty())
		return;
	if (m_CheckDms.GetCheck() == BST_CHECKED)
	{
		CDms dms(m_BBtoU);
		m_BearingBtoU = dms.radian;
	}
	else if (m_CheckDegrees.GetCheck() == BST_CHECKED)
	{
		m_BearingBtoU = s2d(m_BBtoU) * (PI / 180.0);
	}
	else if (m_CheckRadian.GetCheck() == BST_CHECKED)
	{
		m_BearingBtoU = s2d(m_BBtoU);
	}
	else if (m_CheckGrad.GetCheck() == BST_CHECKED)
	{
		m_BearingBtoU = s2d(m_BBtoU) * (PI / 200.0);
	}

	// TODO:  Add your control notification handler code here
}

void CIntersection::OnEnChangeEditBatou()
{
	UpdateData();
	if (m_BAtoU.IsEmpty())
		return;
	if (m_CheckDms.GetCheck() == BST_CHECKED)
	{
		CDms dms(m_BAtoU);
		m_BearingAtoU = dms.radian;
	}
	else if (m_CheckDegrees.GetCheck() == BST_CHECKED)
	{
		m_BearingAtoU = s2d(m_BAtoU) * (PI / 180.0);
	}
	else if (m_CheckRadian.GetCheck() == BST_CHECKED)
	{
		m_BearingAtoU = s2d(m_BAtoU);
	}
	else if (m_CheckGrad.GetCheck() == BST_CHECKED)
	{
		m_BearingAtoU = s2d(m_BAtoU) * (PI / 200.0);
	}
}

void CIntersection::OnEnChangeEditDbtou()
{

	UpdateData();
	if (m_DBtoU.IsEmpty())
		return;
	m_DistanceBtoU = s2d(m_DBtoU);
}

void CIntersection::OnEnChangeEditDatou()
{

	UpdateData();
		if(m_DAtoU.IsEmpty())
			return;
	m_DistanceAtoU = s2d(m_DAtoU);
}


void CIntersection::OnEnChangeEditBe()
{

	// TODO:  Add your control notification handler code here
}


void CIntersection::OnEnChangeEditBn()
{

	// TODO:  Add your control notification handler code here
}


void CIntersection::OnEnChangeEditAe()
{

	// TODO:  Add your control notification handler code here
}

void CIntersection::OnEnChangeEditAn()
{

	// TODO:  Add your control notification handler code here
}


void CIntersection::ActivateBoxes()
{


	if (m_CheckDD.GetCheck() == BST_CHECKED)
	{
		m_DAtoUCtrl.EnableWindow();
	    m_DBtoUCtrl.EnableWindow();
		m_BAtoUCtrl.EnableWindow(false);
		m_BBtoUCtrl.EnableWindow(false);
		m_CheckAA.SetCheck(false);
		m_CheckBB.SetCheck(false);
		m_CheckBD.SetCheck(false);
		m_CheckBA.SetCheck(false);
	}
	else if(m_CheckBB.GetCheck() == BST_CHECKED)
	{
		m_BAtoUCtrl.EnableWindow();
		m_BBtoUCtrl.EnableWindow();
		m_DAtoUCtrl.EnableWindow(false);
		m_DBtoUCtrl.EnableWindow(false);
		m_CheckAA.SetCheck(false);
		m_CheckDD.SetCheck(false);
		m_CheckBD.SetCheck(false);
		m_CheckBA.SetCheck(false);
	}
	else if(m_CheckBD.GetCheck() == BST_CHECKED)
	{
		m_BAtoUCtrl.EnableWindow();
		m_BBtoUCtrl.EnableWindow();
		m_DAtoUCtrl.EnableWindow();
		m_DBtoUCtrl.EnableWindow();
		m_CheckAA.SetCheck(false);
		m_CheckBB.SetCheck(false);
		m_CheckDD.SetCheck(false);
		m_CheckBA.SetCheck(false);
	}
	else if(m_CheckBA.GetCheck() == BST_CHECKED)
	{
		m_BAtoUCtrl.EnableWindow();
		m_BBtoUCtrl.EnableWindow();
		m_AngleACtrl.EnableWindow();
	    m_AngleBCtrl.EnableWindow();
		m_DAtoUCtrl.EnableWindow(false);
		m_DBtoUCtrl.EnableWindow(false);
		m_CheckAA.SetCheck(false);
		m_CheckBB.SetCheck(false);
		m_CheckBD.SetCheck(false);
		m_CheckDD.SetCheck(false);
	}
	else if(m_CheckAA.GetCheck() == BST_CHECKED)
	{
		m_AngleACtrl.EnableWindow();
		m_AngleBCtrl.EnableWindow();
		m_BAtoUCtrl.EnableWindow(false);
		m_BBtoUCtrl.EnableWindow(false);
		m_DAtoUCtrl.EnableWindow(false);
		m_DBtoUCtrl.EnableWindow(false);
		m_CheckDD.SetCheck(false);
		m_CheckBB.SetCheck(false);
		m_CheckBD.SetCheck(false);
		m_CheckBA.SetCheck(false);
	}

	if (m_CheckDms.GetCheck() == BST_CHECKED)
	{
		m_CheckDegrees.SetCheck(false);
		m_CheckRadian.SetCheck(false);
		m_CheckGrad.SetCheck(false);
	}
	else if (m_CheckDegrees.GetCheck() == BST_CHECKED)
	{
		m_CheckDms.SetCheck(false);
		m_CheckRadian.SetCheck(false);
		m_CheckGrad.SetCheck(false);
	}
	else if (m_CheckRadian.GetCheck() == BST_CHECKED)
	{
		m_CheckDegrees.SetCheck(false);
		m_CheckDms.SetCheck(false);
		m_CheckGrad.SetCheck(false);
	}
	else if (m_CheckGrad.GetCheck() == BST_CHECKED)
	{
		m_CheckDegrees.SetCheck(false);
		m_CheckDms.SetCheck(false);
		m_CheckGrad.SetCheck(false);
	}

}

bool CIntersection::Baselines(double &b)
{
	double ae, an, be, bn, ah, bh;
	ae = s2d(m_Ae);
	an = s2d(m_An);
	be = s2d(m_Be);
	bn = s2d(m_Bn);
	ah = s2d(m_DAtoU);
	bh = s2d(m_DBtoU);
	b = sqrt(pow(be - ae, 2.0) + pow(bn - an, 2.0));
	return b < (ah + bh);
}

int CIntersection::Gradient()
{
	double ae, an, be, bn;
	ae = s2d(m_Ae);
	an = s2d(m_An);
	be = s2d(m_Be);
	bn = s2d(m_Bn);

	if (ae == be)
	{
		J = 1;
		G1 = 0;
		G2 = PI;
		return 1;
	}
	else if (an == bn)
	{
		J = 2;
		G1 = 0.5 * PI;
		G2 = 1.5 * PI;
		return 1;
	}
	else if (an < bn)
	{
		J = 3;
		G = atan((bn - an) / (be - ae));
		G1 = 0.5 * PI - G;
		G2 = 1.5 * PI - G;
		return 1;
	}
	else if (an > bn)
	{
		J = 4;
		G = atan((bn - an) / (be - ae));
		G1 = 0.5 * PI + G;
		G2 = 1.5 * PI + G;
		return 1;
	}

	return 0;

}

double CIntersection::GetAngle(double bearing, double G, int j)
{
	if (j == 1)
	{
		if (bearing > G + PI)
		{
			 return 2.0 * PI - bearing +G;

		}
		else if (bearing > G)
		{
			return bearing - G;
		}
		else
		{
			return G - bearing;
		}

	}
	else if (j == 2)
	{
		if (bearing > G - PI)
		{
			return G - bearing;

		}
		else if (bearing > G)
		{
			return bearing - G;
		}
		else
		{
			return bearing + 2.0 * PI - G;
		}

	}

	return -1.0;
}
void CIntersection::GetPoint(int J)
{
	double F1;
	if (J == 1)// horizontal baseline
	{
		if (m_AngleAtA > 0.5*PI)
		{
			F1 = PI - m_AngleAtA;
			m_Ue = d2s(s2d(m_Ae) - m_DistanceAtoU * sin(F1));
			m_Un = d2s(s2d(m_Ae) - m_DistanceAtoU * cos(F1));
			// Second Solution
			m_Ue2 = d2s(s2d(m_Ae) + m_DistanceAtoU * sin(m_AngleAtA));
			m_Un2 = d2s(s2d(m_Ae) - m_DistanceAtoU * cos(m_AngleAtA));

		}
		else
		{
			//F1 = m_AngleAtA;
			m_Ue = d2s(s2d(m_Ae) - m_DistanceAtoU * sin(m_AngleAtA));
			m_Un = d2s(s2d(m_Ae) + m_DistanceAtoU * cos(m_AngleAtA));
			// m_BearingAtoU = F1; 
			// Second Solution
			m_Ue2 = d2s(s2d(m_Ae) + m_DistanceAtoU * sin(m_AngleAtA));
			m_Un2 = d2s(s2d(m_Ae) + m_DistanceAtoU * cos(m_AngleAtA));
		}
	}
	else if (J == 2)// vertical baseline
	{
		if (m_AngleAtA > 0.5*PI)
		{
			F1 = m_AngleAtA - G1;
			m_Ue = d2s(s2d(m_Ae) + m_DistanceAtoU * sin(F1));
			m_Un = d2s(s2d(m_Ae) + m_DistanceAtoU * cos(F1));
			// Second Solution
			m_Ue2 = d2s(s2d(m_Ae) + m_DistanceAtoU * sin(m_AngleAtA));
			m_Un2 = d2s(s2d(m_Ae) - m_DistanceAtoU * cos(m_AngleAtA));

		}
		else
		{
			//F1 = m_AngleAtA;
			m_Ue = d2s(s2d(m_Ae) + m_DistanceAtoU * sin(G1 - m_AngleAtA));
			m_Un = d2s(s2d(m_Ae) + m_DistanceAtoU * cos(G1 - m_AngleAtA));
			// m_BearingAtoU = F1; 
			// Second Solution
			m_Ue2 = d2s(s2d(m_Ae) + m_DistanceAtoU * sin(G1 - m_AngleAtA));
			m_Un2 = d2s(s2d(m_Ae) + m_DistanceAtoU * cos(G1 - m_AngleAtA));
		}

	}
	else if (J == 3)// baseline gradient +ve left to right
	{
		// Solution 1
		F1 = G1 - m_AngleAtA;
		if (F1 >= 0.0)
		{
			m_Ue = d2s(s2d(m_Ae) + m_DistanceAtoU * sin(F1));
			m_Un = d2s(s2d(m_Ae) + m_DistanceAtoU * cos(F1));

		}
		else
		{
			F1 = -F1;
			if (F1 < 0.5 * PI)
			{

				m_Ue = d2s(s2d(m_Ae) - m_DistanceAtoU * sin(F1));
				m_Un = d2s(s2d(m_Ae) + m_DistanceAtoU * cos(F1));

			}
			else
			{
				F1 = PI - F1;
				m_Ue = d2s(s2d(m_Ae) - m_DistanceAtoU * sin(F1));
				m_Un = d2s(s2d(m_Ae) - m_DistanceAtoU * cos(F1));
				F1 = G1 + m_AngleAtA;

			}
			//F1 = m_AngleAtA;
			m_Ue = d2s(s2d(m_Ae) + m_DistanceAtoU * sin(G1 - m_AngleAtA));
			m_Un = d2s(s2d(m_Ae) + m_DistanceAtoU * cos(G1 - m_AngleAtA));
			// m_BearingAtoU = F1; 
			// Second Solution
			m_Ue2 = d2s(s2d(m_Ae) + m_DistanceAtoU * sin(G1 - m_AngleAtA));
			m_Un2 = d2s(s2d(m_Ae) + m_DistanceAtoU * cos(G1 - m_AngleAtA));
		}

		// Solution 2
		F1 = G1 + m_AngleAtA;
		if (F1 <= 0.5 * PI)
		{
			m_Ue2 = d2s(s2d(m_Ae) + m_DistanceAtoU * sin(F1));
			m_Un2 = d2s(s2d(m_Ae) + m_DistanceAtoU * cos(F1));

		}
		else
		{
			if (F1 <= PI)
			{
				F1 = PI - F1;

				m_Ue2 = d2s(s2d(m_Ae) - m_DistanceAtoU * sin(F1));
				m_Un2 = d2s(s2d(m_Ae) - m_DistanceAtoU * cos(F1));

			}
			else
			{
				F1 = F1 - PI;
				m_Ue2 = d2s(s2d(m_Ae) - m_DistanceAtoU * sin(F1));
				m_Un2 = d2s(s2d(m_Ae) - m_DistanceAtoU * cos(F1));

			}

		}

	}
	else if (J == 4)// baseline gradient +ve left to right
	{
		F1 = G1 - m_AngleAtA;
		if (F1 < 0.0)
		{

			F1 = -F1;
			m_Ue = d2s(s2d(m_Ae) - m_DistanceAtoU * sin(F1));
			m_Un = d2s(s2d(m_Ae) + m_DistanceAtoU * cos(F1));

		}
		else
		{
			if (F1 <= 0.5*PI)
			{
				m_Ue = d2s(s2d(m_Ae) + m_DistanceAtoU * sin(G1 - m_AngleAtA));
				m_Un = d2s(s2d(m_Ae) + m_DistanceAtoU * cos(G1 - m_AngleAtA));

			}
			else
			{
				F1 = PI - F1;
				m_Ue = d2s(s2d(m_Ae) + m_DistanceAtoU * sin(G1 - m_AngleAtA));
				m_Un = d2s(s2d(m_Ae) - m_DistanceAtoU * cos(G1 - m_AngleAtA));
			}
		}
		// Second Solution
		F1 = G1 + m_AngleAtA;
		if (F1 < PI)
		{

			F1 = PI - F1;
			m_Ue2 = d2s(s2d(m_Ae) + m_DistanceAtoU * sin(F1));
			m_Un2 = d2s(s2d(m_Ae) - m_DistanceAtoU * cos(F1));

		}
		else
		{
			if (F1 <= 1.5*PI)
			{
				F1 = F1 - PI;
				m_Ue2 = d2s(s2d(m_Ae) - m_DistanceAtoU * sin(F1));
				m_Un2 = d2s(s2d(m_Ae) - m_DistanceAtoU * cos(F1));

			}
			else
			{
				F1 = 2.0 * PI - F1;
				m_Ue2 = d2s(s2d(m_Ae) - m_DistanceAtoU * sin(F1));
				m_Un2 = d2s(s2d(m_Ae) + m_DistanceAtoU * cos(F1));
			}

		}

	}

}

void CIntersection::PointU()
{
//	double F1;
	if (m_CheckDD.GetCheck() == BST_CHECKED)
	{
		if (m_DistanceAtoU == 0.0)
			return;
		if (m_DistanceBtoU == 0.0)
			return;
		if (!Gradient())
			return;
		double baseline;// of the 2 known stations
		if (!Baselines(baseline))
		{
			MessageBox(L"Check Coordinates Entry", L"Baseline length error");
		}
		CTriangleSolution ts;
		double C;
		ts.TriangleSolutionabc(baseline, m_DistanceAtoU, m_DistanceBtoU, m_AngleAtA, m_AngleAtB, C);
		double F1, F0;
		if (J == 1)// horizontal baseline
		{
			if (m_AngleAtA > 0.5*PI)
			{
				F1 = PI - m_AngleAtA;
				m_Ue = d2s(s2d(m_Ae) - m_DistanceAtoU * sin(F1));
				m_Un = d2s(s2d(m_Ae) - m_DistanceAtoU * cos(F1));
				// Second Solution
				m_Ue2 = d2s(s2d(m_Ae) + m_DistanceAtoU * sin(m_AngleAtA));
				m_Un2 = d2s(s2d(m_Ae) - m_DistanceAtoU * cos(m_AngleAtA));
				F0 = m_AngleAtA;

			}
			else
			{
				//F1 = m_AngleAtA;
				m_Ue = d2s(s2d(m_Ae) - m_DistanceAtoU * sin(m_AngleAtA));
				m_Un = d2s(s2d(m_Ae) + m_DistanceAtoU * cos(m_AngleAtA));
				// m_BearingAtoU = F1; 
				// Second Solution
				m_Ue2 = d2s(s2d(m_Ae) + m_DistanceAtoU * sin(m_AngleAtA));
				m_Un2 = d2s(s2d(m_Ae) + m_DistanceAtoU * cos(m_AngleAtA));
				F0 = m_AngleAtA;
			}
		}
		else if (J == 2)// vertical baseline
		{
			if (m_AngleAtA > 0.5*PI)
			{
				F1 = m_AngleAtA - G1;
				m_Ue = d2s(s2d(m_Ae) + m_DistanceAtoU * sin(F1));
				m_Un = d2s(s2d(m_Ae) + m_DistanceAtoU * cos(F1));
				// Second Solution
				m_Ue2 = d2s(s2d(m_Ae) + m_DistanceAtoU * sin(m_AngleAtA));
				m_Un2 = d2s(s2d(m_Ae) - m_DistanceAtoU * cos(m_AngleAtA));
				F0 = m_AngleAtA;

			}
			else
			{
				//F1 = m_AngleAtA;
				m_Ue = d2s(s2d(m_Ae) + m_DistanceAtoU * sin(G1 - m_AngleAtA));
				m_Un = d2s(s2d(m_Ae) + m_DistanceAtoU * cos(G1 - m_AngleAtA));
				// m_BearingAtoU = F1; 
				// Second Solution
				m_Ue2 = d2s(s2d(m_Ae) + m_DistanceAtoU * sin(G1 - m_AngleAtA));
				m_Un2 = d2s(s2d(m_Ae) + m_DistanceAtoU * cos(G1 - m_AngleAtA));
				F0 = m_AngleAtA;
			}

		}
		else if (J == 3)// baseline gradient +ve left to right
		{
			// Solution 1
			F1 = G1 - m_AngleAtA;
			if (F1 >= 0.0)
			{
				m_Ue = d2s(s2d(m_Ae) + m_DistanceAtoU * sin(F1));
				m_Un = d2s(s2d(m_Ae) + m_DistanceAtoU * cos(F1));

			}
			else
			{
				F1 = -F1;
				if (F1 < 0.5 * PI)
				{

					m_Ue = d2s(s2d(m_Ae) - m_DistanceAtoU * sin(F1));
					m_Un = d2s(s2d(m_Ae) + m_DistanceAtoU * cos(F1));

				}
				else
				{
					F1 = PI - F1;
					m_Ue = d2s(s2d(m_Ae) - m_DistanceAtoU * sin(F1));
					m_Un = d2s(s2d(m_Ae) - m_DistanceAtoU * cos(F1));
					F1 = G1 + m_AngleAtA;

				}
				//F1 = m_AngleAtA;
				m_Ue = d2s(s2d(m_Ae) + m_DistanceAtoU * sin(G1 - m_AngleAtA));
				m_Un = d2s(s2d(m_Ae) + m_DistanceAtoU * cos(G1 - m_AngleAtA));
				// m_BearingAtoU = F1; 
				// Second Solution
				m_Ue2 = d2s(s2d(m_Ae) + m_DistanceAtoU * sin(G1 - m_AngleAtA));
				m_Un2 = d2s(s2d(m_Ae) + m_DistanceAtoU * cos(G1 - m_AngleAtA));
				F0 = m_AngleAtA;
			}

			// Solution 2
			F1 = G1 + m_AngleAtA;
			if (F1 <= 0.5 * PI)
			{
				m_Ue2 = d2s(s2d(m_Ae) + m_DistanceAtoU * sin(F1));
				m_Un2 = d2s(s2d(m_Ae) + m_DistanceAtoU * cos(F1));

			}
			else
			{
				if (F1 <= PI)
				{
					F1 = PI - F1;

					m_Ue2 = d2s(s2d(m_Ae) - m_DistanceAtoU * sin(F1));
					m_Un2 = d2s(s2d(m_Ae) - m_DistanceAtoU * cos(F1));

				}
				else
				{
					F1 = F1 - PI;
					m_Ue2 = d2s(s2d(m_Ae) - m_DistanceAtoU * sin(F1));
					m_Un2 = d2s(s2d(m_Ae) - m_DistanceAtoU * cos(F1));

				}

			}

		}
		else if (J == 4)// baseline gradient +ve left to right
		{
			F1 = G1 - m_AngleAtA;
			if (F1 < 0.0)
			{

				F1 = -F1;
				m_Ue = d2s(s2d(m_Ae) - m_DistanceAtoU * sin(F1));
				m_Un = d2s(s2d(m_Ae) + m_DistanceAtoU * cos(F1));

			}
			else
			{
				if (F1 <= 0.5*PI)
				{
					m_Ue = d2s(s2d(m_Ae) + m_DistanceAtoU * sin(G1 - m_AngleAtA));
					m_Un = d2s(s2d(m_Ae) + m_DistanceAtoU * cos(G1 - m_AngleAtA));

				}
				else
				{
					F1 = PI - F1;
					m_Ue = d2s(s2d(m_Ae) + m_DistanceAtoU * sin(G1 - m_AngleAtA));
					m_Un = d2s(s2d(m_Ae) - m_DistanceAtoU * cos(G1 - m_AngleAtA));
				}
			}
			// Second Solution
			F1 = G1 + m_AngleAtA;
			if (F1 < PI)
			{

				F1 = PI - F1;
				m_Ue2 = d2s(s2d(m_Ae) + m_DistanceAtoU * sin(F1));
				m_Un2 = d2s(s2d(m_Ae) - m_DistanceAtoU * cos(F1));

			}
			else
			{
				if (F1 <= 1.5*PI)
				{
					F1 = F1 - PI;
					m_Ue2 = d2s(s2d(m_Ae) - m_DistanceAtoU * sin(F1));
					m_Un2 = d2s(s2d(m_Ae) - m_DistanceAtoU * cos(F1));

				}
				else
				{
					F1 = 2.0 * PI - F1;
					m_Ue2 = d2s(s2d(m_Ae) - m_DistanceAtoU * sin(F1));
					m_Un2 = d2s(s2d(m_Ae) + m_DistanceAtoU * cos(F1));
				}

			}

		}
	}
	else if (m_CheckBB.GetCheck() == BST_CHECKED)
	{
		double a, b, c, C;
		Gradient();
		Baselines(a);
		if (m_BearingAtoU > G1 + PI)
		{
			m_AngleAtA = 2.0*PI - m_BearingAtoU + G1;
		}
		else if (m_BearingAtoU > G1)
		{
			m_AngleAtA = m_BearingAtoU - G1;

		}
		else
		{
			m_AngleAtA = G1 - m_BearingAtoU;
		}

		if (m_BearingBtoU > G2)
		{
			m_AngleAtB = m_BearingBtoU + G2;
		}
		else if (m_BearingBtoU > G2 - PI)
		{
			m_AngleAtA = G2 - m_BearingBtoU;

		}
		else
		{
			m_AngleAtB = m_BearingBtoU - 2.0 * PI - G2;
		}
		CTriangleSolution ts;
		ts.TriangleSolutionbAB(a, b, c, m_AngleAtA, m_AngleAtB, C);
//		int Q1;
		if (m_BearingAtoU <= 0.5*PI)
		{
			//Q1 = 1;
			//F1 = m_BearingAtoU;
			m_Ue = d2s(s2d(m_Ae) + m_DistanceAtoU * sin(m_BearingAtoU));
			m_Un = d2s(s2d(m_Ae) + m_DistanceAtoU * cos(m_BearingAtoU));

		}
		else if (m_BearingAtoU > 0.5*PI && m_BearingAtoU < PI)
		{
			//Q1 = 2;
			//F1 = PI - m_BearingAtoU;
			m_Ue = d2s(s2d(m_Ae) + m_DistanceAtoU * sin(PI - m_BearingAtoU));
			m_Un = d2s(s2d(m_Ae) - m_DistanceAtoU * cos(PI - m_BearingAtoU));

		}
		else if (m_BearingAtoU > PI && m_BearingAtoU < 1.50* PI)
		{
			//Q1 = 3;
			//F1 = m_BearingAtoU - PI;
			m_Ue = d2s(s2d(m_Ae) - m_DistanceAtoU * sin(m_BearingAtoU - PI));
			m_Un = d2s(s2d(m_Ae) - m_DistanceAtoU * cos(m_BearingAtoU - PI));

		}
		else if (m_BearingAtoU > 1.50* PI)
		{
			//Q1 = 4;
			//F1 = 2.0 * PI - m_BearingAtoU;
			m_Ue = d2s(s2d(m_Ae) - m_DistanceAtoU * sin(2.0 * PI - m_BearingAtoU));
			m_Un = d2s(s2d(m_Ae) + m_DistanceAtoU * cos(2.0 * PI - m_BearingAtoU));

		}
	}
	else if (m_CheckBD.GetCheck() == BST_CHECKED)
	{
	double a, b, c, C, B;
	Baselines(B);

	if (!m_BAtoU.IsEmpty())
		{
			if (!m_DBtoU.IsEmpty())
			{
				Gradient();
				m_AngleAtA = GetAngle(m_BearingAtoU, G1);
				double H9 = B * sin(m_AngleAtA);
				if (m_DistanceBtoU < H9)
				{
					MessageBox(L"No Solution");
				}
				CTriangleSolution ts;
				ts.TriangleSolutionbcB(m_DistanceBtoU, B, c, m_AngleAtB, m_AngleAtA, C);
				GetPoint(J);
			}
		}
		else if (!m_BBtoU.IsEmpty())
		{
			if (!m_DAtoU.IsEmpty())
			{
				Gradient();
				m_AngleAtA = GetAngle(m_BearingAtoU, G1);
				double H9 = B * sin(m_AngleAtA);
				if (m_DistanceBtoU < H9)
				{
					MessageBox(L"No Solution");
				}
				CTriangleSolution ts;
				ts.TriangleSolutionbcB(m_DistanceBtoU, B, c, m_AngleAtB, m_AngleAtA, C);
				GetPoint(J);
			}

		}
		else
			{
				MessageBox(L"No Data yet");
					return;

			}
     }
	else if (m_CheckBA.GetCheck() == BST_CHECKED)
	{

		if (!m_BAtoU.IsEmpty())
			{
				if (m_AngleB.IsEmpty())
				{
					MessageBox(L" Angle at B required");
					return;
				}

			}
		else if (!m_BBtoU.IsEmpty())
		{
			if (m_AngleA.IsEmpty())
			{
				MessageBox(L" Angle at A required");
				return;
			}
		}
		else
		{
			double a, b, c, C, B;
			Baselines(B);
			CTriangleSolution ts;
			ts.TriangleSolutionAbC(B, b, c, m_AngleAtA, m_AngleAtB, C);
			Gradient();
			GetPoint(J);
		}

	}
	else if (m_CheckAA.GetCheck() == BST_CHECKED)
	{
		if (m_AngleB.IsEmpty())
		{
			return;
		}
		else if (m_AngleB.IsEmpty())
		{
			return;

		}
		else
		{
			double a, b, c, C, B;
			Baselines(B);
			CTriangleSolution ts;
			ts.TriangleSolutionAbC(B, b, c, m_AngleAtA, m_AngleAtB, C);
			Gradient();
			GetPoint(J);

		}
	}

	UpdateData(false);
	UpdateCanvas();
}

void CIntersection::UpdateCanvas()
{
	CPoint3d p3d;
	p3d.xx = s2d(m_Ue);// point U
	p3d.yy = s2d(m_Un);
	m_DriCanvas.SetData(0, p3d);
	p3d.xx = s2d(m_Ae);// point P
	p3d.yy = s2d(m_An);
	m_DriCanvas.SetData(1, p3d);
	p3d.xx = s2d(m_Be); // point Q
	p3d.yy = s2d(m_Bn);
	m_DriCanvas.SetData(2, p3d);
	p3d.xx = s2d(m_Ue);// back to point U
	p3d.yy = s2d(m_Un);
	m_DriCanvas.SetData(3, p3d);
	m_DriCanvas.Invalidate();
}

void CIntersection::GetSecondBearing()
{
	if (!m_BAtoU.IsEmpty())
	{
		if (m_BearingAtoU < G1 || m_BearingAtoU > G1 + PI)
		{
			m_BearingBtoU = G2 + m_AngleAtB;
			if (m_BearingAtoU > 2.0 * PI)
				m_BearingAtoU -= 2.0*PI;

		}
		else
		{
			m_BearingBtoU = G2 - m_AngleAtB;
		}
	}
	else if (!m_BBtoU.IsEmpty())
	{
		if (m_BearingBtoU < G2 - PI || m_BearingBtoU > G2)
		{
			m_BearingAtoU = G1 + m_AngleAtA;

		}
		else
		{
			m_BearingAtoU = G1 - m_AngleAtA;
			if (m_BearingAtoU < 0.0)
				m_BearingAtoU += 2.0*PI;
		}

	}

}


void CIntersection::OnBnClickedCheckDd()
{
	ActivateBoxes();
}


void CIntersection::OnBnClickedCheckBb()
{
	ActivateBoxes();
}


void CIntersection::OnBnClickedCheckBa()
{
	ActivateBoxes();
}


void CIntersection::OnBnClickedCheckAa()
{
	ActivateBoxes();
}


void CIntersection::OnBnClickedCheckBd()
{
	ActivateBoxes();
}


void CIntersection::OnBnClickedCheckDms()
{
	ActivateBoxes();
}


void CIntersection::OnBnClickedCheckDegrees()
{
	ActivateBoxes();
}


void CIntersection::OnBnClickedCheckRadian()
{
	ActivateBoxes();
}


void CIntersection::OnBnClickedCheckGrad()
{
	ActivateBoxes();
}


void CIntersection::OnBnClickedOk()
{
	m_Point = m_Un;
	m_Point.Append(_T(","));
	m_Point.Append(m_Ue);
	m_Point2 = m_Un2;
	m_Point2.Append(_T(","));
	m_Point2.Append(m_Ue2);

	// TODO: Add your control notification handler code here
	CDialogEx::OnOK();
}


void CIntersection::OnBnClickedBtnHelp()
{
	try
	{
		CString s = ((CTopoGraphicxGISApp*)AfxGetApp())->m_helpPath;
		s.Append(_T("::/hid_tools_Intersection.htm"));
		::HtmlHelp(NULL, s, HH_DISPLAY_TOPIC, 0);
	}
	catch (CException &e)
	{
		MessageBox(L"Help not available for topic");
		return;
	}
}

void CIntersection::OnPaint() 
{
	CPaintDC dc(this); // device context for painting
	// Do not call CDialog::OnPaint() for painting messages
}


