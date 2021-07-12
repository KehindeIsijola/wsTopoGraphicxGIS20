#pragma once

#ifdef TPMS_IMPL
   #define CLASS_DECL_TPMS __declspec(dllexport)
#else
   #define CLASS_DECL_TPMS __declspec(dllimport)
#endif
#include "OutputSpecs.h"

class  CLASS_DECL_TPMS CDms  
{
public:
	CString Q60ToHms(double time, BOOL Angular = FALSE);
	double addmstor(CString& str);
	double dmstor();// converts dms to radians
	int Quadrant();
	double sawcb(double angle, double ydifference, double xdifference);
	double ator(CString& str);// converts various angular units to radian
	CString atodms(CString& str);// converts various angular units to dms
	CDms(double r );// constructor with radian argument
	CDms(CString& str);// constructor with string argument
	CDms(int d = 0, int m = 0, float s = 0.0);// default
	double dmstor(CDms &dms);// converts dms to radians
	CString rtodms(double radian);// converts radians to dms as string
	CString rtos(double radian);// converts radians to dms as string
	CString diffs(CDms& angle, double& secs);// get difference between this and angle
	CString adds(int second);// add angle in seconds to this
	void normalize(int & degree, int& minute, double second, int dp =2);//normalize  angles
	void normalize();
	int sepTerms(CString& strAngle, CStringArray& sArray);
	void rtodms();// converts radians to dms as string
	void MakeResult(BOOL bflag = TRUE);
//	int sepTerms(CString& strAngle, CStringArray& sArray);
	CString Value(ANGULARTYPES type = ang_dms, int n=2);
	ANGULARTYPES angularInput;
	double rtograd(double radian);
	bool IsDegValid(CString& str);
	bool IsMinValid(CString& str);
	bool IsSecValid(CString& str);
	int minute;
	float second;
	int degree;
	float neg;
	double radian;
	double minutes;
	double seconds;
	double degrees;
	double grad;
	int quadrant;
	CString m_sResult;
	CString dm;
	CString m_degree;
	CString m_hour;
	CString m_minute;
	CString m_second;
	virtual ~CDms();
	BOOL operator==( CDms &dms );
	BOOL operator<( CDms &dms );
	BOOL operator>( CDms &dms );
	BOOL operator<=( CDms &dms );
	BOOL operator>=( CDms &dms );
	CDms& operator=( CDms &dms );
	CDms& operator+=( CDms &dms );
	CDms& operator-=( CDms &dms );
	CDms& operator+( CDms &dms );
	CDms& operator-( CDms &dms );
	static ANGULARTYPES SetAngularType(ANGULARTYPES angularType = ang_dms);

private:
	ANGULARTYPES GetAngType(CString& s);
	static ANGULARTYPES m_angularType;
	void angsign();
	CString m_string;
	CString Purge(CString& str);
	friend COutputSpecs;

};
