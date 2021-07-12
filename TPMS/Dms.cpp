// Dms.cpp: implementation of the CDms class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "Dms.h"
#include "OutputSpecs.h"
#include "tpms.h"
#include "..\TpSymbols.h"
#include <cmath>

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif
//#define dp( n ) "#n\0"
#pragma warning(disable : 4244) /* Ignore warnings for types macro redefinition */

//////////////////////////////////////////////////////////////////////
// Class CDms implementation
//////////////////////////////////////////////////////////////////////

CDms::CDms(int d, int m, float s)// default constructor
{
	degree = d;
	minute = m;
	second = s;
//	angsign();
	radian = dmstor();
}

CDms::CDms(double r)// default constructor
{
	m_sResult = rtodms(r);
}

CDms::CDms(CString& str)
{
	m_angularType = ang_dms;
	atodms(str);

	MakeResult();

}
ANGULARTYPES CDms::SetAngularType(ANGULARTYPES angularType)
	{
		ANGULARTYPES old = m_angularType;
		m_angularType = angularType;
		return old;
	}

CDms::~CDms()
{

}


BOOL CDms::operator<=( CDms &dms )
{
    return radian <= dms.radian;

}
BOOL CDms::operator>=( CDms &dms )
{
    return radian >= dms.radian;
}
BOOL CDms::operator<( CDms &dms )
{
    return radian < dms.radian;

}
BOOL CDms::operator>( CDms &dms )
{
    return radian > dms.radian;
}
BOOL CDms::operator==( CDms &dms )
{
    return radian == dms.radian;
}

// Define assignment operator.
CDms& CDms::operator=( CDms &dms )
{
    radian = dms.radian;
	rtodms();
	MakeResult();

    return *this;  // Assignment operator returns left side.
}


CDms& CDms::operator-=( CDms &dms )
{
	radian -= dms.radian;

	rtodms();
	MakeResult();

    return *this;  // operator returns left side.
}

CDms& CDms::operator-( CDms &dms )
{
	radian -= dms.radian;
	rtodms();
	MakeResult();
    return *this;  // operator returns left side.
}

// Define += operator.
CDms& CDms::operator+=( CDms &dms )
{
 	radian += dms.radian;
	rtodms();
	MakeResult();

    return *this;  // operator returns left side.
}
// Define + operator.
CDms& CDms::operator+( CDms &dms )
{
 	radian+=dms.radian;
	rtodms();
	MakeResult();

    return *this;  // operator returns left side.
}

CString CDms::diffs(CDms& angle, double& secs)
{
	CString str;
	secs = (radian - angle.radian)*RADIAN_TO_SECONDS;
	str.Format(COutputSpecs::m_sFormat,( radian - angle.radian)*RADIAN_TO_SECONDS);
	return str;
}
CString CDms::adds(int second)
{
	radian += second * SECOND_TO_RADIAN;
	return rtodms(radian);

}

double CDms::dmstor()
{
	radian = abs(degree) * DEGREE_TO_RADIAN + abs(minute) * MINUTE_TO_RADIAN + fabs(second) * SECOND_TO_RADIAN;
	radian *= degree < 0 ? -1.0 : 1.0;// neg;
	MakeResult();
	return radian;

}

double CDms::dmstor(CDms &dms)
{
	dms.radian = dms.degree * DEGREE_TO_RADIAN + dms.minute * MINUTE_TO_RADIAN + dms.second * SECOND_TO_RADIAN;
	dms.radian*= dms.degree < 0.0 ? -1.0 : 1.0;
	degrees = dms.radian*RADIAN_TO_DEGREE;

	MakeResult();
	return dms.radian;
}

bool CDms::IsDegValid(CString& str)
{
	m_angularType = ang_dms;
	atodms(str);
	return degree <= 360;
}
bool CDms::IsMinValid(CString& str)
{
	m_angularType = ang_dms;
	atodms(str);
	return minute <= 60;
}
bool CDms::IsSecValid(CString& str)
{
	m_angularType = ang_dms;
	atodms(str);
	return second <= 60;
}

void CDms::rtodms()
{
	  
	double de,mi, m, r = radian;// duplicate
	neg = 1.0;
    degrees = r = r * RADIAN_TO_DEGREE;// convert to whole degree
									
    r = fabs(r);// change to +ve
	m = modf(r,&de);// take whole number as degree
    m = modf(60.0 * m,&mi);// change integer part of minute
    second = float(60.0 * m);// rest as second
	degree = int(de);
	minute = int(mi);
    if( (minute == 60) && (second == 0.0))
	  {
      degree++;
      minute = 0;
	  }
      

    if(minute >= 59.0)
	{ 
		if(second >= 59.0)
		{
		second = 0.0;
        minute = 0;
        degree++;
		}
	}
	else if(minute < 59.0)
	{
      if(second > 59.0)
	  {
      second = 0.0;
      minute++;
	  }
	} 
	degree *= radian < 0.0 ? -1.0 : 1.0;
      if(radian < 0.0)
		  neg = -1.0;

	MakeResult();
}

double CDms::rtograd(double radian)
{
	return radian * RADIAN_TO_GRAD;
}

CString CDms::rtodms(double rad)
{
	// converts radians to deg min seconds

    neg = 1.0;
	  
	double tdegs, de,mi, m, r = rad;// duplicate
    degrees = tdegs = r * RADIAN_TO_DEGREE;// convert to whole degree
	radian = rad;
	grad = rtograd(rad);
	tdegs = fabs(degrees);// change to +ve
	m = modf(tdegs,&de);// take whole number as degree
    m = modf(60.0 * m,&mi);// change integer part of minute
    second = float(60.0 * m);// rest as second
	degree = int(de);
	minute = int(mi);
    degree *= rad < 0.0 ? -1.0 : 1.0;
      if(rad < 0.0)
	  {
		  neg = -1.0;
	  }
  	MakeResult();
	return m_sResult;

}

CString CDms::rtos(double rad)
{
	// converts radians to deg min seconds

    neg = 1.0;
//	if(rad ==0.0)
//	    return _T("00\".00");
	  
	double de,mi, m, r = rad;// duplicate
    degrees = r = r * RADIAN_TO_DEGREE;// convert to whole degree
	radian = rad;
									
    r = fabs(r);// change to +ve
	m = modf(r,&de);// take whole number as degree
    m = modf(60.0 * m,&mi);// change integer part of minute
    second = float(60.0 * m);// rest as second
	degree = int(de);
	minute = int(mi);

    if( (minute == 60) && (second == 0.0))
	  {
      degree++;
      minute = 0;
	  }
      

    if(minute >= 59.0)
	{ 
		if(second >= 59.0)
		{
		second = 0.0;
        minute = 0;
        degree++;
		}
	}
	else if(minute < 59.0)
	{
      if(second > 59.0)
	  {
      second = 0.0;
      minute++;
	  }
	} 

      if(rad < 0.0)
	  {
		  neg = -1.0;
	  }
	  degree *= rad < 0.0 ? -1.0 : 1.0;

 	MakeResult();
	return m_sResult;

}
void CDms::normalize(int & degree, int& minute, double second, int dp)
	{
		      
		if( (minute == 60) && (second == 0.0))
	      {
          degree++;
          minute = 0;
	      }
      

    if(minute >= 59.0)
	{ 
		if(second >= 59.0)
		{
		second = 0.0;
        minute = 0;
        degree++;
		}
	}
	else if(minute < 59.0)
	{
      if(second > 59.0)
	  {
      second = 0.0;
      minute++;
	  }
	} 

}
void CDms::normalize()
{
	if(radian < 0.0)
	{
	radian+=2.0*PI;
	}
	rtodms();
}

ANGULARTYPES CDms::GetAngType(CString& s)
{
	char c = s[s.GetLength() - 1];

	if (c == '"' || c == '\'')
		return ang_dms;
	else if (c == '°' || c == 'd' || c == 'D')
			return ang_dd;
	else if (c == 'g' || c == 'G')
				return ang_grad;
	else if (c == 'r' || c == 'R')
				return ang_radian;
	else if (s.Find('.', 0) != 0)
				return ang_dd;
		return ang_dd;

}

void CDms::MakeResult(BOOL bflag)
{
	COutputSpecs os;
	//normalize(degree, minute, second);

	int deg = abs(degree);
	int min = abs(minute);
	float sec = fabs(second);
	degrees = radian * RADIAN_TO_DEGREE;
	minutes = radian * RADIAN_TO_MINUTES;// neg*(deg * 60 + min + sec / 60.0);
	seconds = radian * RADIAN_TO_SECONDS;// neg*(deg * 3600 + min * 60 + sec);
//	angsign();


//	m_angularType = GetAngType(s);

	if(bflag)// output angular units ie dms
		{
		switch(m_angularType)
			{
			case ang_dms:// degree minutes second
				m_sResult.Format(COutputSpecs::GEOFormat, deg,min,sec);
			break;
			case ang_dd:// decimal degree
				m_sResult.Format(COutputSpecs::m_ddFormat, degrees);
				break;
			case ang_radian:// radian
				m_sResult.Format(COutputSpecs::m_radianFormat, radian);
				break;
			case ang_grad:// grad
				m_sResult.Format(COutputSpecs::m_gradFormat, radian * RADIAN_TO_GRAD);
				break;
	//		case ang_secs:
	//			m_sResult.Format(os.m_sFormat, seconds);
	//			break;
	//		case ang_mins:
	//			m_sResult.Format(os.m_mFormat, minutes);
	//			break;
			}
		}
	else// output hms
		{
			m_sResult.Format(os.m_hmsFormat,degrees,min,sec);
			m_hour.Format(os.m_hFormat,degrees);
			m_minute.Format(os.m_hmFormat,minutes);
			m_second.Format(os.m_sFormat,seconds);
			dm.Format(os.m_hmFormat,degrees,min + sec >= 30.0);

			dm.Trim();
		}

	m_sResult.Trim();

}

int  CDms::Quadrant()
{
	if( degrees >= 0.0 && degrees <= 90.0)
		quadrant = 1;
	else if(degrees > 90.0 && degrees <= 180.0)
		quadrant = 2;
	else if(degrees > 180.0 && degrees <= 270.0)
		quadrant = 3;
	else if(degrees > 270.0 && degrees <= 360.0)
		quadrant = 4;
	else 
		quadrant = 0;

	return quadrant;
}
CString CDms::atodms(CString& str)
{//converts grads and radian units to dms
	if (str.IsEmpty())
		return _T("0");
	angularInput = 	GetAngType(str);

	CString s = Purge(str);
//	double r;
	switch (m_angularType)
	{
	case ang_dms:
		radian = dmstor();
		break;
	case ang_dd:
		s = rtodms(s2d(s) * DEGREE_TO_RADIAN);
		break;
	case ang_grad:
		s = rtodms(s2d(s) * GRAD_TO_RADIAN);
		break;
	case ang_radian:
		s = rtodms(s2d(s));
		break;
	}
	return m_sResult;
}

double CDms::ator(CString& str)
{// converts various angular units to radian
	atodms(Purge(str));
	return radian;
	
}
double CDms::sawcb(double angle, double ydifference, double xdifference)
{
      double az = angle;
    if(xdifference < 0.0)
	 {
		if(ydifference < 0.0)
			az+= PI;
		else if(ydifference == 0.0)
			return 1.5*PI;
		else if(ydifference > 0.0)
			az+=2.0*PI;
	  }
    else if(xdifference == 0.0)
	{
		if(ydifference < 0.0)
			return PI;
		else if(ydifference == 0.0)
			return 0.0;
		else if(ydifference > 0.0)
			return 2.0*PI;
	}
	else if(xdifference > 0.0)
	{
		if(ydifference < 0.0)
			az+=PI;
		else if(ydifference == 0.0)
			return 0.5*PI;
 		else if(ydifference > 0.0)
			return az;
	}
	
	while(az >= 2.0*PI)
		az-=2.0*PI;
	MakeResult();

	return az;
}


void CDms::angsign()
{
	neg = 1.0;
	if(degree < 0 || minute < 0 || second < 0.0)
		neg = -1.0;
}

double CDms::addmstor(CString& str)
{
// change time or angle in Hr or Deg min seconds to radian
   double xx, xt;
   float mp, g;
   str.TrimLeft();
   neg = 1.0;
   if(str[0] == '-')
	   neg = -1.0;	
//   index = str.Find(".");
   xt = s2d(str);// read the entire value
   xx = fabs(xt);// read the entire value

   degree = int(xx);// whole part only
   g = 1.0;
   if(xt < 0.0)
	   g = -1.0;

   mp = float((xx - degree)*100.0);// minute and second part
   minute = int(mp);// minute only
   second = (mp - minute)*100.0;// second only

   radian = g * (degree+(60.0*minute+second)/3600.0) * DEGREE_TO_RADIAN;
   MakeResult();
   return radian;
   
}

CString CDms::Purge(CString& str)
{
	angularInput = ang_dms;
	CString st = str;
	if(st.IsEmpty())
	{
		st =_T("00 00' 0.00");
		return st;
	}


	int dot, c = st[0];
	str=_T("");
	neg = 1.0;
	if(c == '-' || c == 'S' || c == 's' || c == 'W' || c == 'w')
	{
		str+="-";
		st.SetAt(0,' ');
		neg = -1.0;
	}
	else if(c == '+' || c == 'N' || c == 'n' || c == 'E' || c == 'e')
	{
		str+=" ";
		st.SetAt(0,' ');
	}

	st.TrimLeft();	
	dot = st.Find(_T("."));

	int nc = 0, lt = st.GetLength();

	BOOL d = FALSE;// TRUE for dms or hms
	BOOL h = FALSE;// TRUE for hms
//	BOOL nud, nug, nuh, nur;// no unit
	int ih, ig, ir, id, idm, ids, ihm, ihs;// the presence of chars d,m,s or D, M, S or ", '
//	ANGULARTYPES at = GetAngType(st);
	st.Trim(); lt = st.GetLength();
	if(angularInput == ang_none || angularInput == ang_dms)// no unit assume dms
		{
        	angularInput = ang_dms;
			degree = minute = 0; second = 0.0;
			CStringArray sa;
			int n = sepTerms(st, sa);
			switch (n)
			{
			case 3:
				second = s2d(sa[2]);
			case 2:
				minute = s2d(sa[1]);
			case 1:
				degree = s2d(sa[0]);
			}

		return st;
	 }

	ig = st.FindOneOf(_T("gG"));// grad
	ir = st.FindOneOf(_T("rR"));// radian
	id = st.FindOneOf(_T("°dD"));//degree of dms
	idm = st.FindOneOf(_T("\'"));//minute of dms
	ids = st.FindOneOf(_T("\""));//second of dms
	ih = st.FindOneOf(_T("hH"));//hour of hms
	ihm = st.FindOneOf(_T("mM"));//minute of hms
	ihs = st.FindOneOf(_T("sS"));//second of hms

//	if(dot == -1 && id < lt-1)// no dot and d is not at end
//		dot = lt - 1;// assume( and put) dot at end of sec
/*
		if( id != -1 && ids == -1 )
		{
			
//			if(dot > id)
			{
				st = st+"\"";
				if(idm == -1)
				{
					for(int cp=st.GetLength()-1; cp >=0; cp--)
					{
						c = st.GetAt(cp);
						if(c == ' ')
						{
						st.Insert(cp,"\'");
						break;
						}
					}
				idm = st.FindOneOf("\'");//minute of dms
				}
				ids = st.GetLength() - 1;//second of dms
		}
							
		}
		*/
//	nud = (id == -1 || idm == -1 || ids == -1);
//nug = (ig == -1);
//	nur = (ir == -1);
//	nuh = (ih == -1 || ihm == -1 || ihs == -1);
	
//for grad
	if(angularInput == ang_grad)
	{
		st.SetAt(ig, ' ');
		str+=st;
		str.TrimRight();
		angularInput = ang_grad;
		return str;
	}
//for radian
	if(angularInput == ang_radian)
	{
		st.SetAt(ir, ' ');
		str+=st;
		str.TrimRight();
		angularInput = ang_radian;
		return str;
	}
//for degree
	if(angularInput == ang_dd)
	{
		st.SetAt(id, ' ');
		str+=st;
		str.TrimRight();
		angularInput = ang_dd;
		return str;
	}

// for dms
	CString degs = _T("");
	CString mins = _T("");
	CString secs = _T("");

// replace all d,m,s 	
	if(id != -1)
	{
	st.SetAt(id, ' ');
	degs = st.Left(id);
	nc=id;// running number of chars
	d = TRUE;
	}

	if(ih != -1)// unit in hms
	{
	st.SetAt(ih, ' ');
	degs = st.Left(ih);
	nc=ih;// running number of chars
//	h = TRUE;
	d = TRUE;
	}

	if(idm != -1)
	{
	if(d)
		nc++;// add 1 for a space separator
	st.SetAt(idm, ' ');
	mins = st.Mid(nc,idm-nc);
	nc=idm;
	d = TRUE;
	}
	if(ihm != -1)
	{
	if(d)
		nc++;// add 1 for a space separator
	st.SetAt(ihm, ' ');
	mins = st.Mid(nc,ihm-nc);
	nc=ihm;
	d = TRUE;
//	h = TRUE;
	}
	
	if(ids != -1)
	{
	if(d)
		nc++;// for a space separator
	st.SetAt(ids, ' ');
	secs = st.Right(lt - nc);
	d = TRUE;
	}
	if(ihs != -1)
	{
	if(d)
		nc++;// for a space separator
	st.SetAt(ihs, ' ');
	secs = st.Right(lt - nc);
	d = TRUE;
//	h = TRUE;
	}
	

	degs.Trim();
	mins.Trim();
	secs.Trim();
	degree = s2i(degs);
	minute = s2i(mins);
	second = s2d(secs);

	if(d)
	{
		str = degs;
		str.Append(_T(" "));
		str.Append(mins);
		str.Append(_T(" "));
		str.Append(secs);
		return str;
	}
	
	str =_T("00 00' 0.00");
	return str;

}

CString CDms::Q60ToHms(double time, BOOL Angular)
{
    CString string = _T("00 00 00.00");
	if(time ==0.0)
		return string;
	  
	double hr,mi, m, r = time;// duplicate
	int hour;
									
    r = fabs(r);// change to +ve
	m = modf(r,&hr);// take whole number
    m = modf(60.0 * m,&mi);// change integer part of minute
    second = float(60.0 * m);// rest as second
	degree = hour = int(hr);
	minute = int(mi);
    if( (minute == 60) && (second == 0.0))
	  {
	  degree++;
      hour++;
      minute = 0;
	  }
      

    if(minute >= 59.0)
	{ 
		if(second >= 59.0)
		{
		second = 0.0;
        minute = 0;
        hour++;
		degree++;
		}
	}
	else if(minute < 59.0)
	{
      if(second > 59.0)
	  {
      second = 0.0;
      minute++;
	  }
	} 
	
    if(time < 0.0)
	{
		  hour = -hour;
		  degree = -degree;
	}

	MakeResult(Angular);// output angular units ie dms
	return m_sResult;

}

CString CDms::Value(ANGULARTYPES type, int n )
{
	COutputSpecs os;
	angsign();
	int deg = abs(degree);
	int min = abs(minute);
	float sec = fabs(second);
	degrees = neg * (deg + min/60 + sec/3600.0);
	minutes = neg * (deg*60 + min + sec/60.0);
	seconds = neg * (deg*3600 + min*60 + sec);
	CString sResult;
	CString sf, s, s2;
//	char* sa =_itoa(n, CT2A(s.GetBuffer()), 10);s.Trim();// decimal place
	s =i2s(n);// decimal place
//	sa =_itoa(3+n, CT2A(s2.GetBuffer()), 10);s2.Trim();// whole number
	s2 =i2s(3+n);// whole number

	switch(m_angularType)
	{
		case ang_dms:// degree minutes second
			sf = _T("%03d° %02d\' %0") + s2 + _T(".") + s +_T("f\"");// angular, dms
			sResult.Format(sf, degree,min,sec);
			break;
		case ang_dm:
			sResult.Format(os.m_dmFormat, degree,min);
			break;
		case ang_d:
			sResult.Format(os.m_dFormat, degree);
			break;
		case ang_dmrup:// degree minutes with seconds round
			sResult.Format(os.m_dmFormat,degree, min + sec >= 30.0);
			break;
		case ang_drup:// degree with minute and second roundup
			sResult.Format(os.m_dFormat, deg + (min >= 30 + (sec >= 30)) );
			break;
		case ang_dd:// decimal degree
			sf = _T("%0") + s2 + _T(".") + s +_T("f\"");// angular, dd
			sResult.Format(sf, degrees);
			break;
		case ang_radian:// radian
			sResult.Format(os.m_radianFormat, radian);
			break;
		case ang_grad:// grad
			sf = _T("%20.") +s + _T("fg");// angular, grad
			sResult.Format(sf, radian * RADIAN_TO_GRAD);
			break;
		case ang_secs:
			sResult.Format(os.m_sFormat, seconds);
			break;
		case ang_mins:
			sResult.Format(os.m_mFormat, minutes);
			break;
		}
	s.ReleaseBuffer();
	sResult.Trim();
	return sResult;
}
int CDms::sepTerms(CString& strAngle, CStringArray& sArray)
{
	int curPos = 0;
	sArray.RemoveAll();
	sArray.SetSize(0);

	CString str = strAngle.Tokenize(_T(" dD'MmsSRdGr"), curPos);
	do
	{
		sArray.Add(str);
		str = strAngle.Tokenize(_T(" dD'MmsS"), curPos);
	} while (str != _T(""));

	return sArray.GetSize();

}
