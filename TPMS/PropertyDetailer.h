#pragma once
#include "..\TpSymbols.h"

#ifdef TPMS_IMPL
   #define CLASS_DECL_TPMS   __declspec(dllexport)
#else
   #define CLASS_DECL_TPMS   __declspec(dllimport)
#endif

class  CLASS_DECL_TPMS CPropertyDetailer
{
public:
	CPropertyDetailer(void);
	~CPropertyDetailer(void);
// Enters or modifies  ProjectDetails(CStringArray& strArray)
	 void ProjectDetails(CStringArray& strArray);
//	 LPCSTR pDateFormat;
//	 CTime m_CommDate;// commissioning date
//	 CTime m_StartDate;// survey commencment date
//	 CTime m_ComplDate;// completion date
//	 CTime m_ProcDate;// processing date
//	 CTime m_DelDate;// delivery date
//	 int m_year, m_month, m_day, m_hour, m_minute, m_second;
//output specifications
	 int	m_AngularDecimalPlaces;
	 int	m_CoordinatesDecimalPlaces;
	 int	m_CoordinatesOrder;
	 int	m_DistanceDecimalPlaces;

	//input specifications
	 int m_InputCombination;
	 int m_AzimuthCheckCount;
	 int m_NumberOfAngleZeros;
	 int m_NumberOfAzimuthZeros;
	 int m_NumberOfDistanceZeros;
	 UNITS	m_LinearUnit;
	 int m_PrimaryGrid;
	 double m_CombinedCurvatureFactor;

private:
	CTime Str2Date(CString s);
	CString Date2Str(CTime time);
};

