#include "Reproject.h"
#include "ProjectionInfo.h"
#include "ProjectionException.h"
#include "GeocentricGeodetic.h"
#include "Proj4Ellipsoids.h"
#include "Spheroid.h"
#include "Datum.h"
#include "DatumTypes.h"
#include "GridShift.h"

using namespace System;
namespace TopoGraphicxGIS
{
	namespace Projections
	{

		void Reproject::ReprojectPoints(array<array<double>^> ^points, ProjectionInfo ^source, ProjectionInfo ^dest, int startIndex, int numPoints)
		{


			double toMeter = source->Unit->Meters;

			// Geocentric coordinates are centered at the core of the earth.  Z is up toward the north pole.
			// The X axis goes from the center of the earth through greenwich.
			// The Y axis passes through 90E. 
			// This section converts from geocentric coordinates to geodetic ones if necessary.
			if (source->IsGeocentric)
			{
				if (points[0].Length < 3)
				{
					throw gcnew ProjectionException(45);
				}
				for (int i = startIndex; i < numPoints; i++)
				{
					if (toMeter != 1)
					{
						points[i][0] *= toMeter;
						points[i][1] *= toMeter;
					}
				}
				GeocentricGeodetic ^g = gcnew GeocentricGeodetic(source->GeographicInfo->Datum->Spheroid);
				g->GeocentricToGeodetic(points, startIndex, numPoints);
			}

			// Transform source points to lat/long if they are not already
			if (!source->IsLatLon)
			{
				ConvertToLatLon(source, points, startIndex, numPoints);
			}
			double fromGreenwich = source->GeographicInfo->Meridian->Longitude * source->GeographicInfo->Unit->Radians;
			if (fromGreenwich != 0)
			{
				for (int i = startIndex; i < numPoints; i++)
				{
					if (points[i][0] != double::PositiveInfinity)
					{
						points[i][0] += fromGreenwich;
					}
				}
			}
			// TO DO: DATUM TRASNFORM IF NEEDED


			// Adjust to new prime meridian if there is one in the destination cs
			fromGreenwich = dest->GeographicInfo->Meridian->Longitude * dest->GeographicInfo->Unit->Radians;
			if (fromGreenwich != 0)
			{
				for (int i = startIndex; i < numPoints; i++)
				{
					if (points[i][0] != double::PositiveInfinity)
					{
						points[i][0] -= fromGreenwich;
					}
				}
			}

			if (dest->IsGeocentric)
			{
				if (points[0].Length < 3)
				{
					throw gcnew ProjectionException(45);
				}
				GeocentricGeodetic ^g = gcnew GeocentricGeodetic(dest->GeographicInfo->Datum->Spheroid);
				g->GeodeticToGeocentric(points, startIndex, numPoints);
				double frmMeter = 1 / dest->Unit->Meters;
				if (frmMeter != 1)
				{
					for (int i = startIndex; i < numPoints; i++)
					{
						if (points[i][0] != double::PositiveInfinity)
						{
							points[i][0] *= frmMeter;
							points[i][1] *= frmMeter;
						}
					}
				}
			}
			else
			{
				if (!dest->IsLatLon)
				{
					ConvertToProjected(dest, points, startIndex, numPoints);
				}
			}
		}

		void Reproject::ConvertToProjected(ProjectionInfo ^dest, array<array<double>^> ^points, int startIndex, int numPoints)
		{
			double frmMeter = 1 / dest->Unit->Meters;
			bool geoc = dest->Geoc;
			double lam0 = dest->GetLam0();
			double roneEs = 1 / (1 - dest->GeographicInfo->Datum->Spheroid->EccentricitySquared());
			bool over = dest->Over;
			double x0 = 0;
			double y0 = 0;
			if (dest->FalseEasting.HasValue)
			{
				x0 = dest->FalseEasting.Value;
			}
			if (dest->FalseNorthing.HasValue)
			{
				y0 = dest->FalseNorthing.Value;
			}
			double a = dest->GeographicInfo->Datum->Spheroid->EquatorialRadius;
			for (int i = startIndex; i < numPoints; i++)
			{
				array<double> ^lp = points[i];
				double t = Math::Abs(lp[1] - Math::PI / 2);
				if (t < Eps || Math::Abs(lp[0]) > 10)
				{
					lp[X] = double::PositiveInfinity;
					lp[Y] = double::PositiveInfinity;
					continue;
				}
				if (Math::Abs(t) <= Eps)
				{
					lp[Phi] = lp[Phi] < 0 ? -Math::PI / 2 : Math::PI / 2;
				}
				else if (geoc)
				{
					lp[Phi] = Math::Atan(roneEs * Math::Tan(lp[Phi]));
				}
				lp[Lam] -= lam0;
				if (!over)
				{
					lp[Lam] = Adjlon(lp[Lam]);
				}

			}

			// break this out because we don't want a chatty call to extension transforms
			dest->Transform->Forward(points, startIndex, numPoints);

			for (int i = startIndex; i < numPoints; i++)
			{

				points[i][X] = frmMeter * (a * points[i][X] + x0);
				points[i][Y] = frmMeter * (a * points[i][Y] + y0);

			}
		}

		void Reproject::DatumTransform(ProjectionInfo ^source, ProjectionInfo ^dest, array<array<double>^> ^points, int startIndex, int numPoints)
		{
			Spheroid ^wgs84 = gcnew Spheroid(Proj4Ellipsoids::WGS_1984);
			Datum ^sDatum = source->GeographicInfo->Datum;
			Datum ^dDatum = dest->GeographicInfo->Datum;
			array<array<double>^> ^zPoints = gcnew array<array<double>^>(points->Length);
			bool zIsTemp = false;
			/* -------------------------------------------------------------------- */
			/*      We cannot do any meaningful datum transformation if either      */
			/*      the source or destination are of an unknown datum type          */
			/*      (ie. only a +ellps declaration, no +datum).  This is new        */
			/*      behavior for PROJ 4.6.0.                                        */
			/* -------------------------------------------------------------------- */
			if (sDatum->DatumType == DatumTypes::Unknown || dDatum->DatumType == DatumTypes::Unknown)
			{
				return;
			}

			/* -------------------------------------------------------------------- */
			/*      Short cut if the datums are identical.                          */
			/* -------------------------------------------------------------------- */
			if (sDatum->Matches(dDatum))
			{
				return;
			}

			double srcA = sDatum->Spheroid->EquatorialRadius;
			double srcEs = sDatum->Spheroid->EccentricitySquared();

			double dstA = dDatum->Spheroid->EquatorialRadius;
			double dstEs = dDatum->Spheroid->EccentricitySquared();



			/* -------------------------------------------------------------------- */
			/*      Create a temporary Z value if one is not provided.              */
			/* -------------------------------------------------------------------- */
			if (points[0].Length > 2)
			{
				zPoints = points;
			}
			else
			{
				for (int i = startIndex; i < numPoints; i++)
				{
					zPoints[i] = gcnew array<double>{points[i][0], points[i][1], 0};
				}
				zIsTemp = true;
			}


			/* -------------------------------------------------------------------- */
			/*	If this datum requires grid shifts, then apply it to geodetic   */
			/*      coordinates.                                                    */
			/* -------------------------------------------------------------------- */
			if (sDatum->DatumType == DatumTypes::GridShift)
			{

			//        pj_apply_gridshift( pj_param(srcdefn->params,"snadgrids").s, 0, 
			//                            point_count, point_offset, x, y, z );

				GridShift::Apply(source->GeographicInfo->Datum->NadGrids, false, points, startIndex, numPoints);

				srcA = wgs84->EquatorialRadius;
				srcEs = wgs84->EccentricitySquared();
			}

			if (dDatum->DatumType == DatumTypes::GridShift)
			{
				dstA = wgs84->EquatorialRadius;
				dstEs = wgs84->EccentricitySquared();
			}

			/* ==================================================================== */
			/*      Do we need to go through geocentric coordinates?                */
			/* ==================================================================== */

			if (srcEs != dstEs || srcA != dstA || sDatum->DatumType == DatumTypes::Param3 || sDatum->DatumType == DatumTypes::Param7 || dDatum->DatumType == DatumTypes::Param3 || dDatum->DatumType == DatumTypes::Param7)
			{
				/* -------------------------------------------------------------------- */
				/*      Convert to geocentric coordinates.                              */
				/* -------------------------------------------------------------------- */

				GeocentricGeodetic ^gc = gcnew GeocentricGeodetic(sDatum->Spheroid);
				gc->GeodeticToGeocentric(zPoints, startIndex, numPoints);


				/* -------------------------------------------------------------------- */
				/*      Convert between datums.                                         */
				/* -------------------------------------------------------------------- */

				if (sDatum->DatumType == DatumTypes::Param3 || sDatum->DatumType == DatumTypes::Param7)
				{

					// pj_geocentric_to_wgs84( srcdefn, point_count, point_offset,x,y,z);

				}
				if (dDatum->DatumType == DatumTypes::Param3 || dDatum->DatumType == DatumTypes::Param7)
				{
					// pj_geocentric_from_wgs84( dstdefn, point_count,point_offset,x,y,z);
				}

				/* -------------------------------------------------------------------- */
				/*      Convert back to geodetic coordinates.                           */
				/* -------------------------------------------------------------------- */

				gc = gcnew GeocentricGeodetic(dDatum->Spheroid);
				gc->GeodeticToGeocentric(zPoints, startIndex, numPoints);

			}

			/* -------------------------------------------------------------------- */
			/*      Apply grid shift to destination if required.                    */
			/* -------------------------------------------------------------------- */
			if (dDatum->DatumType == DatumTypes::GridShift)
			{
				//        pj_apply_gridshift( pj_param(dstdefn->params,"snadgrids").s, 1,
				//                            point_count, point_offset, x, y, z );
				GridShift::Apply(dest->GeographicInfo->Datum->NadGrids, true, points, startIndex, numPoints);
			}

			if (zIsTemp)
			{
				for (int i = startIndex; i < numPoints; i++)
				{
					points[i][0] = zPoints[i][0];
					points[i][1] = zPoints[i][1];
				}
			}
		}

		void Reproject::ConvertToLatLon(ProjectionInfo ^source, array<array<double>^> ^points, int startIndex, int numPoints)
		{
			double toMeter = 1.0;
			if (source->Unit != nullptr)
			{
				toMeter = source->Unit->Meters;
			}
			double oneEs = 1 - source->GeographicInfo->Datum->Spheroid->EccentricitySquared();
			double ra = 1 / source->GeographicInfo->Datum->Spheroid->EquatorialRadius;
			double x0 = 0;
			if (source->FalseEasting.HasValue)
			{
				x0 = source->FalseEasting.Value;
			}
			double y0 = 0;
			if (source->FalseNorthing.HasValue)
			{
				y0 = source->FalseNorthing.Value;
			}
			for (int i = startIndex; i < numPoints; i++)
			{
				array<double> ^xy = points[i];
				if (xy[0] == double::PositiveInfinity || xy[1] == double::PositiveInfinity)
				{
					points[i][Lam] = double::PositiveInfinity;
					points[i][Phi] = double::PositiveInfinity;
					// This might be error worthy, but not sure if we want to throw an exception here
					continue;

				}
				// descale and de-offset
				xy[0] = (xy[0] * toMeter - x0) * ra;
				xy[1] = (xy[1] * toMeter - y0) * ra;

			}


			source->Transform->Inverse(points, startIndex, numPoints);

			for (int i = startIndex; i < numPoints; i++)
			{
				if (source->CentralMeridian.HasValue)
				{
					points[i][Lam] += source->CentralMeridian.Value * source->GeographicInfo->Unit->Radians;
				}
				points[i][Lam] = Adjlon(points[i][Lam]);
				if (source->Geoc && Math::Abs(Math::Abs(points[i][Phi]) - Math::PI / 2) > Eps)
				{
					points[i][Phi] = Math::Atan(oneEs * Math::Tan(points[i][Phi]));
				}

			}
		}

		double Reproject::Adjlon(double lon)
		{
			if (Math::Abs(lon) <= Math::PI)
			{
				return (lon);
			}
			lon += Math::PI; // adjust to 0..2pi rad
			lon -= 2 * Math::PI * Math::Floor(lon / (2 * Math::PI)); // remove integral # of 'revolutions'
			lon -= Math::PI; // adjust back to -pi..pi rad
			return (lon);
		}
	}
}
