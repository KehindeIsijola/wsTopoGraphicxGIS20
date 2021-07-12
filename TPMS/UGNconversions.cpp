// UGNconversions.cpp: implementation of the CUGNconversions class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "..\TpSymbols.h"
#include "tpms.h"
#include "UGNconversions.h"
#include <cmath>

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif


//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CUGNconversions::CUGNconversions()
{
	m_longitude = 0;
	m_latitude = 0;
	m_LtmEasting = 0;
	m_LtmEasting = 0;
}

CUGNconversions::~CUGNconversions()
{

}

void CUGNconversions::GeoToUtm()
{
	m_fe = m_UtmFalseEasting;
	m_fn = m_UtmFalseNorthing;
	m_sf = m_UtmScaleFactor;
	m_cm = m_UtmCentralMeridian;
	ProjectionCoordinates();
	m_UtmNorthing = m_Y;
	m_UtmEasting = m_X;
}

void CUGNconversions::GeoToLtm()
{
//converts geographical coordinates to projection
	m_fe = m_LtmFalseEasting;
	m_fn = m_LtmFalseNorthing;
	m_sf = m_LtmScaleFactor;
	m_cm = m_LtmCentralMeridian;
	ProjectionCoordinates();
	m_LtmNorthing = m_Y;
	m_LtmEasting = m_X;
}	


void CUGNconversions::LtmToGeo()
{
	m_fe = m_LtmFalseEasting;
	m_fn = m_LtmFalseNorthing;
	m_sf = m_LtmScaleFactor;
	m_cm = m_LtmCentralMeridian;
	Geogra(m_LtmNorthing,m_LtmEasting);
}

void CUGNconversions::UtmToGeo()
{
	m_fe = m_UtmFalseEasting;
	m_fn = m_UtmFalseNorthing;
	m_sf = m_UtmScaleFactor;
	m_cm = m_UtmCentralMeridian;
	Geogra(m_UtmNorthing,m_UtmEasting);
}

void CUGNconversions::LtmToUtm()
{
	LtmToGeo();// compute geodetic coordinates
	GeoToUtm();// compute UTM coordinates

}

void CUGNconversions::UtmToLtm()
{
	UtmToGeo();// compute geodetic coordinates
	GeoToLtm();// compute NNO coordinates

}

int CUGNconversions::utmzone()
{// converts longitudes -PI < l < +PI to utm zone
    double zone = (PI + m_longitude) * RADIAN_TO_DEGREE;

	  if(fmod(zone , 6.0) > 0.0)
		  return int(zone / 6.0) + 1;
	  else
		return int(zone / 6.0);
}

int CUGNconversions::GetUtmZone(double lon)
{// converts longitudes -PI < l < +PI to utm zone
	double zone = (PI + lon) * RADIAN_TO_DEGREE;

//	if (fmod(zone, 6.0) > 0.0)
//		return int(zone / 6.0) + 1;
//	else
//		return int(zone / 6.0);

	return floor(zone / 6.0);
}

int CUGNconversions::GetUtmCM(int zone)
{
	return (zone * 6 - 183);
}

double CUGNconversions::GetUTMFN(double lat)
{
	if (lat < 0.0)// southern hemisphere
		return 10000000.00;
	return 0.0;
}

double CUGNconversions::GetUTMFE()
{
	return 500000.00;
}

void CUGNconversions::Geogra(double& yy, double& xx)
{
//computes geographic coordinates
    double M,mu,e1,fp,e2;
	double ep,J1,J2,J3,J4;
	double Q1,Q2,Q3,Q4,Q5,Q6,Q7;
	double C1,T1,R0,R1,N1,D;

	e2 = 2.0 * m_f - m_f * m_f;
	double e4=e2*e2;
	double e6=e4*e2;
	M=(yy/m_sf+m_fn); //meridional arc, fn = 0 for north hemi 10000000 for south hemi
	mu=M/(m_a*(1.0-e2/4.0-3.0*e4/64.0-5.0*e6/256.0));
	e1=(1.0-sqrt(1.0-e2))/(1.0+sqrt(1.0-e2));
	J1 = (3.0*e1/2.0-27.0*pow(e1,3.0)/32.0);
	J2=(21.0*pow(e1,2.0)/16.0-55.0*pow(e1,4.0)/32.0);
	J3=(151.0*pow(e1,3.0)/96.0);
	J4=(1097.0*pow(e1,4.0)/512.0);
	fp=mu+J1*sin(2.0*mu)+J2*sin(4.0*mu)+J3*sin(6.0*mu)+J4*sin(8*mu);
	ep = (2.0 * m_f - m_f * m_f) / (1.0 - 2.0 * m_f + m_f * m_f);

	C1=ep*pow(cos(fp),2.0);
	T1=pow(tan(fp),2.0);
	R0=sqrt( pow((1.0-e2*pow(sin(fp),2.0)),3.0));
	R1=m_a*(1.0-e2)/R0;
	N1=m_a/sqrt(1.0-e2*pow(sin(fp),2.0));
	D = (xx-m_fe)/(N1*m_sf);// fe = 500000.0 for utm
	Q1=N1*tan(fp)/R1;
	Q2=pow(D,2.0)/2.0;
	Q3=(5.0+3.0*T1+10.0*C1-4.0*pow(C1,2.0)-9.0*ep)*pow(D,4.0)/24.0;
    Q4=(61.0+90.0*T1+298.0*C1+45.0*pow(T1,2.0)-3.0*pow(C1,2.0)-252.0*ep)*pow(D,6.0)/720.0;
	Q5=D;
    Q6=(1.0+2.0*T1+C1)*pow(D,3.0)/6.0;
	Q7=(5.0-2*C1+28.0*T1-3.0*pow(C1,2.0)+8.0*ep+24.0*pow(T1,2.0))*pow(D,5.0)/120.0;

	m_latitude = fp-Q1*(Q2-Q3+Q4);
	m_longitude=m_cm+(Q5-Q6+Q7)/cos(fp);	
}


void CUGNconversions::Geogras(double& yy, double& xx, double& pv, double& mr)
{
//computes geographic coordinates
    double a0, a1, a2, a4, a6, a8, latitude;
	double ep, C, E, w, P0, P1, B0, B0MW;

	ep = (2.0 * m_f - m_f * m_f) / (1.0 - 2.0 * m_f + m_f * m_f);
	bparm(a0,a1,a2,a4,a6,a8,ep);
    C = m_a / (1.0 - m_f);
    E = (xx - m_fe) / m_sf;// fe is possitive from cm
    w = (yy + m_fn) / m_sf;// fn is positive from eq
    P0 = w / (a0 * C);
    int iter = 0;
	do 
	  {
      B0 = batlen(P0, m_a, m_f);
      P1 = P0 + (w - B0 ) / (a0 * C);
      B0MW = B0 - w;
      P0 = P1;
      if(fabs(B0MW) < 0.00000000001)
		  break;
      iter++;
	  }while(iter < 100);

    latitude = P1;
    double CP = cos(latitude);
    double SP = sin(latitude);
    double TP = tan(latitude);
    double  V = sqrt(1.0+ep*cos(latitude)*cos(latitude));
    double  rv=C/V;// prime vertical radius
    double  rm=C/(V*V*V);// meridinal radius
 
	double R = sqrt(rv * rm);//MeanRadius;
    double B1 = 1.0 / C * sqrt(pow(1.0/CP,2.0) + ep);
    double B2 = -0.5 * B1 * B1 * SP * CP * (1.+ ep * CP * CP);
    double B3 = -(1.0/6.0) * pow(B1,3.0) * (2.- CP * CP + ep * pow(CP, 4.0));
    double B4 = - (1./12.) * B1 * B1 * B2 * ( 3.0 + (2.0 - 9.0 * ep)*CP * CP +10.0 *ep * pow(CP,4.0) - 4.0 * ep *ep * pow(CP,6.0));
    double B5 = (1./120.0) * pow(B1,5.0) * (24.-20.0 * CP * CP + (1.0 + 8.0 * ep)*pow(CP,4.0) - 2.0 * ep * pow(CP,6.0));
    double B6 = - (1./360.0) * pow(B1,4.0) * B2 * (45.0 + 16.0 * pow(CP,4.0));
    m_latitude = latitude + B2 * E * E + B4 * pow(E,4.0) + B6 * pow(E,6.0);
    m_longitude = m_cm + B1 * E + B3 * pow(E,3.0) + B5 * pow(E,5.0);
}

int CUGNconversions::EPSGCode(double lon, double lat)
{
	int epsg_code = 32600;
	int zone = GetUtmZone(lon);
	epsg_code += zone;
	if (lat < 0.0)// south
		epsg_code += 100;
	return epsg_code;
}
void CUGNconversions::ProjectionCoordinates()
{
//converts geographical coordinates to projection
 
    double e2,ep2,ep4,n;
	double R0,rho,nu,p,M;
	double K1,K2,K3,K4,K5;
	
	e2 = 2.0 * m_f - m_f * m_f;
	ep2 = e2/(1.0 - e2);
	ep4 = ep2*ep2;
    n = m_f/(2.0-m_f);
	R0=sqrt( pow((1.0-e2*pow(sin(m_latitude),2.0)),3.0));
	rho=m_a*(1.0-e2)/R0;
	nu=m_a/sqrt(1.0-e2*pow(sin(m_latitude),2.0));
	p = m_longitude - m_cm;

// calculate the Meridional arc
	double sinl=sin(m_latitude);
	double cosl=cos(m_latitude);
	double tanl=tan(m_latitude);
	double e4=e2*e2;
	double e6=e4*e2;
	double sin2l = sin(2.0*m_latitude);
	double sin4l = sin(4.0*m_latitude);
	double sin6l = sin(6.0*m_latitude);

	M = m_a*(
		(1.0-e2/4.0-3.0*e4/64.0-5.0*e6/256.0)*m_latitude-
		(3.0*e2/8.0+3.0*e4/32.0+45*e6/1024.0)*sin2l+
		(15.0*e4/256.0+45.0*e6/1024.0)*sin4l-
		(35.0*e6/3072.0)*sin6l
		);

	K1=m_sf*M;
	K2=m_sf*nu*sinl*cosl/2.0;
	K3=(m_sf*nu*sinl*pow(cosl,3.0)/24.0)*(5.0-pow(tanl,2.0)+9.0*ep2*pow(cosl,2.0)+4.0*ep4*pow(cosl,4.0));
	K4=m_sf*nu*cosl;
	K5=(m_sf*nu*pow(cosl,3.0)/6.0)*(1.0-pow(tanl,2.0)+ep2*pow(cosl,2.0));

    m_X=K4*p+K5*pow(p,3.0) + m_fe;// fe is +ve from cm
    m_Y=K1+K2*pow(p,2.0)+K3*pow(p,4.0) - m_fn*m_sf;// fn is +ve eq
}
void CUGNconversions::UTMProjectionCoordinates(double& X, double& Y, double lon, double lat, double f, double cm, double sf, double a, bool opA)
{
	//converts geographical coordinates to projection
	double fn = GetUTMFN(lat);
	double fe = GetUTMFE();
	if (opA)
	{
		double e2, ep2, ep4, n;
		double R0, rho, nu, p, M;
		double K1, K2, K3, K4, K5;
		e2 = 2.0 * f - f * f;
		ep2 = e2 / (1.0 - e2);
		ep4 = ep2 * ep2;
		n = f / (2.0 - f);
		R0 = sqrt(pow((1.0 - e2 * pow(sin(lat), 2.0)), 3.0));
		rho = a * (1.0 - e2) / R0;
		nu = a / sqrt(1.0 - e2 * pow(sin(lat), 2.0));
		p = lon - cm;

		// calculate the Meridional arc
		double sinl = sin(lat);
		double cosl = cos(lat);
		double tanl = tan(lat);
		double e4 = e2 * e2;
		double e6 = e4 * e2;
		double sin2l = sin(2.0*lat);
		double sin4l = sin(4.0*lat);
		double sin6l = sin(6.0*lat);

		M = a * (
			(1.0 - e2 / 4.0 - 3.0*e4 / 64.0 - 5.0*e6 / 256.0)*lat -
			(3.0*e2 / 8.0 + 3.0*e4 / 32.0 + 45 * e6 / 1024.0)*sin2l +
			(15.0*e4 / 256.0 + 45.0*e6 / 1024.0)*sin4l -
			(35.0*e6 / 3072.0)*sin6l
			);

		K1 = sf * M;
		K2 = sf * nu*sinl*cosl / 2.0;
		K3 = (sf*nu*sinl*pow(cosl, 3.0) / 24.0)*(5.0 - pow(tanl, 2.0) + 9.0*ep2*pow(cosl, 2.0) + 4.0*ep4*pow(cosl, 4.0));
		K4 = sf * nu*cosl;
		K5 = (sf*nu*pow(cosl, 3.0) / 6.0)*(1.0 - pow(tanl, 2.0) + ep2 * pow(cosl, 2.0));

		X = K4 * p + K5 * pow(p, 3.0) + 500000.00;// fe is +ve from cm
		Y = K1 + K2 * pow(p, 2.0) + K3 * pow(p, 4.0) - (lon < 0.0 ? 10000000.00 : 0.0 ) *sf;// fn is +ve eq
	}
	else
	{
		double W, B, DL, CP, SP, W4, CP2, CP4, CP6;
		double C, C1, C2, C3, C4, C5, C6;
		W = (2.0 * f - f * f) / pow(1.0 - f, 2.0);
		C = a / (1.0 - f);
		B = batlen(lat, a, f);
		DL = lon - cm;
		CP = cos(lat);
		SP = sin(lat);
		W4 = W * W;
		CP2 = CP * CP;
		CP4 = CP2 * CP2;
		CP6 = CP4 * CP2;
		C1 = C / sqrt(pow(1.0 / CP, 2.0) + W);
		C2 = 0.5 * C1 * SP;
		C3 = (1.0 / 6.0) * C1 * (-1.0 + 2.0 * CP2 + W * CP4);
		C4 = (1.0 / 12.0)*C2*(-1.0 + 6.0*CP2 + 9.0*W*CP4 + 4.0*W4*CP6);
		C5 = (1.0 / 120.0)*C1*(1.0 - 20.0*CP2 + (19.0 - 58.0*W)*CP4 + 72.0*W*CP6);
		C6 = (1.0 / 360.0)*C2*(1.0 - 60.0*CP2 + (59.0 - 330.0*W)*CP4 + 600.0*W*CP6);
		X = sf * (C1*DL + C3 * pow(DL, 3.0) + C5 * pow(DL, 5.0)) + 500000.00;// fe is +ve from cm
		Y = sf * (B + C2 * DL*DL + C4 * pow(DL, 4.0) + C6 * pow(DL, 6.0)) - (lon < 0.0 ? 10000000.00 : 0.0) *sf;// fn is +ve eq

	}

}

double CUGNconversions::batlen(double lat, double a, double f)
{
	double W, C, a0, a1, a2, a4, a6, a8;
	double CP, SP, SP2, SP4, SP6, SP8;
	W = (2.0 * f - f * f) / (1.0 - 2.0 * f + f * f);
	C = a / (1.0 - f);
	bparm(a0, a1, a2, a4, a6, a8, W);
	CP = cos(lat);
	SP = sin(lat);
	SP2 = SP * SP;
	SP4 = SP2 * SP2;
	SP6 = SP4 * SP2;
	SP8 = SP4 * SP4;
	//computation of B ***
	return a0 * C*lat - a1 * C*SP*CP*(1.0 + a2 * SP2 + a4 * SP4 + a6 * SP6 + a8 * SP8);
}

void CUGNconversions::ProjectionCoordinate()
{
//converts geographical coordinates to projection
 
    double W, B, DL, CP, SP, W4, CP2, CP4,CP6;
	double C, C1, C2, C3, C4, C5, C6;
	W = (2.0 * m_f - m_f * m_f) / pow(1.0 - m_f, 2.0);
    C = m_a / (1.0 - m_f);
    B = batlen(m_latitude, m_a, m_f);
    DL = m_longitude - m_cm;
    CP = cos(m_latitude);
    SP = sin(m_latitude);
    W4 = W * W;
    CP2 = CP * CP;
    CP4 = CP2 * CP2;
    CP6 = CP4 * CP2;
    C1 = C /sqrt(pow(1.0 / CP , 2.0) + W);
    C2 = 0.5 * C1 * SP;
    C3 = (1.0/6.0) * C1 * (-1.0 + 2.0 * CP2 + W * CP4);
    C4=(1.0/12.0)*C2*(-1.0+6.0*CP2+9.0*W*CP4+4.0*W4*CP6);
    C5=(1.0/120.0)*C1*(1.0-20.0*CP2+(19.0-58.0*W)*CP4+72.0*W*CP6);
    C6=(1.0/360.0)*C2*(1.0-60.0*CP2+(59.0-330.0*W)*CP4+600.0*W*CP6);
    m_X=m_sf*(C1*DL+C3*pow(DL,3.0)+C5*pow(DL,5.0)) + m_fe;// fe is +ve from cm
    m_Y=m_sf*(B+C2*DL*DL+C4*pow(DL,4.0)+C6*pow(DL,6.0)) - m_fn;// fn is +ve eq
}

int CUGNconversions::ltmbelt()
{
 
 	if(m_longitude > 2.50 * DEGREE_TO_RADIAN && m_longitude < 6.5 * DEGREE_TO_RADIAN)
     return 1;
    else if(m_longitude > 6.50 * DEGREE_TO_RADIAN && m_longitude < 10.5 * DEGREE_TO_RADIAN)
    return 2;
    else if(m_longitude > 10.50 * DEGREE_TO_RADIAN && m_longitude < 14.5 * DEGREE_TO_RADIAN)
    return 3;
 	else
 	return 4;
}

void CUGNconversions::SetpConstants(double sf, double cm, double fn, double fe, BOOL utm)
{// set grid projection constants
	if(utm)
	{
		m_UtmFalseEasting = fe;
		m_UtmFalseNorthing = fn;
		m_UtmScaleFactor = sf;
		m_UtmCentralMeridian = cm;
	}
	else
	{
		m_LtmFalseEasting = fe;
		m_LtmFalseNorthing = fn;
		m_LtmScaleFactor = sf;
		m_LtmCentralMeridian = cm;
	}

}

void CUGNconversions::SetUtmNE(double n, double e)
{// set utm coordinates
	m_UtmNorthing = n;
	m_UtmEasting = e;

}

void CUGNconversions::SetLtmNE(double n, double e)
{// set ltm coordinates
	m_LtmNorthing = n;
	m_LtmEasting = e;

}

void CUGNconversions::SeteConstants(double a, double f)
{// ellipsoidal constants
	m_a = a;
	m_f = f;
}

void CUGNconversions::Setgeo(double lat, double lon)
{// set geographic coordinates
	m_longitude = lon;
	m_latitude = lat;
}


