using namespace System;

#include "GeographicInfo.h"
#include "Datum.h"
#include "Meridian.h"
#include "AngularUnit.h"

using namespace System::Collections::Generic;
using namespace TopoGraphicxGIS::Drawing;
namespace TopoGraphicxGIS
{
	namespace Projections
	{

		GeographicInfo::GeographicInfo()
		{
			_datum = gcnew Datum();
			_meridian = gcnew Meridian();
			_unit = gcnew AngularUnit();
		}

		TopoGraphicxGIS::Projections::Datum ^GeographicInfo::Datum::get()
		{
			return _datum;
		}

		void GeographicInfo::Datum::set(TopoGraphicxGIS::Projections::Datum ^value)
		{
			_datum = value;
		}

		TopoGraphicxGIS::Projections::Meridian ^GeographicInfo::Meridian::get()
		{
			return _meridian;
		}

		void GeographicInfo::Meridian::set(TopoGraphicxGIS::Projections::Meridian ^value)
		{
			_meridian = value;
		}

		String ^GeographicInfo::Name::get()
		{
			return _name;
		}

		void GeographicInfo::Name::set(String ^value)
		{
			_name = value;
		}

		AngularUnit ^GeographicInfo::Unit::get()
		{
			return _unit;
		}

		void GeographicInfo::Unit::set(AngularUnit ^value)
		{
			_unit = value;
		}

		String ^GeographicInfo::ToEsriString()
		{
			return R"(GEOGCS[")" + _name + R"(",)" + Datum->ToEsriString() + "," + Meridian->ToEsriString() + "," + Unit->ToEsriString() + "]";
		}

		void GeographicInfo::ReadEsriString(String ^esriString)
		{
			if (esriString->Contains("GEOGCS") == false)
			{
				return;
			}
			int iStart = esriString->IndexOf("GEOGCS") + 8;
			int iEnd = esriString->IndexOf(R"(",)", iStart) - 1;
			if (iEnd < iStart)
			{
				return;
			}
			_name = esriString->Substring(iStart, iEnd - iStart);
			_datum->ReadEsriString(esriString);
			_meridian->ReadEsriString(esriString);
			_unit->ReadEsriString(esriString);
		}

		void GeographicInfo::ReadProj4Parameters(Dictionary<String^, String^> ^parameters)
		{
			_meridian->ReadProj4Parameters(parameters);
			_datum->ReadProj4Params(parameters);
		}
	}
}
