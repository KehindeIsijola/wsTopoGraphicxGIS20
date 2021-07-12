// Help.h: interface for the CHelp class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_REGDATA_H__C8DEA379_BB5C_4682_9F58_55277C07DE1C__INCLUDED_)
#define AFX_REGDATA_H__C8DEA379_BB5C_4682_9F58_55277C07DE1C__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000


struct CRegData 
{
// public:
//	CRegData();
//	virtual ~CRegData();
	static CString DocFolder;
	static CString WorkingFolder;
	static CString m_helpPath;
	static CString Ellipsoid;
	static BOOL ProjectionAssigned;
	static double MeanRadius;
	static double MinorAxis;
	static double MajorAxis;
	static double Flattening;
	static double MeridianRadius;
	static double PrimeVerticalRadius;
//general grid variables
	static CString GridName;
	static double ScaleFactor;
	static double FalseEasting;
	static double FalseNorthing;
	static double CentralMeridian;
	// projections
	static CString EPSGRef;
	static CString WKT;
	static CString LtmName;
	static CString UtmName;
	static int UtmZone;
	static int PlottingScale;
	static double UtmCentralMeridian;
	static double UtmFalseNorthing;
	static double UtmFalseEasting;
	static double UtmScaleFactor;
	static double LtmCentralMeridian;
	static double LtmFalseNorthing;
	static double LtmFalseEasting;
	static double LtmScaleFactor;

};

#endif // !defined(AFX_REGDATA_H__C8DEA379_BB5C_4682_9F58_55277C07DE1C__INCLUDED_)
