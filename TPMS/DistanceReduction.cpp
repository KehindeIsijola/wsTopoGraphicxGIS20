#include "stdafx.h"
#include "Resource.h"
#include "..\TopoGraphicxGIS.h"
#include "Dms.h"
#include "tpms.h"
#include "UGNconversions.h"
#include "DistanceReduction.h"
#include <math.h>

CDistanceReduction::CDistanceReduction(CWnd* pParent /*=NULL*/)
	: CDialogEx(CDistanceReduction::IDD, pParent)
	, m_Hdist(0)
	, m_Height(0)
	, m_Sdist(0)
	, m_ZenAngle(_T(""))
	, m_dms(m_ZenAngle)
	, m_strRadius(_T("6378249.145"))
	, m_dAltitude(0.0)
	, m_dEasting(0)
	, m_dNorthing(0)
	, m_dScaleFactor(0)
	, m_dMerDistance(0)
	, m_dFieldTemp(0)
	, m_dStandardTemp(0)
{
	//{{AFX_DATA_INIT(CSatStation)
	m_dCurvature = 0.0;
	m_dRefraction = 0.0;
	m_zenithAngle = 0.0;
	//}}AFX_DATA_INIT
}

void CDistanceReduction::DoDataExchange(CDataExchange* pDX)
{
	// TODO: Add your specialized code here and/or call the base class

	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_EDIT_HDIST, m_editDist);
	DDX_Text(pDX, IDC_EDIT_HDIST, m_Hdist);
	DDX_Control(pDX, IDC_EDIT_HEIGHT, m_editHeight);
	DDX_Text(pDX, IDC_EDIT_HEIGHT, m_Height);
	DDX_Control(pDX, IDC_EDIT_SDIST, m_editSDist);
	DDX_Text(pDX, IDC_EDIT_SDIST, m_Sdist);
	DDX_Control(pDX, IDC_EDIT_ZENANGLE, m_editZenAngle);
	DDX_Text(pDX, IDC_EDIT_ZENANGLE, m_ZenAngle);
	DDX_Control(pDX, IDC_CHK_CURVATURE, m_chkCurvature);
	DDX_Control(pDX, IDC_CHK_REFRACTION, m_chkRefraction);
	DDX_Control(pDX, IDC_RADIO_DMS, m_RadioDms);
	DDX_Control(pDX, IDC_RADIO_DEGREES, m_RadioDegrees);
	DDX_Control(pDX, IDC_RADIO_RADIAN, m_RadioRadian);
	DDX_Control(pDX, IDC_RADIO_GRAD, m_RadioGrad);
	DDX_Control(pDX, IDC_CHK_MSL, m_chkMsl);
	DDX_Control(pDX, IDC_CHK_TEMPERATURE, m_chkTemp);
	DDX_Control(pDX, IDC_EDIT_EARTHRADIUS, m_editRadius);
	DDX_Text(pDX, IDC_EDIT_EARTHRADIUS, m_strRadius);
	DDX_Control(pDX, IDC_EDIT_ALTITUDE, m_editAltitude);
	DDX_Text(pDX, IDC_EDIT_ALTITUDE, m_dAltitude);
	DDX_Control(pDX, IDC_CHK_SLOPE, m_chkSlope);
	DDX_Control(pDX, IDC_CHK_SAG, m_chkSag);
	DDX_Control(pDX, IDC_CHK_GRID, m_chkGrid);
	DDX_Control(pDX, IDC_CHK_PRESSURE, m_chkPressure);
	DDX_Control(pDX, IDC_EDIT_X, m_editEasting);
	DDX_Text(pDX, IDC_EDIT_X, m_dEasting);
	DDX_Control(pDX, IDC_EDIT_Y, m_editNorthing);
	DDX_Text(pDX, IDC_EDIT_Y, m_dNorthing);
	DDX_Control(pDX, IDC_EDIT_SCALE, m_editScaleF);
	DDX_Text(pDX, IDC_EDIT_SCALE, m_dScaleFactor);
	DDX_Control(pDX, IDC_EDIT_MERIDIANDISTANCE, m_editMerDistance);
	DDX_Text(pDX, IDC_EDIT_MERIDIANDISTANCE, m_dMerDistance);
	DDX_Control(pDX, IDC_EDIT1_FIELD, m_editFieldTemp);
	DDX_Text(pDX, IDC_EDIT1_FIELD, m_dFieldTemp);
	DDX_Control(pDX, IDC_EDIT1_STD, m_editStandardTemp);
	DDX_Text(pDX, IDC_EDIT1_STD, m_dStandardTemp);
}


BOOL CDistanceReduction::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  Add extra initialization here
	return TRUE;  // return TRUE unless you set the focus to a control
				  // EXCEPTION: OCX Property Pages should return FALSE
}
BEGIN_MESSAGE_MAP(CDistanceReduction, CDialogEx)
	ON_BN_CLICKED(IDC_CHK_REFRACTION, &CDistanceReduction::OnBnClickedChkRefraction)
	ON_BN_CLICKED(IDC_CHK_CURVATURE, &CDistanceReduction::OnBnClickedChkCurvature)
	ON_EN_CHANGE(IDC_EDIT_HDIST, &CDistanceReduction::OnEnChangeEditHdist)
	ON_EN_CHANGE(IDC_EDIT_SDIST, &CDistanceReduction::OnEnChangeEditSdist)
	ON_EN_CHANGE(IDC_EDIT_ZENANGLE, &CDistanceReduction::OnEnChangeEditZenangle)
	ON_EN_CHANGE(IDC_EDIT_HEIGHT, &CDistanceReduction::OnEnChangeEditHeight)
	ON_EN_CHANGE(IDC_EDIT_EARTHRADIUS, &CDistanceReduction::OnEnChangeEditEarthradius)
	ON_EN_CHANGE(IDC_EDIT_X, &CDistanceReduction::OnEnChangeEditX)
	ON_EN_CHANGE(IDC_EDIT_Y, &CDistanceReduction::OnEnChangeEditY)
	ON_EN_CHANGE(IDC_EDIT_SCALE, &CDistanceReduction::OnEnChangeEditScale)
	ON_EN_CHANGE(IDC_EDIT_MERIDIANDISTANCE, &CDistanceReduction::OnEnChangeEditMeridiandistance)
	ON_EN_CHANGE(IDC_EDIT1_STD, &CDistanceReduction::OnEnChangeEdit1Std)
	ON_EN_CHANGE(IDC_EDIT1_FIELD, &CDistanceReduction::OnEnChangeEdit1Field)
END_MESSAGE_MAP()




void CDistanceReduction::OnBnClickedChkRefraction()
{
	if (m_Hdist < 300.00)
	{
		m_dRefraction = 0.0;
		return;
	}
}


void CDistanceReduction::OnBnClickedChkCurvature()
{
	if (m_Hdist < 300.00)
	{
		m_dCurvature = 0.0;
		return;
	}
}


void CDistanceReduction::OnEnChangeEditHdist()
{

	// TODO:  Add your control notification handler code here
	m_Sdist = m_Hdist / cos(m_dms.radian);
}


void CDistanceReduction::OnEnChangeEditSdist()
{
	//m_Hdist = m_Sdist * cos(m_dms.radian);

	if (m_chkSag.GetCheck() == BST_CHECKED)
	{
		m_Hdist = SagCor();

	}

	if (m_chkSlope.GetCheck() == BST_CHECKED)
	{
		SlopeCor(m_zenithAngle, m_Height);	
	}

	if (m_chkCurvature.GetCheck() == BST_CHECKED)
	{
		m_Hdist = ZenithCor(m_zenithAngle);
	}

	if (m_chkTemp.GetCheck() == BST_CHECKED)
	{

		TempCor(m_Sdist, 6.2e-06, m_dStandardTemp, m_dFieldTemp);
	}

	if (m_chkMsl.GetCheck() == BST_CHECKED)
	{
		m_Hdist = MslCor(m_dAltitude);
	}

	if (m_chkTemp.GetCheck() == BST_CHECKED)
	{
		m_Sdist = TempCor(m_Sdist, 0, 0, 0);
	}

	if (m_chkGrid.GetCheck() == BST_CHECKED)
	{

		m_Sdist *= GridCor(m_dMerDistance, m_dScaleFactor, m_dEasting, m_dNorthing);
	}
}


void CDistanceReduction::OnEnChangeEditZenangle()
{
	UpdateData();

	if (m_ZenAngle.IsEmpty())
		return;
		m_chkSlope.SetCheck(1);

	if (m_RadioDms.GetCheck() == BST_CHECKED)
	{
		CDms dms(m_ZenAngle);
		m_zenithAngle = dms.radian;

	}
	else if (m_RadioDegrees.GetCheck() == BST_CHECKED)
	{
		m_zenithAngle = s2d(m_ZenAngle) * (PI / 180.0);
	}
	else if (m_RadioRadian.GetCheck() == BST_CHECKED)
	{
		m_zenithAngle = s2d(m_ZenAngle);
	}
	else if (m_RadioGrad.GetCheck() == BST_CHECKED)
	{
		m_zenithAngle = s2d(m_ZenAngle) * (PI / 200.0);
	}

	if (m_zenithAngle < 0.5 * PI)
		m_zenithAngle = 0.5*PI - m_zenithAngle;
	else
	{
		m_zenithAngle = m_zenithAngle - 0.5*PI;
	}
	// TODO:  Add your control notification handler code here
}


void CDistanceReduction::OnEnChangeEditHeight()
{
	m_chkSlope.SetCheck(1);

}
double CDistanceReduction::TempCor(double d, double c, double st, double ft)
{
	// d = measured length
	// c = coefficient
	// ft = field temperature
	// st = standard temperature
	return (d += d * c * (ft - st));

}

double CDistanceReduction::ZenithCor(double z)
{
	double C = asin(m_Sdist*sin(z) / 2.0* EarthRadius);
	double R2 = 19.0E-8 * m_Sdist * sin(z);
	double N9 = 0.0;
	double W9 = (z - C + R2 + asin(N9 * sin(z - 2.0*C + R2) / m_Sdist));
	return (m_Sdist * sin(W9 - C) / cos(C));
}

double CDistanceReduction::RefrCor(double d)
{
	return 0.0;
}
double CDistanceReduction::CurvCor(double d)
{
	return 0.0;

}
double CDistanceReduction::MslCor(double altitude)
{
	// horizontal distance  is length
    return 	m_Hdist * EarthRadius / (EarthRadius + altitude);

}
double CDistanceReduction::PressCor(double d)
{
	return 0.0;

}
double CDistanceReduction::SlopeCor(double zenithangle, double heightdif)
{
	if (m_Sdist < 500.0)
	{
		if (zenithangle != 0.0)
		{
			return m_Sdist * cos(zenithangle);
		}
		else if (heightdif != 0.0)
		{//  
			return (sqrt(m_Sdist - heightdif)*(m_Sdist + heightdif));
		}

	}
	else
	{
		return ZenithCor(zenithangle);
	}
	return 0.0;

}

double CDistanceReduction::GridCor(double E, double F, double x, double y)
{
	CUGNconversions ugnc;
	double pv, mr;
	ugnc.Geogras(x, y, pv, mr);
	return F * (1.0 + pow(E, 2.0) / 2.0 * mr * pv);
}

double CDistanceReduction::SagCor()
{
		double v = 0.0;
	/*m_secondValue = s2d(m_MemValues[0]);
	if(m_bInverse)// standardised in catenary used in flat
	{
		v = pow(s2d(m_MemValues[1]) * gravity, 2.0) * m_firstValue / 24.0 * pow(m_secondValue, 2.0);
		m_Value.Format(_T("%f"), m_firstValue + v);
	}
	else// standardised in flat used in catenary 
	{
		v = pow(s2d(m_MemValues[1]) * gravity, 2.0) * m_firstValue / 24.0 * pow(m_secondValue, 2.0);
		m_Value.Format(_T("%f"), m_firstValue - v);
	}
*/
		return v;
}


void CDistanceReduction::OnEnChangeEditEarthradius()
{
	UpdateData();
}


void CDistanceReduction::OnEnChangeEditX()
{
	UpdateData();

	// TODO:  Add your control notification handler code here
}


void CDistanceReduction::OnEnChangeEditY()
{
	UpdateData();

	// TODO:  Add your control notification handler code here
}


void CDistanceReduction::OnEnChangeEditScale()
{
	UpdateData();

	// TODO:  Add your control notification handler code here
}


void CDistanceReduction::OnEnChangeEditMeridiandistance()
{
	UpdateData();

	// TODO:  Add your control notification handler code here
}


void CDistanceReduction::OnEnChangeEdit1Std()
{
	UpdateData();

	// TODO:  Add your control notification handler code here
}


void CDistanceReduction::OnEnChangeEdit1Field()
{
	UpdateData();

	// TODO:  Add your control notification handler code here
}
