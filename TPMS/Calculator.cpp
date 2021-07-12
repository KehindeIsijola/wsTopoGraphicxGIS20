// Calculator.cpp : implementation file
//

#include "stdafx.h"
#include "Resource.h"
#include "Resource.hm"
#include "AngConvert.h"
#include "Calculator.h"
#include "..\TopoGraphicxGIS.h"
#include "SatStation.h"
#include "CIntersection.h"
#include "CTriangleSolution.h"
#include "AngleReduction.h"
#include <cmath>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

static DWORD helpArray[] = {
IDD_DIALOG_CALCULATOR, HIDD_DIALOG_CALCULATOR, //
IDCANCEL, HIDCANCEL,                           //
IDC_BTN_HELP, HIDC_BTN_HELP ,                  // 
IDC_EDIT_INPUT, HIDC_EDIT_INPUT,
IDC_COMBO_INPUT,HIDC_COMBO_INPUT,
IDC_DATETIMEPICKER_INPUT,HIDC_DATETIMEPICKER_INPUT,
IDC_CAL_EDIT,HIDC_CAL_EDIT,
IDC_INV_CHECK,HIDC_INV_CHECK,
IDC_HYP_CHECK,HIDC_HYP_CHECK,
IDC_DMS_RADIO,HIDC_DMS_RADIO,
IDC_RADIAN_RADIO,HIDC_RADIAN_RADIO,
IDC_GRAD_RADIO,HIDC_GRAD_RADIO,
IDC_DEC_RADIO,HIDC_DEC_RADIO,
IDC_HEX_RADIO,HIDC_HEX_RADIO,
IDC_OCT_RADIO,HIDC_OCT_RADIO,
IDC_BIN_RADIO,HIDC_BIN_RADIO,
43,0x80a0002b,
44,0x80a0002c,
45,0x80a0002d,
46,0x80a0002e,
42,0x80a0002a,
31,0x80a0001f,
32,0x80a00020,
33,0x80a00021,
111,0x80a0006f,
41,0x80a00029,
34,0x80a00022,
35,0x80a00023,
36,0x80a00024,
106,0x80a0006a,
ID_MEMORYCANCEL,HID_MEMORYCANCEL,
37,0x80a00025,
38,0x80a00026,
39,0x80a00027,
109,0x80a0006d,
ID_MEMORYRECALL,HID_MEMORYRECALL,
ID_PERCENT,HID_PERCENT,
110,0x80a0006e,
30,0x80a0001e,
107,0x80a0006b,
ID_MEMORYPLUS,HID_MEMORYPLUS,
ID_OPENBRACKET,HID_OPENBRACKET,
ID_CLOSEBRACKET,HID_CLOSEBRACKET,
ID_EQUATION,HID_EQUATION,
ID_COSINE,HID_COSINE,
ID_SINE,HID_SINE,
ID_TANGENT,HID_TANGENT,
ID_EXPONENTIATION,HID_EXPONENTIATION,
ID_POWERTWO,HID_POWERTWO,
ID_POWERY,HID_POWERY,
ID_NATLOG,HID_NATLOG,
ID_LOG,HID_LOG,
ID_INVERSEX,HID_INVERSEX,
ID_FACTORIAL,HID_FACTORIAL,
ID_E,HID_E,
ID_PI,HID_PI,
ID_MATRIX_DETERMINANT,HID_MATRIX_DETERMINANT,
ID_CONTENT_CANCEL,HID_CONTENT_CANCEL,
ID_MATRIX_INVERSE,HID_MATRIX_INVERSE,
8,0x80a00008,
13,0x80a0000d,
27,0x80a0001b,
ID_SQUARE_ROOT,HID_SQUARE_ROOT,
ID_RADIAN2DMS,HID_RADIAN2DMS,
ID_REC2POLAR,HID_REC2POLAR,
ID_MEAN_SEA_LEVEL,HID_MEAN_SEA_LEVEL,
ID_SAG,HID_SAG,
ID_SLOPE_DISTANCE,HID_SLOPE_DISTANCE,
ID_TEMPERATURE,HID_TEMPERATURE,
ID_TENSION,HID_TENSION,
ID_STANDADIZATION,HID_STANDADIZATION,
//IDC_BUTTON_THIRD,HIDC_BUTTON_THIRD,
//IDC_BUTTON_FOURTH,HIDC_BUTTON_FOURTH,
IDCANCEL,14,
IDC_BUTTON_MIN,HIDC_BUTTON_MIN,
IDC_BUTTON_MINC,HIDC_BUTTON_MINC,
IDC_BUTTON_MOUT,HIDC_BUTTON_MOUT,
	0,0
};
class CTopoGraphicxGISApp;
/////////////////////////////////////////////////////////////////////////////
// CCalculator dialog


CCalculator::CCalculator(CWnd* pParent /*=NULL*/)
	: CDialog(CCalculator::IDD, pParent)
{
	//{{AFX_DATA_INIT(CCalculator)
	m_Value = _T("");
	m_Hyperbola = FALSE;
	m_bInverse = FALSE;
	//}}AFX_DATA_INIT
	m_operator = '0';
	m_AngularSystem = 1;
	m_NumberSystem = 0;
	m_firstValue = 0.0;
	m_bfirstValue = FALSE;
	m_bClean = FALSE;
	m_memIndex = 0;
}


void CCalculator::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CCalculator)
	DDX_Control(pDX, IDC_CAL_EDIT, m_ValueCtrl);
	DDX_Text(pDX, IDC_CAL_EDIT, m_Value);
	DDX_Check(pDX, IDC_HYP_CHECK, m_Hyperbola);
	DDX_Check(pDX, IDC_INV_CHECK, m_bInverse);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CCalculator, CDialog)
	//{{AFX_MSG_MAP(CCalculator)
	ON_BN_CLICKED(ID_CLOSEBRACKET, OnClosebracket)
	ON_BN_CLICKED(ID_CONTENT_CANCEL, OnContentCancel)
	ON_BN_CLICKED(ID_COSINE, OnCosine)
	ON_BN_CLICKED(ID_E, OnE)
	ON_BN_CLICKED(ID_EQUATION, OnEquation)
	ON_BN_CLICKED(ID_EXPONENTIATION, OnExponentiation)
	ON_BN_CLICKED(ID_FACTORIAL, OnFactorial)
	ON_BN_CLICKED(ID_INVERSEX, OnInversex)
	ON_BN_CLICKED(ID_LOG, OnLog)
	ON_BN_CLICKED(ID_MATRIX_DETERMINANT, OnMatrixDeterminant)
	ON_BN_CLICKED(ID_MATRIX_INVERSE, OnMatrixInverse)
	ON_BN_CLICKED(ID_MEAN_SEA_LEVEL, OnMeanSeaLevel)
	ON_BN_CLICKED(ID_MEMORYCANCEL, OnMemorycancel)
	ON_BN_CLICKED(ID_MEMORYPLUS, OnMemoryplus)
	ON_BN_CLICKED(ID_MEMORYRECALL, OnMemoryrecall)
	ON_BN_CLICKED(ID_NATLOG, OnNatlog)
	ON_BN_CLICKED(ID_OPENBRACKET, OnOpenbracket)
	ON_BN_CLICKED(ID_PERCENT, OnPercent)
	ON_BN_CLICKED(ID_PI, OnPi)
	ON_BN_CLICKED(ID_POWERTWO, OnPowertwo)
	ON_BN_CLICKED(ID_POWERY, OnPowery)
	ON_BN_CLICKED(ID_RADIAN2DMS, OnRadian2dms)
	ON_BN_CLICKED(ID_REC2POLAR, OnRec2polar)
	ON_BN_CLICKED(ID_SAG, OnSag)
	ON_BN_CLICKED(ID_SINE, OnSine)
	ON_BN_CLICKED(ID_SLOPE_DISTANCE, OnSlopeDistance)
	ON_BN_CLICKED(ID_SQUARE_ROOT, OnSquareRoot)
	ON_BN_CLICKED(ID_STANDADIZATION, OnStandadization)
	ON_BN_CLICKED(ID_TANGENT, OnTangent)
	ON_BN_CLICKED(ID_TEMPERATURE, OnTemperature)
	ON_BN_CLICKED(ID_TENSION, OnTension)
	ON_BN_CLICKED(IDC_BIN_RADIO, OnBinRadio)
	ON_EN_CHANGE(IDC_CAL_EDIT, OnChangeCalEdit)
	ON_BN_CLICKED(IDC_DEC_RADIO, OnDecRadio)
	ON_BN_CLICKED(IDC_DMS_RADIO, OnDmsRadio)
	ON_BN_CLICKED(IDC_GRAD_RADIO, OnGradRadio)
	ON_BN_CLICKED(IDC_HEX_RADIO, OnHexRadio)
	ON_BN_CLICKED(IDC_HYP_CHECK, OnHypCheck)
	ON_BN_CLICKED(IDC_INV_CHECK, OnInvCheck)
	ON_BN_CLICKED(IDC_OCT_RADIO, OnOctRadio)
	ON_BN_CLICKED(IDC_RADIAN_RADIO, OnRadianRadio)
	ON_BN_CLICKED(44, On44)
	ON_BN_CLICKED(42, On42)
	ON_BN_CLICKED(40, On40)
	ON_BN_CLICKED(8, On8)
	ON_BN_CLICKED(48, On48)
	ON_BN_CLICKED(46, On46)
	ON_BN_CLICKED(45, On45)
	ON_BN_CLICKED(39, On39)
	ON_BN_CLICKED(38, On38)
	ON_BN_CLICKED(37, On37)
	ON_BN_CLICKED(36, On36)
	ON_BN_CLICKED(35, On35)
	ON_BN_CLICKED(34, On34)
	ON_BN_CLICKED(33, On33)
	ON_BN_CLICKED(32, On32)
	ON_BN_CLICKED(31, On31)
	ON_BN_CLICKED(30, On30)
	ON_BN_CLICKED(27, On27)
	ON_BN_CLICKED(13, On13)
	ON_BN_CLICKED(111, On111)
	ON_BN_CLICKED(110, On110)
	ON_BN_CLICKED(109, On109)
	ON_BN_CLICKED(107, On107)
	ON_BN_CLICKED(106, On106)
	ON_EN_UPDATE(IDC_CAL_EDIT, OnUpdateCalEdit)
	ON_COMMAND(ID_CONVERSION_LINEAR_MILETOMETRE, OnConversionLinearMiletometre)
	ON_UPDATE_COMMAND_UI(ID_CONVERSION_LINEAR_MILETOMETRE, OnUpdateConversionLinearMiletometre)
	ON_COMMAND(ID_CONVERSION_LINEAR_LINKTOMETRE, OnConversionLinearLinktometre)
	ON_UPDATE_COMMAND_UI(ID_CONVERSION_LINEAR_LINKTOMETRE, OnUpdateConversionLinearLinktometre)
	ON_COMMAND(ID_CONVERSION_LINEAR_INCHESTOCENTIMETRE, OnConversionLinearInchestocentimetre)
	ON_UPDATE_COMMAND_UI(ID_CONVERSION_LINEAR_INCHESTOCENTIMETRE, OnUpdateConversionLinearInchestocentimetre)
	ON_COMMAND(ID_CONVERSION_LINEAR_FURLONGTOKILOMETRE, OnConversionLinearFurlongtokilometre)
	ON_UPDATE_COMMAND_UI(ID_CONVERSION_LINEAR_FURLONGTOKILOMETRE, OnUpdateConversionLinearFurlongtokilometre)
	ON_COMMAND(ID_CONVERSION_LINEAR_FEETTOMETRE, OnConversionLinearFeettometre)
	ON_UPDATE_COMMAND_UI(ID_CONVERSION_LINEAR_FEETTOMETRE, OnUpdateConversionLinearFeettometre)
	ON_COMMAND(ID_CONVERSION_LINEAR_FATHOMTOMETRE, OnConversionLinearFathomtometre)
	ON_UPDATE_COMMAND_UI(ID_CONVERSION_LINEAR_FATHOMTOMETRE, OnUpdateConversionLinearFathomtometre)
	ON_COMMAND(ID_CONVERSION_LINEAR_CHAINTOMETRE, OnConversionLinearChaintometre)
	ON_UPDATE_COMMAND_UI(ID_CONVERSION_LINEAR_CHAINTOMETRE, OnUpdateConversionLinearChaintometre)
	ON_COMMAND(ID_CONVERSION_AREA_SQUAREYARDTOSQUAREMETRE, OnConversionAreaSquareyardtosquaremetre)
	ON_UPDATE_COMMAND_UI(ID_CONVERSION_AREA_SQUAREYARDTOSQUAREMETRE, OnUpdateConversionAreaSquareyardtosquaremetre)
	ON_COMMAND(ID_CONVERSION_AREA_SQUAREMILETOSQUAREKILOMETRE, OnConversionAreaSquaremiletosquarekilometre)
	ON_UPDATE_COMMAND_UI(ID_CONVERSION_AREA_SQUAREMILETOSQUAREKILOMETRE, OnUpdateConversionAreaSquaremiletosquarekilometre)
	ON_COMMAND(ID_CONVERSION_AREA_SQUAREINCHESTOSQUARECENTIMETRE, OnConversionAreaSquareinchestosquarecentimetre)
	ON_UPDATE_COMMAND_UI(ID_CONVERSION_AREA_SQUAREINCHESTOSQUARECENTIMETRE, OnUpdateConversionAreaSquareinchestosquarecentimetre)
	ON_COMMAND(ID_CONVERSION_AREA_SQUAREFOOTTOSQUAREMETRE, OnConversionAreaSquarefoottosquaremetre)
	ON_UPDATE_COMMAND_UI(ID_CONVERSION_AREA_SQUAREFOOTTOSQUAREMETRE, OnUpdateConversionAreaSquarefoottosquaremetre)
	ON_COMMAND(ID_CONVERSION_AREA_SQUARECHAINTOSQUAREMETRE, OnConversionAreaSquarechaintosquaremetre)
	ON_UPDATE_COMMAND_UI(ID_CONVERSION_AREA_SQUARECHAINTOSQUAREMETRE, OnUpdateConversionAreaSquarechaintosquaremetre)
	ON_COMMAND(ID_CONVERSION_AREA_ROODTOSQUAREMETRE, OnConversionAreaRoodtosquaremetre)
	ON_UPDATE_COMMAND_UI(ID_CONVERSION_AREA_ROODTOSQUAREMETRE, OnUpdateConversionAreaRoodtosquaremetre)
	ON_COMMAND(ID_CONVERSION_AREA_ACRETOSQUAREMETRE, OnConversionAreaAcretosquaremetre)
	ON_UPDATE_COMMAND_UI(ID_CONVERSION_AREA_ACRETOSQUAREMETRE, OnUpdateConversionAreaAcretosquaremetre)
	ON_COMMAND(ID_CONVERSION_VOLUME_CUBICFEETTOMETRECUBE, OnConversionVolumeCubicfeettometrecube)
	ON_UPDATE_COMMAND_UI(ID_CONVERSION_VOLUME_CUBICFEETTOMETRECUBE, OnUpdateConversionVolumeCubicfeettometrecube)
	ON_COMMAND(ID_CONVERSION_VOLUME_CUBICINCHESTOCENTIMETRECUBE, OnConversionVolumeCubicinchestocentimetrecube)
	ON_UPDATE_COMMAND_UI(ID_CONVERSION_VOLUME_CUBICINCHESTOCENTIMETRECUBE, OnUpdateConversionVolumeCubicinchestocentimetrecube)
	ON_COMMAND(ID_CONVERSION_VOLUME_CUBICYARDTOMETRECUBE, OnConversionVolumeCubicyardtometrecube)
	ON_UPDATE_COMMAND_UI(ID_CONVERSION_VOLUME_CUBICYARDTOMETRECUBE, OnUpdateConversionVolumeCubicyardtometrecube)
	ON_COMMAND(ID_CONVERSION_VOLUME_GALLIONTOLITRE, OnConversionVolumeGalliontolitre)
	ON_UPDATE_COMMAND_UI(ID_CONVERSION_VOLUME_GALLIONTOLITRE, OnUpdateConversionVolumeGalliontolitre)
	ON_COMMAND(ID_CONVERSION_VOLUME_GALLIONTOMETRECUBE, OnConversionVolumeGalliontometrecube)
	ON_UPDATE_COMMAND_UI(ID_CONVERSION_VOLUME_GALLIONTOMETRECUBE, OnUpdateConversionVolumeGalliontometrecube)
	ON_BN_CLICKED(IDC_BUTTON_THIRD, OnButtonThird)
	ON_BN_CLICKED(IDC_BUTTON_FOURTH, OnButtonFourth)
	ON_BN_CLICKED(41, On41)
	ON_BN_CLICKED(43, On43)
	ON_COMMAND(ID_CORRECTIONS_SAG, OnCorrectionsSag)
	ON_COMMAND(ID_CORRECTIONS_MSL, OnCorrectionsMsl)
	ON_COMMAND(ID_CORRECTIONS_SLOPE, OnCorrectionsSlope)
	ON_COMMAND(ID_CORRECTIONS_STANDADIZATION, OnCorrectionsStandadization)
	ON_COMMAND(ID_CORRECTIONS_TEMPERATUE, OnCorrectionsTemperatue)
	ON_COMMAND(ID_CORRECTIONS_TENSION, OnCorrectionsTension)
	ON_COMMAND(ID_COMPLEX_MATRIXDETETMINANT, OnComplexMatrixdetetminant)
	ON_COMMAND(ID_COMPLEX_INVERSE, OnComplexInverse)
	ON_BN_CLICKED(IDC_BUTTON_MIN, OnButtonMin)
	ON_BN_CLICKED(IDC_BUTTON_MINC, OnButtonMinc)
	ON_BN_CLICKED(IDC_BUTTON_MOUT, OnButtonMout)
	ON_WM_HELPINFO()
	ON_WM_CONTEXTMENU()
	//}}AFX_MSG_MAP
	ON_BN_CLICKED(IDC_BUTTON_HELP, OnBnClickedHelp)
	ON_COMMAND(ID_CONVERSION_LINEAR_YARDTOMETRE, &CCalculator::OnConversionLinearYardtometre)
	ON_UPDATE_COMMAND_UI(ID_CONVERSION_LINEAR_YARDTOMETRE, &CCalculator::OnUpdateConversionLinearYardtometre)
	ON_COMMAND(ID_CONVERSION_ANGULAR, &CCalculator::OnConversionAngular)
		ON_COMMAND(ID_TRIANGLESOLUTIONS_INTERSECTION, &CCalculator::OnTrianglesolutionsIntersection)
		ON_COMMAND(ID_GEOMTOOLS_RESECTION, &CCalculator::OnGeomtoolsResection)
		ON_COMMAND(ID_GEOMTOOLS_INTERSECTION, &CCalculator::OnGeomtoolsIntersection)
		ON_COMMAND(ID_GEOMTOOLS_TRIANGLE, &CCalculator::OnGeomtoolsTriangle)
		ON_WM_MOUSEHOVER()
		ON_COMMAND(ID_GEOMTOOLS_HORIZONTALANGLEREDUCTION, &CCalculator::OnGeomtoolsHorizontalanglereduction)
		ON_WM_KEYDOWN()
		ON_BN_CLICKED(IDOK, &CCalculator::OnBnClickedOk)
		END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CCalculator message handlers

void CCalculator::OnCosine() 
{
	double v;
	Angular();
	v =m_dms.ator(m_Value);
	if(m_bInverse)
	{
//		if(m_Hyperbola)
//		v = acosh(v);
//		else
		v = acos(v);
	}
	else
	{
	if(m_Hyperbola)
		v = cosh(v);
		else
		v = cos(v);
	}
	m_Value.Format(_T("%f"),v);
	UpdateText();
	
}

void CCalculator::OnE() 
{
	m_Value.Format(_T("%12.10f"),PI);
	m_Value.TrimLeft();
	UpdateText();
}

void CCalculator::OnEquation() 
{
	// TODO: Add your control notification handler code here
	
}

void CCalculator::OnExponentiation() 
{
	double v = (s2d(m_Value));
//	if(m_bInverse)
//		;
//		v = exp(v);
//	else
		v = exp(v);

	m_Value.Format(_T("%f"), v);
	UpdateText();
	
}

void CCalculator::OnFactorial() 
{
	double s = 0.0, v = s2d(m_Value);
	for(double  i = v; i != 0; i--)
		s+=v*v;
	m_Value.Format(_T("%f"), s);
	UpdateText();
	
}

void CCalculator::OnInversex() 
{
	double v = 1.0 / s2d(m_Value);
	m_Value.Format(_T("%f"), v);
	UpdateText();
	
}



void CCalculator::OnLog() 
{
	double v = s2d(m_Value);
	if(m_bInverse)
		v = pow(10.0, v);
	else
		v = log10(v);

	m_Value.Format(_T("%f"), v);
	UpdateText();
	
}

void CCalculator::OnMatrixDeterminant() 
{
	// TODO: Add your control notification handler code here
	
}

void CCalculator::OnMatrixInverse() 
{
	// TODO: Add your control notification handler code here
	
}

void CCalculator::OnMeanSeaLevel() 
{
// m_firstValue  is length
// m_secondValue is altitude
	m_secondValue = s2d(m_MemValues[0]);
	m_firstValue=m_firstValue * EarthRadius/(EarthRadius + m_secondValue);
	m_Value.Format(_T("%f"), m_firstValue);
	UpdateText();
}

void CCalculator::OnMemorycancel() 
{
	m_memoryValue.Empty();
	
}

void CCalculator::OnMemoryplus() 
{
	double v;
	UpdateData();
	v = s2d(m_memoryValue) + s2d(m_Value);
	m_memoryValue.Format(_T("%f"),v);
}

void CCalculator::OnMemoryrecall() 
{
	m_Value = m_memoryValue;
	UpdateText();
}

void CCalculator::OnNatlog() 
{
	double v = s2d(m_Value);
//	if(m_bInverse)
//		;
//		v = pow(e, v);
//	else
		v = log(v);

	m_Value.Format(_T("%f"), v);
	UpdateText();
	
}


void CCalculator::OnPi() 
{
	m_Value.Format(_T("%33.30f"),PI);
	m_Value.TrimLeft();
	UpdateText();
}

void CCalculator::OnPowertwo() 
{
	m_firstValue = s2d(m_Value);
	double v = pow(m_firstValue, 2.0);
	m_Value.Format(_T("%f"), v);
	UpdateText();
	
}

void CCalculator::OnPowery() 
{
	if(m_MemValues.GetSize() < 1)
		return;
	double v = pow(m_firstValue, s2d(m_MemValues[0]));
	m_Value.Format(_T("%f"), v);
	UpdateText();
	
}

void CCalculator::OnRec2polar() 
{
	double v1, v;
	m_secondValue = s2d(m_MemValues[0]);
	if(m_bInverse)
	{
		v = sqrt(pow(m_firstValue, 2.0) + pow(m_secondValue, 2.0));
		v1 = tan(m_firstValue / m_secondValue);
		m_Value.Format(_T("%f < %f"), v, v1);
	}
	else
	{
		v = m_firstValue * sin(m_secondValue);
		v1 = m_firstValue * cos(m_secondValue);
		m_Value.Format(_T("x = %f, y = %f"), v, v1);
	}
	UpdateText();
	
}

void CCalculator::OnSag() 
{
	double v;
	m_secondValue = s2d(m_MemValues[0]);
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
	UpdateText();
	
}

void CCalculator::OnSine() 
{
	double v;
	Angular();
	v =m_dms.ator(m_Value);
	if(m_bInverse)
	{
	//	if(m_Hyperbola)
	//	v = asinh(v);
	//	else
		v = asin(v);
	}
	else
	{
	if(m_Hyperbola)
		v = sinh(v);
		else
		v = sin(v);
	}
	m_Value.Format(_T("%f"),v);
	UpdateText();
	
}

void CCalculator::OnSlopeDistance() 
{
	if(m_bInverse)
	{
		Angular();
		m_secondValue = m_dms.ator(m_MemValues[0]);
		m_firstValue=m_firstValue * cos(m_secondValue);
		m_Value.Format(_T("%f"), m_firstValue);
	}
	else
	{// first = distance, second = height differente 
		m_secondValue = s2d(m_MemValues[0]);
		m_firstValue=sqrt((m_firstValue - m_secondValue)*(m_firstValue + m_secondValue));
		m_Value.Format(_T("%f"), m_firstValue);
	}
	UpdateText();
}

void CCalculator::OnSquareRoot() 
{
	double v = s2d(m_Value);
	if(v < 0.0)
		return;
	m_Value.Format(_T("%f"), sqrt(v));
	UpdateText();
	
}

void CCalculator::OnStandadization() 
{
//	m_secondValue = s2d(m_Value);// coefficient
	// m_firstValue = measured length
	// m_MemValues[0] = actual tape length
	// m_MemValues[1] = nominal tape length
	m_firstValue = m_firstValue * (s2d(m_MemValues[0]) / s2d(m_MemValues[1]));
	UpdateText();
}

void CCalculator::OnTangent() 
{
	double v = 0.0;
	int i;
	switch(m_AngularSystem)
	{
	case 0://dms
		i = m_Value.Find(_T(" "));
		if(i != -1)
			m_Value.SetAt(i, 'd');

		i = m_Value.Find(_T(" "));
		if(i != -1)
			m_Value.SetAt(i, '\'');

		i = m_Value.Find(_T(" "));
		if(i != -1)
			m_Value.SetAt(i,'\"');
		break;
	case 1://radian
		i = m_Value.GetLength() - 1;
		if(i != -1)
			m_Value.SetAt(i, 'r');
		break;
	case 2://grad
		i = m_Value.GetLength() - 1;
		if(i != -1)
			m_Value.SetAt(i, 'g');
		break;
	}
	v =m_dms.ator(m_Value);
	if(m_bInverse)
	{
		v = atan(v);
	}
	else
	{
	if(m_Hyperbola)
		v = tanh(v);
		else
		v = tan(v);
	}
	m_Value.Format(_T("%f"),v);
	UpdateText();
}

void CCalculator::OnTemperature() 
{
	// m_firstValue = measured length
	// m_MemValues[0] = coefficient
	// m_MemValues[1] = field temperature
	// m_MemValues[2] = standard temperature
	m_firstValue+= m_firstValue * s2d(m_MemValues[0]) * (s2d(m_MemValues[1]) - s2d(m_MemValues[2]));
	UpdateText();
}

void CCalculator::OnRadian2dms() 
{
	int i = m_Value.GetLength() - 1;
	m_Value.SetAt(i, 'r');
	m_Value = m_dms.rtodms(s2d(m_Value));
	UpdateText();
}

void CCalculator::OnTension() 
{
	// m_firstValue = measured length
	// m_MemValues[1] = field tension
	// m_MemValues[2] = standard tension
	// m_MemValues[0] = cross-sectional area
	m_firstValue+= m_firstValue * (s2d(m_MemValues[1]) - s2d(m_MemValues[2])) / s2d(m_MemValues[0]) * SteelExpansionCoefficient;

	UpdateText();
}

void CCalculator::OnChangeCalEdit() 
{
	UpdateData();	
	// TODO: Add your control notification handler code here
	
}

void CCalculator::OnDmsRadio() 
{
	m_AngularSystem = 0;
	// TODO: Add your control notification handler code here
	
}
void CCalculator::OnRadianRadio() 
{
	m_AngularSystem = 1;
	
}

void CCalculator::OnGradRadio() 
{
	m_AngularSystem = 2;
	// TODO: Add your control notification handler code here
	
}


void CCalculator::OnDecRadio() 
{
	m_NumberSystem = 0;
	for(int i = 0; i < 6; i++)
		(CButton*)GetDlgItem(41 + i)->EnableWindow(FALSE);//A - F	
	
	for(int i = 0; i < 8; i++)
		(CButton*)GetDlgItem(32 + i)->EnableWindow(TRUE);//2 - 9	
	
	EnableFunctions();
}

void CCalculator::OnHexRadio() 
{
	m_NumberSystem = 1;
	int i;
	for( i = 0; i < 6; i++)
		(CButton*)GetDlgItem(41 + i)->EnableWindow(TRUE);//A - F	
	
	for(i = 0; i < 8; i++)
		(CButton*)GetDlgItem(32 + i)->EnableWindow(TRUE);//A - F	
	EnableFunctions(FALSE);
}
void CCalculator::OnOctRadio() 
{
	m_NumberSystem = 2;
	int i;
	for( i = 0; i < 6; i++)
		(CButton*)GetDlgItem(41 + i)->EnableWindow(FALSE);//A - F	

	for(i = 0; i < 7; i++)
		(CButton*)GetDlgItem(32 + i)->EnableWindow(TRUE);//A - F	
	
		(CButton*)GetDlgItem(39)->EnableWindow(FALSE);//9	
	EnableFunctions(FALSE);
	
}
void CCalculator::OnBinRadio() 
{
	m_NumberSystem = 3;
	int i;
	for( i = 0; i < 6; i++)
		(CButton*)GetDlgItem(41 + i)->EnableWindow(FALSE);//A - F	

	for(i = 0; i < 8; i++)
		(CButton*)GetDlgItem(32 + i)->EnableWindow(FALSE);//A - F	
	EnableFunctions(FALSE);
}


void CCalculator::OnHypCheck() 
{
	// TODO: Add your control notification handler code here
	m_Hyperbola = !m_Hyperbola;
	UpdateData(FALSE);
	
}

void CCalculator::OnInvCheck() 
{
	// TODO: Add your control notification handler code here
	m_bInverse = !m_bInverse;
	UpdateData(FALSE);
	
}
void CCalculator::On40() 
{
	
}

void CCalculator::On41() 
{
	if(m_bClean)
	{
		m_bClean = FALSE;
		m_Value.Empty();
	}
		m_Value+=_T("A");
		UpdateText();
	
}

void CCalculator::On42() 
{
	if(m_bClean)
	{
		m_bClean = FALSE;
		m_Value.Empty();
	}
		m_Value+=_T("B");
		UpdateText();
	
}

void CCalculator::On43() 
{
	if(m_bClean)
	{
		m_bClean = FALSE;
		m_Value.Empty();
	}
		m_Value+=_T("C");
		UpdateText();
	
}


void CCalculator::On44() 
{
	if(m_bClean)
	{
		m_bClean = FALSE;
		m_Value.Empty();
	}
	m_Value+=_T("D");
	UpdateText();
}

void CCalculator::On45() 
{
	if(m_bClean)
	{
		m_bClean = FALSE;
		m_Value.Empty();
	}
		m_Value+=_T("E");
		UpdateText();

}

void CCalculator::On46() 
{
	if(m_bClean)
	{
		m_bClean = FALSE;
		m_Value.Empty();
	}
		m_Value+=_T("F");
		UpdateText();
}



void CCalculator::On8() 
{//backspace
	int i = m_Value.GetLength() - 1;
	m_Value.Delete(i);
	UpdateText();
}

void CCalculator::On48() 
{
	
}


void CCalculator::On39() 
{
	if(m_bClean)
	{
		m_bClean = FALSE;
		m_Value.Empty();
	}
	m_Value+=_T("9");
	UpdateText();
	
}

void CCalculator::On38() 
{
	if(m_bClean)
	{
		m_bClean = FALSE;
		m_Value.Empty();
	}
	m_Value+=_T("8");
	UpdateText();
	
}

void CCalculator::On37() 
{
	if(m_bClean)
	{
		m_bClean = FALSE;
		m_Value.Empty();
	}
	m_Value+=_T("7");
	UpdateText();
	
}

void CCalculator::On36() 
{
	if(m_bClean)
	{
		m_bClean = FALSE;
		m_Value.Empty();
	}
	m_Value+=_T("6");
	UpdateText();
	
}

void CCalculator::On35() 
{
	if(m_bClean)
	{
		m_bClean = FALSE;
		m_Value.Empty();
	}
	m_Value+=_T("5");
	UpdateText();
	
}

void CCalculator::On34() 
{
	if(m_bClean)
	{
		m_bClean = FALSE;
		m_Value.Empty();
	}
	m_Value+=_T("4");
	UpdateText();
	
}

void CCalculator::On33() 
{
	if(m_bClean)
	{
		m_bClean = FALSE;
		m_Value.Empty();
	}
	m_Value+=_T("3");
	UpdateText();
	
}

void CCalculator::On32() 
{
	if(m_bClean)
	{
		m_bClean = FALSE;
		m_Value.Empty();
	}
	m_Value+=_T("2");
	UpdateText();
	
}

void CCalculator::On31() 
{
	if(m_bClean)
	{
		m_bClean = FALSE;
		m_Value.Empty();
	}
	m_Value+=_T("1");
	UpdateText();
	
}

void CCalculator::On30() 
{
	if(m_bClean)
	{
		m_bClean = FALSE;
		m_Value.Empty();
	}
	m_Value+=_T("0");
	UpdateText();
	
}

void CCalculator::OnContentCancel() 
{
	m_Value.Empty();
	UpdateText();
}

void CCalculator::On27() 
{
	m_Value.Empty();
	m_firstValue = 0.0;
//	m_bfirstValue = FALSE;
	m_secondValue = 0.0;
	m_operator = '+';
	UpdateText();
}

void CCalculator::On13() 
{
	m_operator = '=';
	Evaluate();
	UpdateText();
	
}


void CCalculator::On110() 
{
	m_Value+=_T(".");
	UpdateText();
	
}
void CCalculator::OnClosebracket() 
{
	// TODO: Add your control notification handler code here
	
}

void CCalculator::OnOpenbracket() 
{
	// TODO: Add your control notification handler code here
	
}

void CCalculator::OnPercent() 
{
	m_operator = '%';
	Evaluate();
//	m_firstValue = s2d(m_Value);
//	m_Value.Empty();
	UpdateText();
	
}


void CCalculator::On111() 
{
	m_operator = '/';
	Evaluate();
//	m_firstValue = s2d(m_Value);
//	m_Value.Empty();
	UpdateText();
	
}

void CCalculator::On109() 
{
	m_operator = '-';
	Evaluate();
//	m_firstValue = s2d(m_Value);
//	m_Value.Empty();
	UpdateText();
	
}

void CCalculator::On107() 
{
	m_operator = '+';
	Evaluate();
//	m_firstValue = s2d(m_Value);
//	m_Value.Empty();
	UpdateText();
	
}

void CCalculator::On106() 
{
	m_operator = '*';
	Evaluate();
//	m_firstValue = s2d(m_Value);
//	m_Value.Empty();
	UpdateText();
}


void CCalculator::OnUpdateCalEdit() 
{
	if(m_bClean)
	{
		UpdateData();	
		m_bClean = FALSE;
		m_ValueCtrl.SetSel(0, m_Value.GetLength());
		m_ValueCtrl.ReplaceSel(m_Value.Left(1));
	}
	else
        UpdateData();	
}

BOOL CCalculator::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	CheckDlgButton(IDC_DMS_RADIO, TRUE);	
	CheckDlgButton(IDC_DEC_RADIO, TRUE);
	OnDecRadio();

	TRACKMOUSEEVENT tme;
	tme.cbSize = sizeof(TRACKMOUSEEVENT);
	tme.dwFlags = TME_LEAVE || TME_HOVER || TME_QUERY;
	tme.hwndTrack = this->m_hWnd;
	tme.dwHoverTime = 500;
	::_TrackMouseEvent(&tme);
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}


void CCalculator::UpdateText()
{
	m_Value.TrimLeft();
	UpdateData(0);
	CPoint point;
	m_ValueCtrl.SetFocus();
	point.x = m_Value.GetLength();
	point.y = 0;
	m_ValueCtrl.SetCaretPos(point);

}

void CCalculator::OnConversionLinearMiletometre() 
{
	double v = s2d(m_Value);
	if(m_bInverse)
		v/= MILE_TO_METERS;
	else
		v*= MILE_TO_METERS;	 
	m_Value.Format(_T("%f"), v);
	UpdateText();
	
}

void CCalculator::OnUpdateConversionLinearMiletometre(CCmdUI* pCmdUI) 
{
	// TODO: Add your command update UI handler code here
	
}

void CCalculator::OnConversionLinearLinktometre() 
{
	double v = s2d(m_Value);
	if(m_bInverse)
		v/= LINK_TO_METERS;
	else
		v*= LINK_TO_METERS;	 
	m_Value.Format(_T("%f"), v);
	UpdateText();
	
}

void CCalculator::OnUpdateConversionLinearLinktometre(CCmdUI* pCmdUI) 
{
	// TODO: Add your command update UI handler code here
	
}

void CCalculator::OnConversionLinearInchestocentimetre() 
{
	double v = s2d(m_Value);
	if(m_bInverse)
		v/= INCH_TO_CENTIMETERS;
	else
		v*= INCH_TO_CENTIMETERS;	 
	m_Value.Format(_T("%f"), v);
	UpdateText();
	
}

void CCalculator::OnUpdateConversionLinearInchestocentimetre(CCmdUI* pCmdUI) 
{
	// TODO: Add your command update UI handler code here
	
}

void CCalculator::OnConversionLinearFurlongtokilometre() 
{
	double v = s2d(m_Value);
	if(m_bInverse)
		v/= FURLONG_TO_KILOMETER;
	else
		v*= FURLONG_TO_KILOMETER;	 
	m_Value.Format(_T("%f"), v);
	UpdateText();
	
}

void CCalculator::OnUpdateConversionLinearFurlongtokilometre(CCmdUI* pCmdUI) 
{
	// TODO: Add your command update UI handler code here
	
}

void CCalculator::OnConversionLinearFeettometre() 
{
	double v = s2d(m_Value);
	if(m_bInverse)
		v/= FEET_TO_METER;
	else
		v*= FEET_TO_METER;	 
	m_Value.Format(_T("%f"), v);
	UpdateText();
	
}

void CCalculator::OnUpdateConversionLinearFeettometre(CCmdUI* pCmdUI) 
{
	// TODO: Add your command update UI handler code here
	
}

void CCalculator::OnConversionLinearFathomtometre() 
{
	double v = s2d(m_Value);
	if(m_bInverse)
		v/= FATHOM_TO_METERS;
	else
		v*= FATHOM_TO_METERS;	 
	m_Value.Format(_T("%f"), v);
	UpdateText();
	
}

void CCalculator::OnUpdateConversionLinearFathomtometre(CCmdUI* pCmdUI) 
{
	// TODO: Add your command update UI handler code here
	
}

void CCalculator::OnConversionLinearChaintometre() 
{
	double v = s2d(m_Value);
	if(m_bInverse)
		v/= CHAIN_TO_METER;
	else
		v*= CHAIN_TO_METER;	 
	m_Value.Format(_T("%f"), v);
	UpdateText();
	
}

void CCalculator::OnUpdateConversionLinearChaintometre(CCmdUI* pCmdUI) 
{
	// TODO: Add your command update UI handler code here
	
}

void CCalculator::OnConversionAreaSquareyardtosquaremetre() 
{
	double v = s2d(m_Value);
	if(m_bInverse)
		v/= SQYARD_TO_SQMETER;
	else
		v*= SQYARD_TO_SQMETER;	 
	m_Value.Format(_T("%f"), v);
	UpdateText();
	
}

void CCalculator::OnUpdateConversionAreaSquareyardtosquaremetre(CCmdUI* pCmdUI) 
{
	// TODO: Add your command update UI handler code here
	
}
void CCalculator::OnConversionLinearYardtometre()
{
	double y = s2d(m_Value);
	if(m_bInverse)
		y/= YARD_TO_METERS;
	else
		y*= YARD_TO_METERS;	 
	m_Value.Format(_T("%f"), y);
	UpdateText();
}
void CCalculator::OnUpdateConversionLinearYardtometre(CCmdUI *pCmdUI)
{
	// TODO: Add your command update UI handler code here
}

void CCalculator::OnConversionAreaSquaremiletosquarekilometre() 
{
	double v = s2d(m_Value);
	if(m_bInverse)
		v/= SQMILE_TO_SQKILOMETERS;
	else
		v*= SQMILE_TO_SQKILOMETERS;	 
	m_Value.Format(_T("%f"), v);
	UpdateText();
	
}

void CCalculator::OnUpdateConversionAreaSquaremiletosquarekilometre(CCmdUI* pCmdUI) 
{
	// TODO: Add your command update UI handler code here
	
}

void CCalculator::OnConversionAreaSquareinchestosquarecentimetre() 
{
	double v = s2d(m_Value);
	if(m_bInverse)
		v/= SQINCH_TO_SQCENTIMETERS;
	else
		v*= SQINCH_TO_SQCENTIMETERS;	 
	m_Value.Format(_T("%f"), v);
	UpdateText();
	
}

void CCalculator::OnUpdateConversionAreaSquareinchestosquarecentimetre(CCmdUI* pCmdUI) 
{
	// TODO: Add your command update UI handler code here
	
}

void CCalculator::OnConversionAreaSquarefoottosquaremetre() 
{
	double v = s2d(m_Value);
	if(m_bInverse)
		v/= SQFOOT_TO_SQMETER;
	else
		v*= SQFOOT_TO_SQMETER;	 
	m_Value.Format(_T("%f"), v);
	UpdateText();
	
}

void CCalculator::OnUpdateConversionAreaSquarefoottosquaremetre(CCmdUI* pCmdUI) 
{
	// TODO: Add your command update UI handler code here
	
}

void CCalculator::OnConversionAreaSquarechaintosquaremetre() 
{
	double v = s2d(m_Value);
	if(m_bInverse)
		v/= SQCHAIN_TO_SQMETER;
	else
		v*= SQCHAIN_TO_SQMETER;	 
	m_Value.Format(_T("%f"), v);
	UpdateText();
	
}

void CCalculator::OnUpdateConversionAreaSquarechaintosquaremetre(CCmdUI* pCmdUI) 
{
	// TODO: Add your command update UI handler code here
	
}

void CCalculator::OnConversionAreaRoodtosquaremetre() 
{
	double v = s2d(m_Value);
	if(m_bInverse)
		v/= ROOD_TO_SQMETER;
	else
		v*= ROOD_TO_SQMETER;	 
	m_Value.Format(_T("%f"), v);
	UpdateText();
	
}

void CCalculator::OnUpdateConversionAreaRoodtosquaremetre(CCmdUI* pCmdUI) 
{
	// TODO: Add your command update UI handler code here
	
}

void CCalculator::OnConversionAreaAcretosquaremetre() 
{
	double v = s2d(m_Value);
	if(m_bInverse)
		v/= ACRE_TO_SQMETER;
	else
		v*= ACRE_TO_SQMETER;	 
	m_Value.Format(_T("%f"), v);
	UpdateText();
	
}

void CCalculator::OnUpdateConversionAreaAcretosquaremetre(CCmdUI* pCmdUI) 
{
	// TODO: Add your command update UI handler code here
	
}

void CCalculator::OnConversionVolumeCubicfeettometrecube() 
{
	double v = s2d(m_Value);
	if(m_bInverse)
		v/= CUBICFOOT_TO_METERCUBE;
	else
		v*= CUBICFOOT_TO_METERCUBE;	 
	m_Value.Format(_T("%f"), v);
	UpdateText();
	
}

void CCalculator::OnUpdateConversionVolumeCubicfeettometrecube(CCmdUI* pCmdUI) 
{
	// TODO: Add your command update UI handler code here
	
}

void CCalculator::OnConversionVolumeCubicinchestocentimetrecube() 
{
	double v = s2d(m_Value);
	if(m_bInverse)
		v/= CUBICINCH_TO_CMCUBE;
	else
		v*= CUBICINCH_TO_CMCUBE;	 
	m_Value.Format(_T("%f"), v);
	UpdateText();
}

void CCalculator::OnUpdateConversionVolumeCubicinchestocentimetrecube(CCmdUI* pCmdUI) 
{
	// TODO: Add your command update UI handler code here
	
}

void CCalculator::OnConversionVolumeCubicyardtometrecube() 
{
	double v = s2d(m_Value);
	if(m_bInverse)
		v/= CUBICYARD_TO_METERCUBE;
	else
		v*= CUBICYARD_TO_METERCUBE;	 
	m_Value.Format(_T("%f"), v);
	UpdateText();
	
}

void CCalculator::OnUpdateConversionVolumeCubicyardtometrecube(CCmdUI* pCmdUI) 
{
	// TODO: Add your command update UI handler code here
	
}

void CCalculator::OnConversionVolumeGalliontolitre() 
{
	double v = s2d(m_Value);
	if(m_bInverse)
		v/= GALLION_TO_LITRE;
	else
		v*= GALLION_TO_LITRE;	 
	m_Value.Format(_T("%f"), v);
	UpdateText();
	
}

void CCalculator::OnUpdateConversionVolumeGalliontolitre(CCmdUI* pCmdUI) 
{
	// TODO: Add your command update UI handler code here
	
}

void CCalculator::OnConversionVolumeGalliontometrecube() 
{
	double v = s2d(m_Value);
	if(m_bInverse)
		v/= GALLION_TO_METERCUBE;
	else
		v*= GALLION_TO_METERCUBE;	 
	m_Value.Format(_T("%f"), v);
	UpdateText();
	
}

void CCalculator::OnUpdateConversionVolumeGalliontometrecube(CCmdUI* pCmdUI) 
{
	// TODO: Add your command update UI handler code here
	
}

void CCalculator::Evaluate()
{
	double value = m_firstValue;
	m_secondValue = s2d(m_Value);
	switch(m_operator)
	{
	case '+':
		value+=m_secondValue;
		break;
	case '-':
		value-=m_secondValue;
		break;
	case '*':
		value*=m_secondValue;
		break;
	case '/':
		value/=m_secondValue;
		break;
	case '%':
		value*=100.0;
		break;
	case '=':
		value=m_secondValue;
		break;
	}
	m_firstValue = value;
	m_Value.Format(_T("%f"),value);
	m_Value.TrimLeft();
	UpdateText();
	m_bClean = TRUE;
}

void CCalculator::Angular()
{
	int i;
	switch(m_AngularSystem)
	{
	case 0://dms
		i = m_Value.Find(_T(" "));
		m_Value.SetAt(i, '°');

		i = m_Value.Find(_T(" "));
		m_Value.SetAt(i, '\'');

		i = m_Value.Find(_T(" "));
		m_Value.SetAt(i, '\"');
		break;
	case 1://radian
		i = m_Value.GetLength() - 1;
		m_Value.SetAt(i, 'r');
		break;
	case 2://grad
		i = m_Value.GetLength() - 1;
		m_Value.SetAt(i, 'g');
		break;
	}
}

void CCalculator::OnButtonThird() 
{
	m_thirdValue = s2d(m_Value);
	
}

void CCalculator::OnButtonFourth() 
{
	m_fourthValue = s2d(m_Value);
	
}



void CCalculator::EnableFunctions(BOOL flag)
{
	(CButton*)GetDlgItem(ID_COSINE)->EnableWindow(flag);
	(CButton*)GetDlgItem(ID_E)->EnableWindow(flag);
	(CButton*)GetDlgItem(ID_EQUATION)->EnableWindow(flag);
	(CButton*)GetDlgItem(ID_EXPONENTIATION)->EnableWindow(flag);
	(CButton*)GetDlgItem(ID_FACTORIAL)->EnableWindow(flag);
	(CButton*)GetDlgItem(ID_INVERSEX)->EnableWindow(flag);
	(CButton*)GetDlgItem(ID_LOG)->EnableWindow(flag);
	(CButton*)GetDlgItem(ID_MATRIX_DETERMINANT)->EnableWindow(flag);
	(CButton*)GetDlgItem(ID_MATRIX_INVERSE)->EnableWindow(flag);
	(CButton*)GetDlgItem(ID_MEAN_SEA_LEVEL)->EnableWindow(flag);
	(CButton*)GetDlgItem(ID_NATLOG)->EnableWindow(flag);
	(CButton*)GetDlgItem(ID_PERCENT)->EnableWindow(flag);
	(CButton*)GetDlgItem(ID_PI)->EnableWindow(flag);
	(CButton*)GetDlgItem(ID_POWERTWO)->EnableWindow(flag);
	(CButton*)GetDlgItem(ID_POWERY)->EnableWindow(flag);
	(CButton*)GetDlgItem(ID_RADIAN2DMS)->EnableWindow(flag);
	(CButton*)GetDlgItem(ID_REC2POLAR)->EnableWindow(flag);
	(CButton*)GetDlgItem(ID_SAG)->EnableWindow(flag);
	(CButton*)GetDlgItem(ID_SINE)->EnableWindow(flag);
	(CButton*)GetDlgItem(ID_SLOPE_DISTANCE)->EnableWindow(flag);
	(CButton*)GetDlgItem(ID_SQUARE_ROOT)->EnableWindow(flag);
	(CButton*)GetDlgItem(ID_STANDADIZATION)->EnableWindow(flag);
	(CButton*)GetDlgItem(ID_TANGENT)->EnableWindow(flag);
	(CButton*)GetDlgItem(ID_TEMPERATURE)->EnableWindow(flag);
	(CButton*)GetDlgItem(ID_TENSION)->EnableWindow(flag);

}

void CCalculator::OnCorrectionsSag() 
{
	if(m_MemValues.GetSize() < 2)
		return;
	double v;
	m_secondValue = s2d(m_MemValues[0]);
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
	UpdateText();
	
}

void CCalculator::OnCorrectionsMsl() 
{
// m_firstValue  is length
// m_secondValue is altitude
	if(m_MemValues.GetSize() < 1)
		return;
	m_secondValue = s2d(m_MemValues[0]);
	m_firstValue=m_firstValue * EarthRadius/(EarthRadius + m_secondValue);
	m_Value.Format(_T("%f"), m_firstValue);
	UpdateText();
	
}

void CCalculator::OnCorrectionsSlope() 
{
	if(m_MemValues.GetSize() < 1)
		return;
	if(m_bInverse)
	{
		Angular();
		m_secondValue = m_dms.ator(m_MemValues[0]);
		m_firstValue=m_firstValue * cos(m_secondValue);
		m_Value.Format(_T("%f"), m_firstValue);
	}
	else
	{// first = distance, second = height differente 
		m_secondValue = s2d(m_MemValues[0]);
		m_firstValue=sqrt((m_firstValue - m_secondValue)*(m_firstValue + m_secondValue));
		m_Value.Format(_T("%f"), m_firstValue);
	}
	UpdateText();
	
}

void CCalculator::OnCorrectionsStandadization() 
{
//	m_secondValue = s2d(m_Value);// coefficient
	// m_firstValue = measured length
	// m_MemValues[0] = actual tape length
	// m_MemValues[1] = nominal tape length
	if(m_MemValues.GetSize() < 1)
		return;
	m_firstValue = m_firstValue * (s2d(m_MemValues[0]) / s2d(m_MemValues[1]));
	UpdateText();
	
}

void CCalculator::OnCorrectionsTemperatue() 
{
	// m_firstValue = measured length
	// m_MemValues[0] = coefficient
	// m_MemValues[1] = field temperature
	// m_MemValues[2] = standard temperature
	if(m_MemValues.GetSize() < 3)
		return;
	m_firstValue+= m_firstValue * s2d(m_MemValues[0]) * (s2d(m_MemValues[1]) - s2d(m_MemValues[2]));
	UpdateText();
	
}

void CCalculator::OnCorrectionsTension() 
{
	// m_firstValue = measured length
	// m_MemValues[1] = field tension
	// m_MemValues[2] = standard tension
	// m_MemValues[0] = cross-sectional area
	if(m_MemValues.GetSize() < 2)
		return;
	m_firstValue+= m_firstValue * (s2d(m_MemValues[1]) - s2d(m_MemValues[2])) / s2d(m_MemValues[0]) * SteelExpansionCoefficient;

	UpdateText();
	
}

void CCalculator::OnComplexMatrixdetetminant() 
{
	// TODO: Add your command handler code here
	
}

void CCalculator::OnComplexInverse() 
{
	int i, N;
	if((N = m_MemValues.GetSize()) < 1)
		return;
	for( i = 0; i < N; i++)
		m_dValues[i] = s2d(m_MemValues[i]);
	MATINV(m_dValues);
	for(i = 0; i < N; i++)
		m_MemValues[i].Format(_T("%f"), m_dValues[i]);
	m_memIndex = 0;
	OnButtonMout();
	
}

void CCalculator::OnButtonMin() 
{
	UpdateText();
	m_MemValues.Add(m_Value);
	
}

void CCalculator::OnButtonMinc() 
{
	m_MemValues.SetSize(0);
	m_memIndex = 0;	
}

void CCalculator::OnButtonMout() 
{	

	if(!m_Value.IsEmpty())
		m_memIndex = s2i(m_Value) - 1;
	if(m_MemValues.GetSize() < m_memIndex)
		return;
	m_Value = m_MemValues[m_memIndex++];
	UpdateText();	
}

BOOL CCalculator::OnHelpInfo(HELPINFO* pHelpInfo) 
{
	try
	{
		if (pHelpInfo->iContextType == HELPINFO_WINDOW)
		{
			CString s = ((CTopoGraphicxGISApp*)AfxGetApp())->m_helpPath;
			s.Append(_T("::/hid_tools_Calculator.htm"));

			return ::HtmlHelp((HWND)pHelpInfo->hItemHandle, s,
				HH_TP_HELP_WM_HELP, NULL) != NULL;
		}
		return CDialog::OnHelpInfo(pHelpInfo);
	}
	catch (CException* e)
	{

		MessageBox(L"Help not available for object");
		return false;
	}
	return false;
}

void CCalculator::OnContextMenu(CWnd* pWnd, CPoint point) 
{
	if (pWnd == this)
	{
		MessageBox(L"You must right click a button item");
		return;
	}

	try
	{
		if (pWnd == NULL)
			return;
		CString s = ((CTopoGraphicxGISApp*)AfxGetApp())->m_helpPath;
		s.Append(_T("::/CalculatorContext.txt"));

		::HtmlHelp(pWnd->GetSafeHwnd(), s, HH_TP_HELP_CONTEXTMENU,	(DWORD)(LPVOID)helpArray);

	}
	catch (CException &e)
	{
		MessageBox(L"Help not available for object");
		return;
	}
	
}

void CCalculator::OnBnClickedHelp()
{
	try
	{
		CString s = ((CTopoGraphicxGISApp*)AfxGetApp())->m_helpPath;
		s.Append(_T("::/hid_tools_Calculator.htm"));
		::HtmlHelp(NULL, s, HH_DISPLAY_TOPIC,0);
	}
	catch (CException &e)
	{
		MessageBox(L"Help not available for topic");
		return;
	}
	// TODO: Add your control notification handler code here
}


void CCalculator::OnConversionAngular()
{
	CAngConvert ac;
	if(ac.DoModal() == IDOK)
	{
		CString m_strDms(_T("Dms:"));
		CString m_strDd(_T("Degrees:"));
		CString m_strRad(_T("Radian:"));
		CString m_strGrad(_T("Grad"));

		//m_Value = ac.m
		m_MemValues.RemoveAll();
		m_strDms.Append(ac.m_strDms);
		m_MemValues.Add(m_strDms);
		m_strDms.Append(ac.m_strDd);
		m_MemValues.Add(m_strDd);
		m_strDms.Append(ac.m_strRad);
		m_MemValues.Add(m_strRad);
		m_strDms.Append(ac.m_strGrad);
		m_MemValues.Add(m_strGrad);
	}
	m_Value = m_MemValues[0];
	UpdateText();
	// TODO: Add your command handler code here
}


void CCalculator::OnTrianglesolutionsIntersection()
{
	// TODO: Add your command handler code here
}


void CCalculator::OnGeomtoolsResection()
{
	CSatStation sth;
	CString s(_T(""));
	if (sth.DoModal() == IDOK)
	{
		m_MemValues.RemoveAll();
		s = _T("N:");
		s.Append(sth.m_Un);
		m_MemValues.Add(s);
		m_Value = s;
		s = _T("E:");
		s.Append(sth.m_Ue);
		m_MemValues.Add(s);
		UpdateText();

	}
}


void CCalculator::OnGeomtoolsIntersection()
{
	// TODO: Add your command handler code here
	CIntersection interSect;
	CString s = _T("");
	if (interSect.DoModal() == IDOK)
	{
		m_MemValues.RemoveAll();
		s = _T("N:");
		s.Append(interSect.m_Un);
		m_MemValues.Add(s);
		m_Value = s;
		s = _T("E:");
		s.Append(interSect.m_Ue);
		m_MemValues.Add(s);
		if (!interSect.m_Un2.IsEmpty())
		{
			s = _T("N:");
			s.Append(interSect.m_Un2);
			m_MemValues.Add(s);

		}
		if (!interSect.m_Ue2.IsEmpty())
		{
			s = _T("E:");
			s.Append(interSect.m_Ue2);
			m_MemValues.Add(s);

		}


		s = _T("DAtoU:");
		s.Append(interSect.m_DAtoU);
		m_MemValues.Add(s);
		s = _T("DBtoU:");
		s.Append(interSect.m_DBtoU);
		m_MemValues.Add(s);

		s = _T("BAtoU:");
		s.Append(interSect.m_BAtoU);
		m_MemValues.Add(s);
		s = _T("BBtoU:");
		s.Append(interSect.m_BBtoU);
		m_MemValues.Add(s);

		s = _T("AngleA:");
		s.Append(interSect.m_AngleA);
		m_MemValues.Add(s);
		s = _T("AngleB:");
		s.Append(interSect.m_AngleB);
		m_MemValues.Add(s);


		UpdateText();

	}
}


void CCalculator::OnGeomtoolsTriangle()
{
	CTriangleSolution triangle;
	if (triangle.DoModal() == IDOK)
	{
		m_MemValues.RemoveAll();
		m_MemValues.Add(d2s(triangle.m_SideA));
		m_MemValues.Add(d2s(triangle.m_SideB));
		m_MemValues.Add(d2s(triangle.m_SideC));
		m_MemValues.Add(triangle.m_AngleA);
		m_MemValues.Add(triangle.m_AngleB);
		m_MemValues.Add(triangle.m_AngleC);

		m_Value = m_MemValues[0];
		UpdateText();
	}
	// TODO: Add your command handler code here
}


void CCalculator::OnMouseHover(UINT nFlags, CPoint point)
{
	ScreenToClient(&point);
	CWnd* pChild = ChildWindowFromPoint(point, CWP_ALL);

	try
	{
		if (pChild == NULL)
			return;
		//			m_helpPath = Environment::CurrentDirectory + _T("\\HelpFiles\\TopoGraphicxGIS.chm");
		CString s = ((CTopoGraphicxGISApp*)AfxGetApp())->m_helpPath;
		s.Append(_T("::/CalculatorContext.txt"));

		::HtmlHelp(pChild->GetSafeHwnd(), s, HH_TP_HELP_CONTEXTMENU,
			(DWORD)(LPVOID)helpArray);

	}
	catch (CException &e)
	{
		MessageBox(L"Help not available for object");
		return;
	}
	// TODO: Add your message handler code here and/or call default
	CDialog::OnMouseHover(nFlags, point);
}



void CCalculator::OnGeomtoolsHorizontalanglereduction()
{
	CAngleReduction ar;
	if (ar.DoModal() == IDOK)
	{
		m_Value = ar.m_strMeasured;
		UpdateText();
	}
	// TODO: Add your command handler code here
}


void CCalculator::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	// TODO: Add your message handler code here and/or call default
	switch (nChar)
	{
	case VK_LEFT:
	case VK_RIGHT:
		break;
	case VK_UP:
	{
		if (m_memIndex < m_MemValues.GetSize() - 1)
		{
			m_Value = m_MemValues[m_memIndex++];

		}
		else
		{
			m_memIndex = 0;
			m_Value = m_MemValues[0];

		}

	}
		break;
	case VK_DOWN:
	{
		if (m_memIndex > 0)
		{
			m_Value = m_MemValues[m_memIndex--];

		}
		else
		{
			m_memIndex = 0;
			m_Value = m_MemValues[0];

		}

	}
	    break;
	default:
		break;
	}
	UpdateText();
	CDialog::OnKeyDown(nChar, nRepCnt, nFlags);
}


void CCalculator::OnBnClickedOk()
{
	UpdateText();
	CDialog::OnOK();
}
