// StarPrediction.cpp : implementation file
//

#include "stdafx.h"
#include "Resource.h"
#include "StarDirection.h"
#include "StarPrediction.h"
#include <cmath>
#include "tpms\tpms.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif
#include "TpSymbols.h"
#pragma warning(disable : 4244) 

/////////////////////////////////////////////////////////////////////////////
// CStarPrediction dialog


CStarPrediction::CStarPrediction(CWnd* pParent /*=NULL*/)
	: CDialog(CStarPrediction::IDD, pParent)
{
	m_bCurvature = FALSE;
	ObjDirection = -1;
	m_bNoCoordinates = TRUE;
	m_astro = NULL;
	m_StarFile = NULL;
	m_RecordLength = 0;
	m_Refraction = 0.0;
	m_Curvature = 0.0;
    m_EPOCH = STAR_EPOCH;
	//{{AFX_DATA_INIT(CStarPrediction)
	m_StaticPreds = _T("");
	m_DecEdit = _T("");
	m_PmdeEdit = _T("");
	m_PmraEdit = _T("");
	m_RaEdit = _T("");
	m_StarList = _T("");
	m_Heights = _T("");
	m_UTs = _T("");
	m_StaticHeights = _T("");
	m_StaticUTs = _T("");
	m_bChange1950 = FALSE;
	m_bUseEdit = FALSE;
	m_nStarNumber = 0;
	m_bCentralTime = FALSE;
	//}}AFX_DATA_INIT
}


void CStarPrediction::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CStarPrediction)
	DDX_Control(pDX, IDC_STATIC_CURVALUES, m_CurValuesCtrl);
	DDX_Control(pDX, IDC_EDIT_UTS, m_UTsCtrl);
	DDX_Control(pDX, IDC_EDIT_HEIGHTS, m_HeightsCtrl);
	DDX_Control(pDX, IDC_COMBO_STARLIST, m_StarListCtrl);
	DDX_Control(pDX, IDC_STATIC_RA, m_RaStaticCtrl);
	DDX_Control(pDX, IDC_STATIC_PMRA, m_PmraStaticCtrl);
	DDX_Control(pDX, IDC_STATIC_PMDE, m_PmdeStaticCtrl);
	DDX_Control(pDX, IDC_STATIC_EP1950, m_Ep1950StaticCtrl);
	DDX_Control(pDX, IDC_STATIC_DEC, m_DecStaticCtrl);
	DDX_Control(pDX, IDC_EDIT_RA, m_RaEditCtrl);
	DDX_Control(pDX, IDC_EDIT_PMRA, m_PmraEditCtrl);
	DDX_Control(pDX, IDC_EDIT_PMDE, m_PmdeEditCtrl);
	DDX_Control(pDX, IDC_EDIT_DEC, m_DecEditCtrl);
	DDX_Control(pDX, IDC_STATIC_PRED, m_StaticPredsCtrl);
	DDX_Text(pDX, IDC_STATIC_PRED, m_StaticPreds);
	DDX_Text(pDX, IDC_EDIT_DEC, m_DecEdit);
	DDX_Text(pDX, IDC_EDIT_PMDE, m_PmdeEdit);
	DDX_Text(pDX, IDC_EDIT_PMRA, m_PmraEdit);
	DDX_Text(pDX, IDC_EDIT_RA, m_RaEdit);
	DDX_CBString(pDX, IDC_COMBO_STARLIST, m_StarList);
	DDX_Text(pDX, IDC_EDIT_HEIGHTS, m_Heights);
	DDX_Text(pDX, IDC_EDIT_UTS, m_UTs);
	DDX_Text(pDX, IDC_STATIC_HEIGHTS, m_StaticHeights);
	DDX_Text(pDX, IDC_STATIC_UTS, m_StaticUTs);
	DDX_Check(pDX, IDC_CHECK_1950, m_bChange1950);
	DDX_Check(pDX, IDC_CHECK_USE, m_bUseEdit);
	DDX_Text(pDX, IDC_EDIT_STARNO, m_nStarNumber);
	DDX_Check(pDX, IDC_CHECK_APPLYCT, m_bCentralTime);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CStarPrediction, CDialog)
	//{{AFX_MSG_MAP(CStarPrediction)
	ON_EN_CHANGE(IDC_EDIT_PMDE, OnChangeEditPmde)
	ON_EN_CHANGE(IDC_EDIT_PMRA, OnChangeEditPmra)
	ON_EN_CHANGE(IDC_EDIT_RA, OnChangeEditRa)
	ON_EN_CHANGE(IDC_EDIT_DEC, OnChangeEditDec)
	ON_CBN_EDITCHANGE(IDC_COMBO_STARLIST, OnEditchangeComboStarlist)
	ON_CBN_SELCHANGE(IDC_COMBO_STARLIST, OnSelchangeComboStarlist)
	ON_EN_CHANGE(IDC_EDIT_UTS, OnChangeEditUTs)
	ON_EN_CHANGE(IDC_EDIT_HEIGHTS, OnChangeEditHeights)
	ON_BN_CLICKED(IDC_CHECK_1950, OnCheck1950)
	ON_BN_CLICKED(IDC_CHECK_USE, OnCheckUse)
	ON_EN_CHANGE(IDC_EDIT_STARNO, OnChangeEditStarno)
	ON_BN_CLICKED(IDC_CHECK_APPLYCT, OnCheckApplyct)
	ON_BN_CLICKED(IDC_CHECK_SETPARMS, OnCheckSetparms)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CStarPrediction message handlers
 void CStarPrediction::OnChangeEditDec() 
 {
 	UpdateData();
 	m_DE1950 = m_dms.ator(m_DecEdit);
 	ParmPolate();
 	if(!m_bNoCoordinates)
 		RAtoAZ();
 	SetPreds();
 }

void CStarPrediction::OnChangeEditPmde() 
{
	UpdateData();
	m_DEPM = s2d(m_PmdeEdit);
	ParmPolate();
	if(!m_bNoCoordinates)
		RAtoAZ();
	SetPreds();
}

void CStarPrediction::OnChangeEditPmra() 
{
	UpdateData();
	m_RAPM = s2d(m_PmraEdit);
	ParmPolate();
	if(!m_bNoCoordinates)
		RAtoAZ();
	SetPreds();
}

void CStarPrediction::OnChangeEditRa() 
{
	UpdateData();
	m_RA1950 = m_dms.ator(m_RaEdit);
	ParmPolate();
	if(!m_bNoCoordinates)
		RAtoAZ();
	SetPreds();
}

void CStarPrediction::OnEditchangeComboStarlist() 
{
	CString str;
	m_nStarNumber = m_StarListCtrl.FindString(-1,m_StarList);
	m_StarFile->Seek(m_nStarNumber*(m_RecordLength + 2), CFile::begin);

	if(m_StarFile->ReadString(str))
		GetParms(str);
	ParmPolate();
	if(!m_bNoCoordinates)
		RAtoAZ();
	SetPreds();
	
}

void CStarPrediction::OnSelchangeComboStarlist() 
{
	CString str;
	char buffer[100];
	m_nStarNumber = m_StarListCtrl.GetCurSel();
	m_StarListCtrl.GetLBText(m_nStarNumber, m_StarName);
	m_StarFile->Seek(m_nStarNumber*(m_RecordLength + 2), CFile::begin);

	if(m_StarFile->ReadString(LPTSTR(buffer), m_RecordLength + 2))
	{
		str=buffer;
		GetParms(str);
	}
	ParmPolate();
	if(!m_bNoCoordinates)
		RAtoAZ();
	SetPreds();
	
}
void CStarPrediction::OnChangeEditUTs() 
{
	UpdateData();
	
}

void CStarPrediction::OnChangeEditHeights() 
{
	UpdateData();
	StarDirection();
}

void CStarPrediction::OnCheckUse() 
{
	UpdateData();
	StarData();// get RA and Dec
	Celest();
	SetPreds();
	
}

void CStarPrediction::SetData(CString& heights, CString& uts)
{
	m_Heights = heights;
	m_UTs = uts;
	
}

void CStarPrediction::Celest()
{// Note Right Ascention and Declination must come in here
// in radians.
    BOOL pickedRA, theobj;
	char buffer[100];	
	CString str;
	double RIGHTAZ, DECLINA, ewRAdelta, decChange = 1.0;
	int nRA, nBegin, nMid, nLast, nObject;
    nRA = int(m_RAObj * RADIAN_TO_DEGREE / 15.0);
    nBegin = m_ira[nRA];
    nLast = m_ira[nRA+1];
	nObject = nMid = (nBegin +nLast) / 2;

	theobj = FALSE;
	RIGHTAZ = m_RAObj;// keep the right ascension
	DECLINA = m_DECLObj;// keep the declination
	pickedRA = FALSE;

	while(!theobj)
	{

	  m_StarFile->Seek(nMid*(m_RecordLength + 2), CFile::begin);
      m_StarFile->ReadString(LPTSTR(buffer), m_RecordLength + 2);// re-read actual data
	  str = buffer;
  	  GetParms(str);
	  ParmPolate();

	  ewRAdelta = m_RAObj-RIGHTAZ;

  	  if(!pickedRA)
		{
			if(ewRAdelta > 0.0)//m_RAObj > RIGHTAZ)
				nLast = nMid; 
			else if(ewRAdelta < 0.0)//m_RAObj < RIGHTAZ)
				nBegin = nMid;
			else
			{
			pickedRA = TRUE;
			nObject = nMid;
			theobj = TRUE;
			}

	 	  nMid = (nBegin + nLast)/2;
			if(nObject == nMid)
			{
			theobj = TRUE;
			pickedRA = TRUE;
			}
		}
	  SetPreds();
	  nObject = nMid;
     }
// fine tune search by declination
	 nBegin = nObject - 5;
	 nLast = nObject + 5;
	for(int i = nBegin; i <= nLast; i++)
	{
	  m_StarFile->Seek(i*(m_RecordLength + 2), CFile::begin);
      m_StarFile->ReadString(LPTSTR(buffer), m_RecordLength + 2);// re-read actual data
	  str = buffer;
  	  GetParms(str);
	  ParmPolate();
	  SetPreds();
	  if(fabs(DECLINA - m_DECLObj) < decChange)
	  {
	  decChange = fabs(DECLINA - m_DECLObj);
	  nObject = i;
	  }
	}
	
	  m_StarFile->Seek(nObject*(m_RecordLength + 2), CFile::begin);
      m_StarFile->ReadString(LPTSTR(buffer), m_RecordLength + 2);// re-read actual data
	  str = buffer;
  	  GetParms(str);
	  ParmPolate();
	  SetPreds();
	if(!m_bNoCoordinates)
		RAtoAZ();

	    return;// finished prediction,now return

}

void CStarPrediction::SetPreds()
{
	CString str, str2;
    Q60ToHms(m_UT, str2);
	str.Format(IDS_STARPARMS2,m_day, m_month, m_year, str2);//UT
    m_StaticPreds=str;

	str.Format(IDS_STARPREDS1, m_StarName);
    m_StaticPreds+=str;
    str.Format(IDS_STARPREDS2,m_FK4No);
	m_nStarNumber = m_FK4No;
	m_StaticPreds+=str;

      if(m_SALSNo > 1 || m_SALSNo <= 650)
	  {
		str.Format(IDS_STARPREDS3,m_SALSNo);
		m_StaticPreds+=str;
	  }
      else if(m_SALSNo == -2)
	  {
      str.Format(IDS_STARPREDS4);
	  m_StaticPreds+=str;
	  }
      else if(m_SALSNo == -1)
	  {
      str.Format(IDS_STARPREDS5);
	  m_StaticPreds+=str;
      }

    str.Format(IDS_STARPARMS1,m_SMGTD, m_SSPCT);//magnitude
	m_StaticPreds+=str;

    Q60ToHms(m_DECLObj*RADIAN_TO_DEGREE, str2, TRUE);
	str.Format(IDS_STARPARMS3,str2);//declination
	m_StaticPreds+=str;

    Q60ToHms(m_RAObj*RADIAN_TO_DEGREE/15.0, str2);
	str.Format(IDS_STARPARMS4,str2);//right ascension
	m_StaticPreds+=str;


    if(!m_bNoCoordinates)
	{
		Q60ToHms(m_AzimObj*RADIAN_TO_DEGREE, str2, TRUE);
		str.Format(IDS_STARPARMS5,str2);//azimuth
		m_StaticPreds+=str;

		Q60ToHms(m_AltObj*RADIAN_TO_DEGREE, str2, TRUE);
		str.Format(IDS_STARPARMS6,str2);//altitude
		m_StaticPreds+=str;
	}

	UpdateData(FALSE);// update static control

}

BOOL CStarPrediction::ReadStar()
{
// FILE must contain:
//             RA1950  hour.minute second
//             DE1950  degree.minute second
//             FK4No
//             SALSNo number in star almanac for land surveyor
//             SMGTD  spectral magnitude of star
//             SSPCT  spectral identity of star
//             RAPM   proper motion in m_RA in time second
//             DEPM  proper motion in DEC in arc second
   CString starfile, str;

// read star names to memory

   m_ira[0]=0;
   int LL=0;
   starfile = "Star.dat";
   UINT thisOpenFlag = CFile::modeRead | CFile::shareDenyNone | CFile::typeText;
   try
	{
	m_StarFile = new CStdioFile(starfile, thisOpenFlag );
   
	// beging to process the file data
	for(int i = 0; i < NOSTAR; i++)
	{
	if(m_StarFile->ReadString(str))
		{
			GetParms(str);
			m_nStars = m_StarListCtrl.AddString(m_StarName);
			if(int(m_RA1950) > LL)
				m_ira[++LL] = i;
		}
	}

	if(!str.IsEmpty())
		m_RecordLength = str.GetLength();
	return TRUE;
	}
	catch (CFileException* e)
	{
	#ifdef _DEBUG
	afxDump << "File could not be opened" << e->m_cause << "\n";
	#endif
	}
	
	return FALSE;
}

void CStarPrediction::GetParms(CString str)
{
	CString vstr;
	str.Replace(_T("\n"),_T(""));
	str.Replace(_T("\r"),_T(""));
	
	str.TrimLeft();
	int index = 20;// first 20 chars is object name
	m_StarList = m_StarName = str.Left(index);
	str = str.Right(str.GetLength() - index);

	str.TrimLeft();
	index = str.Find(_T(" "));
    vstr = str.Left(index);
	m_FK4No = s2i(vstr);// number in FK4 catalogue
	str = str.Right(str.GetLength() - index);

	str.TrimLeft();
	index = str.Find(_T(" "));
    vstr = str.Left(index);
	m_SMGTD = float(s2d(vstr));// star magnitude
	str = str.Right(str.GetLength() - index);

	str.TrimLeft();
	index = str.Find(_T(" "));
    vstr = str.Left(index);
	m_SSPCT = vstr;// spectra type
	str = str.Right(str.GetLength() - index);

    str.TrimLeft();
	index = str.Find(_T(" "));
	m_RaEdit = vstr = str.Left(index);
	m_RA1950 = m_dms.addmstor(vstr);// m_RA of star at E1950.0 in hours
	str = str.Right(str.GetLength() - index);

	str.TrimLeft();
	index = str.Find(_T(" "));
	m_PmraEdit = vstr = str.Left(index);
	m_RAPM = s2d(vstr);// proper motion in m_RA
	str = str.Right(str.GetLength() - index);

    str.TrimLeft();
	index = str.Find(_T(" "));
	m_DecEdit = vstr = str.Left(index);
	m_DE1950 = m_dms.addmstor(vstr);// declination of star at E1950.0 in degrees
    str = str.Right(str.GetLength() - index);

	str.TrimLeft();
	index = str.Find(_T(" "));
	m_PmdeEdit = vstr = str.Left(index);
    m_DEPM = s2d(vstr);// proper motion in declination
	str = str.Right(str.GetLength() - index);
	
	str.TrimLeft();
	index = str.Find(_T(" "));
	vstr = str.Left(index);
    m_RADVEL = s2i(vstr);// velocity of radiation
	str = str.Right(str.GetLength() - index);

	str.TrimLeft();
	index = str.Find(_T(" "));
	vstr = str.Left(index);
	m_SPECTYP = s2i(vstr);//  
	str = str.Right(str.GetLength() - index);

	str.TrimLeft();
	m_SALSNo = s2i(str);// number of star in Star Almanac 
	Open1950Window(TRUE);// for updating
	UpdateData(FALSE);
	Open1950Window();// close window

}

void CStarPrediction::eTerms(double& eR, double& eD, double& Ws, double& EP, double& RA, double& DEC)
{
//      subroutine eterm(eR,eD,Ws,EP,RA,DEC)
      double DC,DD,cp,dp,c,d,RHO;
      RHO = 206264.8064;
      DC=0.016726*20.4958*cos(Ws)*cos(EP)/RHO;
      DD=0.016726*20.4958*sin(Ws)/RHO;
      c=cos(RA)/cos(DEC);
      d=sin(RA)/cos(DEC);
      cp=tan(EP)*cos(DEC)-sin(RA)*sin(DEC);
      dp=cos(RA)*sin(DEC);
      eR=c*DC+d*DD;
      eD=cp*DC+dp*DD;
}

BOOL CStarPrediction::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	m_StaticHeights.Format(IDS_OBJECT_HEIGHTS);
	m_StaticUTs.Format(IDS_OBJECT_TIMES);
	CheckDlgButton(IDC_CHECK_1950, m_bChange1950);
	CheckDlgButton(IDC_CHECK_USE, m_bUseEdit);
	CheckDlgButton(IDC_CHECK_APPLYCT, m_bCentralTime);
	m_ira.SetSize(24);
	ReadStar();// open star file
	m_StarListCtrl.SetCurSel(0L);
	UpdateData();
	OnSelchangeComboStarlist();
	// TODO: Add extra initialization here
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CStarPrediction::farg(double& W, double& Lm, double& Ls, double& Ws, double& Wm)
{
//Compute nutation parameters
      double F, lp, d0, d, d2,d3, cD,l,p2;
      p2= 2.0*PI;
	  d0 = m_jc;// julian centuries
      d = m_jc/10000.0;
	  d2 = pow(d,2.0);
	  d3 = pow(d,3.0);
      l = 296.104608+13.0649924465*d0+6.89E-4*d2+2.95E-7*d3;
      lp = 358.475833+ 0.9856002669*d0-1.12E-5*d2-6.8E-8*d3;
      F = 11.250889+13.2293504490*d0-2.407E-4*d2-7.0E-9*d3;
      cD = 350.737486+12.1907491914*d0-1.076E-4*d2+3.9E-8*d3;
      W = 259.183275- 0.0529539222*d0+1.557E-4*d2+4.6E-8*d3;

      l=fmod(l*DEGREE_TO_RADIAN,p2);
      lp=fmod(lp*DEGREE_TO_RADIAN,p2);
      F=fmod(F*DEGREE_TO_RADIAN,p2);
      cD=fmod(cD*DEGREE_TO_RADIAN,p2);

      W=fmod(W*DEGREE_TO_RADIAN,p2);
      Wm=fmod(F-l,p2);
      Ls=fmod(F+W-cD,p2);
      Ws=fmod(Ls-lp,p2);
      Lm=fmod(F+W,p2);
}

double CStarPrediction::nudx(double &W, double &Lm, double &Ls, double &Ws, double &Wm, double &t)
{
//Compute nutation parameters
   double DX;
// 1st 16 terms(1 to 16)
   DX=-(17.2327+0.01737*t)*sin(W)+(0.2088+0.00002*t)*sin(2.0*W)+
      0.0045*sin(2.0*Wm+W)+0.0010*sin(-2.0*Wm)-0.0004*sin(2.0*Ws-W)
      -0.0003*sin(2.0*(Wm+W))-0.0002*sin(Ws-Wm-W)-(1.2729+0.00013*t)
      *sin(2.0*Ls)+(0.1261-0.00031*t)*sin(Ls-Ws)-(0.0497-0.00012*t)*
      sin(3*Ls-Ws)+(0.0214-0.00005*t)*sin(Lm+Ws)+(0.0124+0.00001*t)*
      sin(2.0*Ls-W)+0.0045*sin(2.0*(Ls-W-Wm))-0.0021*sin(2.0*(Ls-W))+
      (0.0016-0.00001*t)*sin(2.0*(Ls-Ws))-0.0015*sin(Ls-Ws+W);
// 2nd 16 terms (17 to 33)
     DX=DX-(0.0015-0.00001*t)*sin(4.0*Ls-2.0*Wm)-0.0010*sin(-Ls+Ws+W
        )-0.0005*sin(3.0*W+2.0*(Wm-Ls))-0.0005*sin(Ws-W+Ls)+0.0004*sin(
        2.0*Ls-W-2.0*Wm)+0.0003*sin(3.0*Ls-Ws-W)-0.0003*sin(-W-Wm+Ls)-
        (0.2037+0.00002*t)*sin(2.0*Lm)+(0.0675+0.00001*t)*sin(Lm-W-Wm)-
        (0.0342+0.00004*t)*sin(2.0*Lm-W)-0.0261*sin(3.0*Lm-W-Wm)-
        0.0149*sin(2.0*Ls-W-Wm-Lm)+0.0114*sin(Lm+W+Wm)+0.0060*sin(2.0
        *(Lm-Ls))+0.0058*sin(Lm-Wm)-0.0057*sin(2.0*W-Lm-Wm)-0.0052*
        sin(W+Wm-Lm-2.0*Ls);
// 3nd 16 terms (34 to 50)
     DX=DX-0.0044*sin(3.0*Lm-Wm-2.0*W)-0.0032*sin(-2.0*Ls)+0.0028*
        sin(2.0*(Lm-W-Wm))+0.0026*sin(Lm-W-Wm+2.0*Ls)-0.0026*sin(4.0*Lm
        -2.0*(W+Wm))+0.0025*sin(2.0*(Lm-W))+0.0019*sin(Wm+Lm)+0.0014*
        sin(2.0*W-Wm+Lm-2.0*Ls)-0.0013*sin(2.0*Ls-Wm-Lm)-0.0009*sin(Wm+
        3.0*Lm-2.0*Ls)-0.0007*sin(3.0*Ls-Lm-W-Ws-Wm)+0.0007*sin(Ls-Ws+
        2.0*Lm)+0.0006*sin(3.0*Lm-Wm-W-2.0*Ls)-0.0006*sin(2.0*(Lm-Ls)+W)
        -0.0006*sin(2.0*Lm-Ls+Ws)-0.0006*sin(5.0*Lm-W-Wm-2.0*Ls)+0.0006*
        sin(2.0*(Lm-W-Wm+Ls));
// 4nd 16 terms (51 to 60)
     DX=DX-0.0005*sin(W+2.0*(Ls-Lm))-0.0005*sin(4.0*Lm-W-2.0*Ls)+
        0.0005*sin(2.0*(Ls-W)+Lm-Wm)-0.0004*sin(Lm-Ls)-0.0004*sin(3.0
        *Ls-Ws-2.0*Lm)+0.0004*sin(Lm-W-Wm-Ls+Ws)+0.0004*sin(W-Wm-Lm)-
        0.0004*sin(4.0*Lm-3.0*W-2.0*Wm)+0.0003*sin(3.0*(Lm-W)-Wm)-0.0003
        *sin(Lm-W-Wm+Ls-Ws)-0.0003*sin(3.0*Lm-W-Wm-Ls+Ws)-0.0002*sin(3.0
        *W-2.0*(Wm-Lm))-0.0002*sin(2.0*Ls-Lm+Wm)+0.0002*sin(2.0*(
        Lm-Wm)-W)-0.0002*sin(3.0*(Lm-Ls)+Ws+Wm+W)-0.0002*sin(4.0*Lm-3.0*
        Ls+Ws)-0.0002*sin(Lm-Wm+W)+0.0002*sin(3.0*Lm-Wm+Ls-Ws-2.0*W)-
        0.0002*sin(5.0*Lm-4.0*W-3.0*Wm);

      return DX;

}

double CStarPrediction::nude(double& W, double& Lm, double& Ls, double& Ws, double& Wm, double& t)
{
//Compute nutation parameters
// 1st 16 terms(1 to 16)
	double DE;
      DE =(9.21+0.0009*t)*cos(W)+(-0.0904+0.00004*t)*cos(2.0*W)-0.0024
     *cos(2.0*Wm+W)+0.0002*cos(2.0*Ws-W)+0.0002*cos(2.0*(Wm+W))+
     (0.5522-0.00029*t)*cos(2.0*Ls)+(0.0216-0.00006*t)*cos(3*Ls-Ws)
     +(-0.0093+0.00003*t)*cos(Ls+Ws)-0.0066*cos(2.0*Ls-W)+0.0008*
     cos(Ls-Ws+W);
// 2nd 16 terms (17 to 33)
      DE+=0.0007*cos(4.0*Ls-2.0*Wm)+0.0005*cos(-Ls+Ws+W)+0.0003*cos
     (3.0*W+2.0*Wm-2.0*Ls)+0.0003*cos(Ws-W+Ls)-0.0002*cos(2.0*Ls-W-2.0
     *Wm)-0.0002*cos(3.0*Ls-Ws-W)+(0.0884-0.00005*t)*cos(2.0*Lm)+
     0.0183*cos(2.0*Lm-W)+(0.0113-0.00001*t)*cos(3.0*Lm-W-Wm)-
     0.0050*cos(Lm+W+Wm)-0.00031*cos(Lm-Wm)+0.0030*cos(2.0*W-Lm-Wm)+
     0.0022*cos(W+Wm-Lm-2.0*Ls);
// 3nd 16 terms (34 to 50)
      DE+=0.0023*cos(3.0*Lm-Wm-2.0*W)+0.0014*cos(-2.0*Ls)-.0011*cos
     (Lm-W-Wm+2.0*Ls)+0.00011*cos(4.0*Lm-2.0*(W+Wm))-0.0010*cos(Wm+Lm
     )-0.0007*cos(2.0*W-Wm+Lm-2.0*Ls)+0.0007*cos(2.0*Ls-Wm-Lm)+0.0005
     *cos(Wm+3.0*Lm-2.0*Ls)-0.0003*cos(Ls-Ws+2.0*Lm)+0.0003*cos(2.0*
     (Lm-Ls)+W)+0.0003*cos(2.0*Lm-Ls+Ws)+0.0003*cos(5.0*Lm-W-Wm-2.0*Ls)
     -0.0002*cos(2.0*(Lm-W-Wm+Ls));
// 4nd 16 terms (51 to 50)
      DE+=0.0003*cos(W+2.0*(Ls-Lm))+0.0003*cos(4.0*Lm-W-2.0*Ls)
      -0.0003*cos(2.0*(Ls-W)+Lm-Wm)+0.0002*cos(4.0*Lm-3.0*W-2.0*Wm);
      return DE;

}

void CStarPrediction::ParmPolate()
{
	double eR, eD, EP, ET, de, dx, W, Ws, Wm, Lm, Ls;
    double t,t0,tc,C0,Z,tt;
	double Uoa,Uod,u,Wo,ut,Sut,Cut;
    double SD, CD, SR, CR, C, D;
    int l, i, j, n;
	double DMT[3];
    double CF[3][3];
    double NM[3][3];
    double PM[3][3];
    double AV[3];
    double DM1950[3];
    double DN1950[3][3];
    double R1[3][3];
    double R2[3][3];
    double R3[3][3];
	double* pa;
    
// compute the mean direction cosine of star at epoch, referred to the
// mean equator and equinox at 1950.0,equation 3.16
    m_jc = JC();//julian centuries from 1900
	m_da = sadays();
    farg(W,Lm,Ls,Ws,Wm);
    dx = nudx(W,Lm,Ls,Ws,Wm,m_jc);
    de = nude(W,Lm,Ls,Ws,Wm,m_jc);
// t is in tropical centuries from 1900
   tc = (m_da - 1900.0)/100.0;
   EP = 84428.26-46.845*tc-0.0059*pow(tc, 2.0)+0.00181*pow(tc, 3.0);
   ET = (EP+de)*SECOND_TO_RADIAN;
   de*=SECOND_TO_RADIAN;
   EP*=SECOND_TO_RADIAN;
   m_RA1950*=15.0*DEGREE_TO_RADIAN;// convert hours to circlar radian
   m_DE1950*=DEGREE_TO_RADIAN;
   eTerms(eR,eD,Ws,EP,m_RA1950,m_DE1950);
   m_DE1950 -=eD;
   m_RA1950 -=eR;
// effect of polar motion
   SD = sin(m_DE1950);
   CD = cos(m_DE1950);
   SR = sin(m_RA1950);
   CR = cos(m_RA1950);
   Uoa = m_RAPM*0.15;
   Uod = m_DEPM/10.0;
   u = sqrt( pow(Uoa*CD,2.0)+Uod*Uod);
   Wo = asin(Uoa*CD/u);
//   t = m_da-m_EPOCH;
   ut = u*(m_da - m_EPOCH)*SECOND_TO_RADIAN;
   Sut = sin(ut);
   Cut = cos(ut);
   AV[0]=-cos(Wo)*Sut;
   AV[1]= sin(Wo)*Sut;
   AV[2]= Cut;
   DN1950[0][0] = SD*CR;
   DN1950[0][1] = -SR;
   DN1950[0][2] = CD*CR;
   DN1950[1][0] = SD*SR;
   DN1950[1][1] = CR;
   DN1950[1][2] = CD*SR;
   DN1950[2][0] = -CD;
   DN1950[2][1] = 0.0;
   DN1950[2][2] = SD;
  //   MATM(DN1950,AV,DM1950,3,3,1);
   for(int l = 0; l < 3; l++)//DO 1 L=1,K
   {
		DM1950[l]=0.0;
		for(n = 0; n < 3; n++)//DO 1 N=1,J
			DM1950[l]+=DN1950[l][n]*AV[n];
	}
//compute the effect of precession,equation 4.1
   t0 = (m_EPOCH-1900.0)/100.0;
   t = m_jc - 0.5;
//    Use these three formulae for general catalogue epoch
   C0 = ((2304.250+1.396*t0)*t+0.302*t*t+0.018*pow(t,3.0))*SECOND_TO_RADIAN;
   Z = C0+(0.791*t*t+0.001*pow(t,3.0))*SECOND_TO_RADIAN;
   tt = ((2004.682-0.853*t0)*t-0.426*t*t-0.042*pow(t,3.0))*SECOND_TO_RADIAN;
// Compute the rotational matrices for equation 4.4 using equations 3.18 and 3.19
	  pa = &R3[0][0];
   MR3(-Z,pa);
	  pa = &R2[0][0];
   MR2(tt,pa);
	  pa = &R1[0][0];
   MR3(-C0,pa);
//Compute precessional matrix PM equation 4.4
//   MATM3(R3,R2,R1,PM,3);
	  double E[3][3];
	  for(i = 0; i < 3; i++)//DO 1 I=1,M
		for(j = 0; j < 3; j++)//DO 1 J=1,M
		{
			E[i][j]=0.0;
			for(n = 0; n < 3; n++)// DO 1 N=1,M
				E[i][j]+=R3[i][n]*R2[n][j];
		}

		for(i = 0; i < 3; i++)//DO 2 I=1,M
			for(j = 0; j < 3; j++)//DO 2 J=1,M
			{
				PM[i][j]=0.0;
				for(n = 0; n < 3; n++)//DO 2 N=1,M
					PM[i][j]+=E[i][n]*R1[n][j];
			}

//Compute the necessary rotation matrices from equations 3.17 and 3.19
	pa = &R1[0][0];
   MR1(-ET,pa);
	  pa = &R3[0][0];
   MR3(-dx*SECOND_TO_RADIAN,pa);
	  pa = &R2[0][0];
   MR1(EP,pa);
//Compute the nutation matrix as in equation 4.26
//   MATM3(R1,R3,R2,NM,3);
	  for(i = 0; i < 3; i++)//DO 1 I=1,M
		for(j = 0; j < 3; j++)//DO 1 J=1,M
		{
			E[i][j]=0.0;
			for(n = 0; n < 3; n++)// DO 1 N=1,M
				E[i][j]+=R1[i][n]*R3[n][j];
		}

		for(i = 0; i < 3; i++)//DO 2 I=1,M
			for(j = 0; j < 3; j++)//DO 2 J=1,M
			{
				NM[i][j]=0.0;
				for(n = 0; n < 3; n++)//DO 2 N=1,M
					NM[i][j]+=E[i][n]*R2[n][j];
			}
//Compute the true direction numbers of the star at epoch T,reffered to the
// true equator and equinox at epoch T
//   MATM(NM,PM,CF,3,3,3);
		for(i = 0; i < 3; i++)//DO 2 I=1,M
			for(j = 0; j < 3; j++)//DO 2 J=1,M
			{
				CF[i][j]=0.0;
				for(n = 0; n < 3; n++)//DO 2 N=1,M
					CF[i][j]+=NM[i][n]*PM[n][j];
			}
//   pMATM(CF,DM1950,DMT,3,3,1);
    for(l = 0; l < 3; l++)//DO 1 L=1,K
	{
		DMT[l]=0.0;
		for(n = 0; n < 3; n++)//DO 1 N=1,J
			DMT[l]+=CF[l][n]*DM1950[n];
	}
// compute physical effects
   D=-20.4958*sin(Ls)*SECOND_TO_RADIAN;
   C=-20.4958*cos(EP)*cos(Ls)*SECOND_TO_RADIAN;

   DMT[0]-=D;
   DMT[1]+=C;
   DMT[2]+=C*tan(EP);


   m_RAObj = atan(DMT[1] / DMT[0]);
   m_RAObj = m_dms.sawcb(m_RAObj,DMT[0],DMT[1]);
   m_DECLObj = asin(DMT[2]);

   eTerms(eR,eD,Ws,EP,m_RAObj,m_DECLObj);
   m_DECLObj+=eD;
   m_RAObj+=eR;

}

void CStarPrediction::RAtoAZ()
{
// Transforms RA system to declination system in radians
//   input parameters are
//   longitude of the station
//   latitude of the station
//   time as a fraction of a day

      double AV[3],NM[3][3],FV[3],R3[3][3],R2[3][3],R1[3][3];
      double dx, W, Lm, Ls, Ws, Wm;
	  double* pa;
	  int i, j, n, l;
	  farg(W,Lm,Ls,Ws,Wm);
      dx = nudx(W,Lm,Ls,Ws,Wm,m_jc) * SECOND_TO_RADIAN;
//get LST transit (hour angle of the vernal equinox) in radians
      m_HourAngle=GHA() * 15.0 * DEGREE_TO_RADIAN + 0.917 * dx;
// transform into Azimuth and altitude system,first
// compute transforming vector
// and rotational matrices.
      FV[0] = cos(m_DECLObj)*cos(m_RAObj);
      FV[1] = cos(m_DECLObj)*sin(m_RAObj);
      FV[2] = sin(m_DECLObj);
	  pa = &R3[0][0];
      MR3(-PI,pa);
	  pa = &R2[0][0];
      MR2(PI/2.0 - m_latitude,pa);
      R1[0][1] = R1[0][2] = R1[1][0]=R1[1][2]=R1[2][0]=R1[2][1]=0.0;
      R1[0][0] = R1[2][2]= 1.0;
      R1[1][1] = -1.0;
//Compute the intermediate matrix for equation 3.22-25
//      MATM3(R3,R2,R1,NM,3);
	  double E[3][3];
	  for(i = 0; i < 3; i++)//DO 1 I=1,M
		for(j = 0; j < 3; j++)//DO 1 J=1,M
		{
			E[i][j]=0.0;
			for(n = 0; n < 3; n++)// DO 1 N=1,M
				E[i][j]+=R3[i][n]*R2[n][j];
		}

		for(i = 0; i < 3; i++)//DO 2 I=1,M
			for(j = 0; j < 3; j++)//DO 2 J=1,M
			{
				NM[i][j]=0.0;
				for(n = 0; n < 3; n++)//DO 2 N=1,M
					NM[i][j]+=E[i][n]*R1[n][j];
			}
	  pa = &R3[0][0];
      MR3(m_HourAngle,pa);
//      MATM(NM,R3,R1,3,3,3);
		for(i = 0; i < 3; i++)//DO 2 I=1,M
			for(j = 0; j < 3; j++)//DO 2 J=1,M
			{
				R1[i][j]=0.0;
				for(n = 0; n < 3; n++)//DO 2 N=1,M
					R1[i][j]+=NM[i][n]*R3[n][j];
			}
//      MATM(R1,FV,AV,3,3,1);
    for(l = 0; l < 3; l++)//DO 1 L=1,K
	{
		AV[l]=0.0;
		for(n = 0; n < 3; n++)//DO 1 N=1,J
			AV[l]+=R1[l][n]*FV[n];
	}
// Now compute the azimuth and the altitude of the star
     m_AzimObj = atan(AV[1]/ AV[0]);
     m_AzimObj = m_dms.sawcb(m_AzimObj, AV[0], AV[1]);
     m_cAltObj = asin(AV[2]);
	 
}

double CStarPrediction::GHA()
{
// Returns LST in hours
//Using Julian Centuries each of 36525 UT days 
// since 12h UT on January 0 1900
	double GST1, GST, LST;
    m_jc = JC();
    GST1=fmod(8640184.542*m_jc, 86400.0);
    m_R=18.64606556+(GST1+0.0929*m_jc*m_jc)/3600.0-12;
    GST=m_UT+m_R;
    LST=fmod(GST, 24.0) + m_longitude * RADIAN_TO_DEGREE/15.0;
	return LST;

}

void CStarPrediction::OnCheck1950() 
{
	UpdateData();
	Open1950Window(m_bChange1950);

// TODO: Add your control notification handler code here
	
}

void CStarPrediction::Open1950Window(BOOL flag)
{
	m_RaEditCtrl.EnableWindow(flag);
	m_DecEditCtrl.EnableWindow(flag);
	m_PmdeEditCtrl.EnableWindow(flag);
	m_PmraEditCtrl.EnableWindow(flag);

}

void CStarPrediction::StarData()
{
	GetData();
	BOOL altflag, UTflag, dateflag;
	altflag = m_Heights.IsEmpty();// no altitudes?
	UTflag = m_UTs.IsEmpty();// no UTs? 
	dateflag = !IsDates(m_dateRow);// no date?
	if(altflag || UTflag || dateflag || m_bNoCoordinates)
		return;// not all present!!!
	CString str, Caption;

	double hd, td, sind, sinA, CT, P, R0, F, T;
	double cosA, t, tanT, fk, fp;
    hd = 0.0;// mean altitude difference in seconds of arc
	td = 0.0; //and mean time difference in seconds of time
	t = 0.0;
					
    for(int l = 0; l < m_nAltUT - 1; l++)
	{
      hd +=(m_AltArray[l+1] - m_AltArray[l]) * RADIAN_TO_SECONDS;
      td +=(m_UTArray[l+1] - m_UTArray[l])*3600.00;
	}
    hd/=(double(m_nAltUT - 1));
    td/=(double(m_nAltUT - 1));
// mean UT in hours
//mean altitude hm in radians
    m_oAltObj = m_AltObj = m_UT = 0.0;
	int l;
    for(l = 0; l < m_nAltUT; l++)
	  {
      m_UT+=m_UTArray[l]/double(m_nAltUT);
      m_AltObj+=m_AltArray[l]/double(m_nAltUT);
	  }
	m_oAltObj = m_AltObj;
	if(m_bCentralTime)
		m_UT-=m_CentralTime;

//      m_bsoueast = m_bsouwest = FALSE;
      sinA = hd / (15.0411 * td * cos(m_latitude));
      m_AzimObj = asin(sinA);
      if(ObjDirection == 1)// south east
	      m_AzimObj = PI - m_AzimObj;
      else if(ObjDirection == 2)// south west
	      m_AzimObj = PI - m_AzimObj;//m_bsouwest = TRUE;
      else if(ObjDirection == 3)// north west
		m_AzimObj += 2.0*PI;

     cosA = cos(m_AzimObj);
     tanT = sinA /(sin(m_latitude)*cosA-cos(m_latitude)*tan(m_AltObj));
//    }
    // Temperature (øC or øF)
    // Pressure (mmHg or mbar)
	if(m_bRefraction)// refraction only
	{
		T = Temperature(m_astro->GetTextMatrix(m_tempRow,m_CurCol));
		P = Pressure(m_astro->GetTextMatrix(m_presRow,m_CurCol));
	    F = (280.5 / (273.0 + T )) * (P / 754.5);
		CT = 1.0/tan(m_AltObj);
	    R0 = (3.1373 + 55.0318 /(pow((1.0 + 0.0034 * pow(CT,2.0)),3.0))) * CT;
        m_Refraction =(F * R0) * SECOND_TO_RADIAN;
        m_AltObj-=m_Refraction;
	}

    if(m_bCurvature)
	  {
// compute curvature correction
      fk = cos(m_latitude)*sinA;
      fp = fk*(1.0/tanT+tan(m_AltObj)*fk)/(2.0*double(m_nAltUT));
      m_Curvature =0.0;
      for(l = 0; l < m_nAltUT; l++)
		     m_Curvature+= pow((m_UTArray[l] - m_UT),2.0);// * 15.0* DEGREE_TO_RADIAN;
      m_Curvature*=fp;
      m_AltObj-=m_Curvature;
      }

      sind = sin(m_latitude)*sin(m_AltObj)+cos(m_latitude)*cos(m_AltObj)*cosA;
      double lst = GHA();

      if(ObjDirection == 0)// north east
		t = atan(tanT) + 2.0*PI;
      else if(ObjDirection == 1)// south east
		t = atan(tanT) + 2.0*PI;
      else if(ObjDirection == 2)// south west
		t = -atan(tanT);
      else if(ObjDirection == 3)// north west
		t = atan(tanT);

	  m_RAObj = lst - t * RADIAN_TO_DEGREE / 15.0;
	if(m_RAObj < 0.0)
	  m_RAObj+=24.0;
	while(m_RAObj > 24.0)
		m_RAObj-=24.0;
	  
	m_DECLObj = asin(sind);
	m_RAObj *=15.0 * DEGREE_TO_RADIAN;

/*
//Report
	CString str2, msg = _T("");
	Q60ToHms(m_DECLObj*RADIAN_TO_DEGREE, str2, TRUE);
	str.Format(IDS_STARPARMS3,str2);//declination
	msg+=str;

	Q60ToHms(t*RADIAN_TO_DEGREE / 15.0, str2);
	str.Format(IDS_STAR_LHA,str2);
	msg+=str;

	Q60ToHms(lst, str2);
	str.Format(IDS_STAR_LST,str2);//altitude
	msg+=str;

	Q60ToHms(m_RAObj*RADIAN_TO_DEGREE/15.0, str2);
	str.Format(IDS_STARPARMS4,str2);//right ascension
	msg+=str;

	Q60ToHms(m_AltObj*RADIAN_TO_DEGREE, str2, TRUE);
	str.Format(IDS_STARPARMS6,str2);//altitude
	msg+=str;
	str.Format(IDS_RAMSG_CAPTION);
	MessageBox(msg, str);
*/
}

void CStarPrediction::GetData()
{
	CString s, str = m_Heights;
    int n1, n2, i, c = 0;

	while(!str.IsEmpty())
	{
		i = str.Find(',');
		if(i != -1)
		{
			str.SetAt(i, ' ');
			s = str.Left(i);
			str = str.Right(str.GetLength() - i);
			str.TrimLeft();
		}
		else
		{
			s = str;
			i++;
		}
		s.TrimLeft();
		m_AltArray.SetAtGrow(c, m_dms.ator(s));
		if(i == 0)
			break;
		c++;

	}

	str = m_UTs;
	c = 0;
	while(!str.IsEmpty())
	{
		i = str.Find(',');
		if(i != -1)
		{
			str.SetAt(i, ' ');
			s = str.Left(i);
			str = str.Right(str.GetLength() - i);
			str.TrimLeft();
		}
		else
		{
			s = str;
			i++;
		}
		s.TrimLeft();
		m_UTArray.SetAtGrow(c, TimeToHours(s, m_day));
		if(i == 0)
			break;
		c++;

	}
	n1 = m_UTArray.GetSize();
	n2 = m_AltArray.GetSize();
	m_nAltUT = __min(n1, n2);

}

void CStarPrediction::StarDirection()
{
	if(ObjDirection != -1)
			return;

	CStarDirection sd;
	sd.m_bCurvature = m_bCurvature;
	sd.m_bRefraction = m_bRefraction;
	sd.m_direction = ObjDirection;
	if(sd.DoModal() == IDOK)
		{				
	    ObjDirection = sd.m_direction;
		m_bCurvature = sd.m_bCurvature;
		m_bRefraction = sd.m_bRefraction;
		}

}

BOOL CStarPrediction::IsDates(long dr)
{
	for(long i = 1; i < 4; i++)
		if((m_astro->GetTextMatrix(dr,i)).IsEmpty())
			return FALSE;
		return TRUE;

}

void CStarPrediction::SetTable(CMSFlexGrid* table)
{
	m_astro = table;

	m_CurCol = m_astro->GetCol();
	m_StarName = m_astro->GetTextMatrix(1L, m_CurCol);
	m_bNoCoordinates = m_astro->GetTextMatrix(m_coordRow,1L).IsEmpty();
	m_bNoCoordinates = m_astro->GetTextMatrix(m_coordRow,2L).IsEmpty();
	m_latitude = m_dms.ator(m_astro->GetTextMatrix(m_coordRow,1L));
	m_longitude = m_dms.ator(m_astro->GetTextMatrix(m_coordRow,2L));
	m_UT = TimeToHours(m_astro->GetTextMatrix(m_utRow, m_CurCol), m_day);
	m_day = s2d(m_astro->GetTextMatrix(m_dateRow, 1));
	m_month = s2d(m_astro->GetTextMatrix(m_dateRow, 2));
	m_year = s2d(m_astro->GetTextMatrix(m_dateRow, 3));
}

void CStarPrediction::OnChangeEditStarno() 
{
	char buffer[100];	
	CString str;
	UpdateData();
	m_StarFile->Seek(m_nStarNumber*(m_RecordLength + 2), CFile::begin);
    m_StarFile->ReadString(LPTSTR(buffer), m_RecordLength + 2);// re-read actual data
	str = buffer;
  	GetParms(str);
	ParmPolate();
    SetPreds();
	if(!m_bNoCoordinates)
		RAtoAZ();
	
}


double CStarPrediction::sadays()
{
// Return the dates in ephemeris year

  float days,year=365.0;
  int mon[] = {31,28,31,30,31,30,31,31,30,31,30,31};

     if(fmod(m_year,4.0) ==0)
	 {
		mon[2]=29;
		year=366.0;
	 }
      else if(fmod(m_year,100.0) == 0)
		  mon[2]=28;
      else if(fmod(m_year,400.0) == 0)
	  {
		mon[2]=29;
		year = 366.0;
	  }
      
//previous day +fraction of today from UT
      days = m_day - 1 + m_UT / 24.0;
      int nom=int(m_month) - 1;
      if(nom >0)
	      for(int n = 0; n < nom; n++)
			  days+= float(mon[n]);
      double ys = m_year + days/year;
// Adjust for ephemeris time in years
   double DelT = 41.8+(ys-1980);
   return ys+=DelT/31557600.0;

}


double CStarPrediction::JC()
{
// return julian centuries of 36525.0 days with y,m,d,t (t=time in days)
// since 1900 Jan 0.5d
float t, y, m, d;//H0, H1; H2;
double dV;
y = m_year;
m = m_month;
d = m_day;
t = m_UT / 24.0;
int v1 = int(7.0*(y+int((m+9.0)/12.0))/4.0);
// julian centuries
dV =(367.0*y-v1+int(275.0*m/9.0)+d-694006.5+t)/36525.0;
return dV;
}

void CStarPrediction::OnCheckApplyct() 
{
	UpdateData();	
}

double CStarPrediction::Pressure(CString str)
{
	CString u, v;
	int l = str.GetLength();
	u = str.Right(4);
	v = str.Left(l - 4);
	u.MakeLower();

	if(u == "mbar")
		return s2d(v) / 1.331416;
	else if(u == "mmhg")
		return s2d(v);
	return s2d(v);// default to mmHg

}

double CStarPrediction::Temperature(CString str)
{
	CString u, v;
	int l = str.GetLength();
	u = str.Right(1);
	v = str.Left(l - 1);
	u.MakeLower();

	if(u == "f")
		return (s2d(v) - 32) * 5.0 / 9.0;
	else if(u == "c")
		return s2d(v);
	return s2d(v);// default to c

}

void CStarPrediction::OnCheckSetparms() 
{
	CStarDirection sd;
	if(sd.DoModal() == IDOK)
	{
	    ObjDirection = sd.m_direction;
		m_bCurvature = sd.m_bCurvature;
		m_bRefraction = sd.m_bRefraction;
	}
	
	
}
