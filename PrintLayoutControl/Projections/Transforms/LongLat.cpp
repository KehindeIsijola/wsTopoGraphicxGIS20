using namespace System;

#include "LongLat.h"
#include "../ProjectionInfo.h"

namespace TopoGraphicxGIS
{
	namespace Projections
	{

		LongLat::LongLat()
		{
			Proj4Name = "lonlat";
			Proj4Aliases = gcnew array<String^> {"latlon", "longlat", "latlong"};
			Name = "WGS84";
		}

		void LongLat::OnForward(array<double> ^lp, array<double> ^xy)
		{
			xy[X] = (lp[Lambda] / A) * _fromRadians;
			xy[Y] = (lp[Phi] / A) * _fromRadians;
		}

		void LongLat::OnInverse(array<double> ^xy, array<double> ^lp)
		{
			lp[Lambda] = xy[X] * A * _toRadians;
			lp[Phi] = xy[Y] * A * _toRadians;
		}

		void LongLat::OnInit(ProjectionInfo ^projInfo)
		{
			_toRadians = projInfo->GeographicInfo->Unit->Radians;
			_fromRadians = 1 / _toRadians;
		}
	}
}
