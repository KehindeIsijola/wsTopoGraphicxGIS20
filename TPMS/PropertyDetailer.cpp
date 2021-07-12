#include "stdafx.h"
#include "tpms.h"
#include "prjnames.h"
#include "Projectdates.h"
#include "sysdata.h"
#include "annotate.h"
#include "OutputSpecs.h"
#include "propertydetailer.h"

CPropertyDetailer::CPropertyDetailer(void)
{
//	pDateFormat = "%#c";
//	m_CommDate = 0;// commissioning date
//	m_StartDate = 0;// survey commencment date
//	m_ComplDate = 0;// completion date
//	m_ProcDate = 0;// processing date
//	m_DelDate = 0;// delivery date
//output specifications
	m_AngularDecimalPlaces = 2;
	m_CoordinatesDecimalPlaces = 2;
	m_CoordinatesOrder = 3;
	m_DistanceDecimalPlaces = 2;

//input specifications
	m_InputCombination = 0;
	m_AzimuthCheckCount = 0;
	m_NumberOfAngleZeros = 2;
	m_NumberOfAzimuthZeros = 0;
	m_NumberOfDistanceZeros = 0;
	m_LinearUnit = METRIC;
	m_PrimaryGrid = 3;
	m_CombinedCurvatureFactor = 1.0 / 7.0;


}

CPropertyDetailer::~CPropertyDetailer(void)
{
}

// Enters or modifies  ProjectDetails(CStringArray& strArray)
void CPropertyDetailer::ProjectDetails(CStringArray& strArray)
{
	CString str;
	str.LoadString(IDS_PROJECT_DETAILS);
	CPropertySheet PropertySheet(str);

	CAnnotate an;
	CPrjNames tn;// names and title
	CProjectDates wd;// work dates
	CSysData si;// systems items
//	CInputSpecs in;// input specs
//	COutputSpecs ou;// output specs
// an
	an.m_AnnSurvey = strArray[0];
	an.m_AnnTravOf = strArray[1];
	an.m_AnnFileNo = strArray[2];
	an.m_AnnPlanNo = strArray[3];
	an.m_AnnTown = strArray[4];
	an.m_AnnSection = strArray[5];
	an.m_AnnTravOrigin = strArray[6];
	an.m_AnnLGA = strArray[7];
	an.m_AnnStandardSheet = strArray[8];
	an.m_AnnItemNo = strArray[9];
	an.m_AnnTracingNo = strArray[10];
	an.m_AnnComputationNo = strArray[11];
	an.m_AnnRefNo = strArray[12];
	wd.m_dateComputation = strArray[13];// processing
	wd.m_dateCommencement = strArray[14];// commencement
	wd.m_dateCompletion = strArray[15];// completion
	wd.m_dateCommissioning = strArray[16];// commissioning
	wd.m_dateDelivery = strArray[17];// delivery
// names
	tn.m_AnnClient = strArray[18];
	tn.m_AnnCompany = strArray[19];
	tn.m_AnnProject = strArray[20];
	tn.m_AnnSurveyor = strArray[21];
	tn.m_AnnConsultant = strArray[22];
	tn.m_AnnClientRep = strArray[23];
	tn.m_AnnChecker = strArray[24];
// system info
	si.m_AnnPageNo = strArray[25];
	si.m_AnnDocName = strArray[26];
	si.m_AnnUpperLine = strArray[27];
	si.m_AnnLowerLine = strArray[28];
	
	//in
//	in.m_NumberOfAngleZeros = m_NumberOfAngleZeros;
//	in.m_NumberOfAzimuthZeros = m_NumberOfAzimuthZeros;
//	in.m_NumberOfDistanceZeros = m_NumberOfDistanceZeros;
//	in.m_LinearUnit = m_LinearUnit;
//	in.m_pgrid = m_PrimaryGrid;
	// line of sight curvature factor
//		m_CombinedCurvatureFactor = 1.0 / 7.0;

	//output specifications
//	ou.m_AngularDecimalPlaces = m_AngularDecimalPlaces;
//	ou.m_CoordinatesDecimalPlaces = m_CoordinatesDecimalPlaces;
//	ou. m_CoordinatesOrder = m_CoordinatesOrder;
//	ou.m_DistanceDecimalPlaces = m_DistanceDecimalPlaces;

	PropertySheet.AddPage (&tn);// names and title
	PropertySheet.AddPage (&wd);// dates
//	PropertySheet.AddPage (&in);// input specs
//	PropertySheet.AddPage (&ou);// output specs
	PropertySheet.AddPage (&an);// annotations
	PropertySheet.AddPage (&si);// system items
	PropertySheet.m_psh.dwFlags |= PSH_HASHELP;

	if (PropertySheet.DoModal () == IDOK)
	{
		//anotations
	strArray.SetAt(0, an.m_AnnSurvey);
	strArray.SetAt(1, an.m_AnnTravOf);
	strArray.SetAt(2, an.m_AnnFileNo);
	strArray.SetAt(3, an.m_AnnPlanNo);
	strArray.SetAt(4, an.m_AnnTown);
	strArray.SetAt(5, an.m_AnnSection);
	strArray.SetAt(6, an.m_AnnTravOrigin);
	strArray.SetAt(7, an.m_AnnLGA);
	strArray.SetAt(8, an.m_AnnStandardSheet);
	strArray.SetAt(9, an.m_AnnItemNo);
	strArray.SetAt(10, an.m_AnnTracingNo);
	strArray.SetAt(11, an.m_AnnComputationNo);
	strArray.SetAt(12, an.m_AnnRefNo);
// dates
	strArray.SetAt(13, wd.m_dateComputation);
	strArray.SetAt(14, wd.m_dateCommencement);
	strArray.SetAt(15, wd.m_dateCompletion);
	strArray.SetAt(16, wd.m_dateCommissioning);
	strArray.SetAt(17, wd.m_dateDelivery);
// names
	strArray.SetAt(18, tn.m_AnnClient);
	strArray.SetAt(19, tn.m_AnnCompany);
	strArray.SetAt(20, tn.m_AnnProject);
	strArray.SetAt(21, tn.m_AnnSurveyor);
	strArray.SetAt(22, tn.m_AnnConsultant);
	strArray.SetAt(23, tn.m_AnnClientRep);
	strArray.SetAt(24, tn.m_AnnChecker);
// 
	strArray.SetAt(25, si.m_AnnPageNo);
	strArray.SetAt(26, si.m_AnnDocName);
	strArray.SetAt(27, si.m_AnnUpperLine);
	strArray.SetAt(28, si.m_AnnLowerLine);

	//input specifications
//	m_NumberOfAngleZeros = in.m_NumberOfAngleZeros;
//	m_NumberOfAzimuthZeros = in.m_NumberOfAzimuthZeros;
//	m_NumberOfDistanceZeros = in.m_NumberOfDistanceZeros;
//	m_LinearUnit = in.m_LinearUnit;
//	m_PrimaryGrid = in.m_pgrid;
//	if(in.m_los)// line of sight curvature factor
//		m_CombinedCurvatureFactor = 1.0 / 7.0;
//	else
//		m_CombinedCurvatureFactor = 0.25;//factor for microwavw equipment see Bomford

	//output specifications
//	m_AngularDecimalPlaces = ou.m_AngularDecimalPlaces;
//	m_CoordinatesDecimalPlaces = ou.m_CoordinatesDecimalPlaces;
//	m_CoordinatesOrder = ou.m_CoordinatesOrder;
//	m_DistanceDecimalPlaces = ou.m_DistanceDecimalPlaces;
	}

}

CString CPropertyDetailer::Date2Str(CTime time)
{
	CString str;
	::Date2Str(time, str);
	return str;
}

CTime CPropertyDetailer::Str2Date(CString s)
{
	CTime time;
	::Str2Date(s,time);
	return time;
}
