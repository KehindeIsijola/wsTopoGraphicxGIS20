#include "GeocentricGeodetic.h"
#include "Spheroid.h"
#include "ProjectionException.h"

using namespace System;
namespace TopoGraphicxGIS
{
	namespace Projections
	{

		GeocentricGeodetic::GeocentricGeodetic(Spheroid ^gi)
		{
			_a = gi->EquatorialRadius;
			_b = gi->PolarRadius;
			_a2 = _a * _a;
			_b2 = _b * _b;
			_e2 = (_a2 - _b2) / _a2;
			_ep2 = (_a2 - _b2) / _b2;
		}

		void GeocentricGeodetic::GeodeticToGeocentric(array<array<double>^> ^points, int startIndex, int numPoints)
		{
			for (int i = startIndex; i < numPoints; i++)
			{
				points[i] = GeodeticToGeocentric(points[i]);

			}
		}

		array<double> ^GeocentricGeodetic::GeodeticToGeocentric(array<double> ^point)
		{
			double lon = point[0];
			double lat = point[1];
			double height = point[2];

			/*
			 * The function Convert_Geodetic_To_Geocentric converts geodetic coordinates
			 * (latitude, longitude, and height) to geocentric coordinates (X, Y, Z),
			 * according to the current ellipsoid parameters.
			 *
			 *    Latitude  : Geodetic latitude in radians                     (input)
			 *    Longitude : Geodetic longitude in radians                    (input)
			 *    Height    : Geodetic height, in meters                       (input)
			 *    X         : Calculated Geocentric X coordinate, in meters    (output)
			 *    Y         : Calculated Geocentric Y coordinate, in meters    (output)
			 *    Z         : Calculated Geocentric Z coordinate, in meters    (output)
			 *
			 */

			/*
			** Don't blow up if Latitude is just a little out of the value
			** range as it may just be a rounding issue.  Also removed longitude
			** test, it should be wrapped by cos() and sin().  NFW for PROJ.4, Sep/2001.
			*/
			if (lat < -PiOver2 && lat > -1.001 * PiOver2)
			{
				lat = -PiOver2;
			}
			else if (lat > PiOver2 && lat < 1.001 * PiOver2)
			{
				lat = PiOver2;
			}
			else if ((lat < -PiOver2) || (lat > PiOver2))
			{ // lat out of range
				throw gcnew ProjectionException(11);
			}


			if (lon > Math::PI)
			{
				lon -= (2 * Math::PI);
			}
			double sinLat = Math::Sin(lat);
			double cosLat = Math::Cos(lat);
			double sin2Lat = sinLat * sinLat; //  Square of sin(Latitude)
			double rn = _a / (Math::Sqrt(1.0e0 - _e2 * sin2Lat)); //  Earth radius at location
			double x = (rn + height) * cosLat * Math::Cos(lon);
			double y = (rn + height) * cosLat * Math::Sin(lon);
			double z = ((rn * (1 - _e2)) + height) * sinLat;

			return gcnew array<double> {x, y, z};

		}

		void GeocentricGeodetic::GeocentricToGeodetic(array<array<double>^> ^points, int startIndex, int numPoints)
		{
			for (int i = startIndex; i < numPoints; i++)
			{
				points[i] = GeocentricToGeodetic(points[i]);

			}
		}

		array<double> ^GeocentricGeodetic::GeocentricToGeodetic(array<double> ^point)
		{
			double lat;
			double lon;
			double height;

			double x = point[0];
			double y = point[1];
			double z = point[2];

			double cphi; // cos of searched geodetic latitude
			double sphi; // sin of searched geodetic latitude
			double sdphi; // end-criterium: addition-theorem of sin(Latitude(iter)-Latitude(iter-1))

			double p = Math::Sqrt(x * x + y * y);
			double rr = Math::Sqrt(x * x + y * y + z * z);

			/*	special cases for latitude and longitude */
			if (p / _a < genau)
			{

			   /*  special case, if P=0. (X=0., Y=0.) */
				lon = 0;

				/*  if (X,Y,Z)=(0.,0.,0.) then Height becomes semi-minor axis
				 *  of ellipsoid (=center of mass), Latitude becomes PI/2 */
				if (rr / _a < genau)
				{
					lat = Math::PI / 2;
					height = -_b;
					return gcnew array<double> {lon, lat, height};
				}
			}
			else
			{
				/*  ellipsoidal (geodetic) longitude
				 *  interval: -PI < Longitude <= +PI */
				lon = Math::Atan2(y, x);
			}

			/* --------------------------------------------------------------
			 * Following iterative algorithm was developped by
			 * "Institut f�r Erdmessung", University of Hannover, July 1988.
			 * Internet: www.ife.uni-hannover.de
			 * Iterative computation of CPHI,SPHI and Height.
			 * Iteration of CPHI and SPHI to 10**-12 radian resp.
			 * 2*10**-7 arcsec.
			 * --------------------------------------------------------------
			 */
			double ct = z / rr;
			double st = p / rr;
			double rx = 1.0 / Math::Sqrt(1.0 - _e2 * (2.0 - _e2) * st * st);
			double cphi0 = st * (1.0 - _e2) * rx;
			double sphi0 = ct * rx; // sin of start or old geodetic latitude in iterations
			int iter = 0;

			/* loop to find sin(Latitude) resp. Latitude
			 * until |sin(Latitude(iter)-Latitude(iter-1))| < genau */
			do
			{
				iter++;
				double rn = _a / Math::Sqrt(1.0 - _e2 * sphi0 * sphi0); // Earth radius at location

				/*  ellipsoidal (geodetic) height */
				height = p * cphi0 + z * sphi0 - rn * (1.0 - _e2 * sphi0 * sphi0);

				double rk = _e2 * rn / (rn + height);
				rx = 1.0 / Math::Sqrt(1.0 - rk * (2.0 - rk) * st * st);
				cphi = st * (1.0 - rk) * rx;
				sphi = ct * rx;
				sdphi = sphi * cphi0 - cphi * sphi0;
				cphi0 = cphi;
				sphi0 = sphi;
			} while (sdphi * sdphi > genau2 && iter < maxiter);

			/*	ellipsoidal (geodetic) latitude */
			lat = Math::Atan(sphi / Math::Abs(cphi));
			return gcnew array<double>{lon, lat, height};
		}
	}
}
