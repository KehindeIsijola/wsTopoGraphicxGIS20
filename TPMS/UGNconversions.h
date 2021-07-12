// UGNconversions.h: interface for the CUGNconversions class.
//
//////////////////////////////////////////////////////////////////////

#pragma once

#ifdef TPMS_IMPL
   #define CLASS_DECL_TPMS   __declspec(dllexport)
#else
   #define CLASS_DECL_TPMS   __declspec(dllimport)
#endif

class  CLASS_DECL_TPMS CUGNconversions  
{
public:
	void Setgeo(double lat, double lon);
	void SeteConstants(double a, double f);
	void SetLtmNE(double n, double e);
	void SetUtmNE(double n, double e);
	void SetpConstants(double sf, double cm, double fn, double fe, BOOL utm = TRUE);
	double m_longitude;
	double m_latitude;
	double m_LtmEasting;
	double m_LtmNorthing;
	double m_UtmEasting;
	double m_UtmNorthing;
	void UtmToLtm();// Utm = Universal Transverse Mercator to
	void LtmToUtm();// Ltm = Local Transverse Maercator grid
	void UtmToGeo();// Geo = Geodetic coordinates conversions
	void LtmToGeo();// Ltm to geo conversions
	void GeoToLtm();// geo to Ltm conversions
	void GeoToUtm();// geo to Utm conversions
	CUGNconversions();
	virtual ~CUGNconversions();
	void Geogra(double& yy, double& xx);
	void Geogras(double& yy, double& xx, double& pv, double& mr);
	int GetUtmCM(int zone);
	double GetUTMFN(double lat);
	double GetUTMFE();
	// get utm zon give longitude
	int GetUtmZone(double lon);
	// get epsgcode given longitude and latitude
	int EPSGCode(double lon, double lat);
	// lon = longitude in radian
	// lat = latitude in radian
	// f = flattening
	// cm = central meridian in radian
	// sf = central scale factor
	// a = prime vertical radius in metre
	void UTMProjectionCoordinates(double& X, double& Y, double lon, double lat, double f, double cm, double sf, double a, bool opA=false);
private:
	double batlen(double lat, double a, double f);
	double m_UtmCentralMeridian;
	double m_UtmScaleFactor;
	double m_UtmFalseNorthing;
	double m_UtmFalseEasting;
	double m_LtmCentralMeridian;
	double m_LtmFalseNorthing;
	double m_LtmFalseEasting;
	double m_LtmScaleFactor;
	double m_f;
	double m_cm;
	double m_sf;
	double m_fn;
	double m_fe;
	double m_a;
	int ltmbelt();
	double m_X;
	double m_Y;
	void ProjectionCoordinate();
	void ProjectionCoordinates();

	int utmzone();
};


