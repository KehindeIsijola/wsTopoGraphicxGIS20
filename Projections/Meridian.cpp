#include "Meridian.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace TopoGraphicxGIS::Drawing;
using namespace System::Linq;
namespace TopoGraphicxGIS
{
	namespace Projections
	{

		Meridian::Meridian()
		{

		}

		Meridian::Meridian(double longitude, String ^name)
		{
			_longitude = longitude;
			_name = name;
		}

		Meridian::Meridian(Proj4Meridians standardMeridian)
		{
			AssignMeridian(standardMeridian);
		}

		Meridian::Meridian(String ^standardMeridianName)
		{
			array<Proj4Meridians> ^m = dynamic_cast<array<Proj4Meridians^>^>(Enum::GetValues(Proj4Meridians::typeid));
			for each (Proj4Meridians meridian in m)
			{
				if (m->ToString()->ToLower() == standardMeridianName->ToLower())
				{
					AssignMeridian(meridian);
					break;
				}

			}
		}

		void Meridian::AssignMeridian(Proj4Meridians standardMeridian)
		{
			_name = standardMeridian.ToString();
			switch (standardMeridian)
			{
				case Proj4Meridians::Greenwich:
					_longitude = 0;
					break;
				case Proj4Meridians::Lisbon:
					_longitude = -9.131906111;
					break;
				case Proj4Meridians::Paris:
					_longitude = 2.337229167;
					break;
				case Proj4Meridians::Bogota:
					_longitude = -74.08091667;
					break;
				case Proj4Meridians::Madrid:
					_longitude = -3.687938889;
					break;
				case Proj4Meridians::Rome:
					_longitude = 12.45233333;
					break;
				case Proj4Meridians::Bern:
					_longitude = 7.439583333;
					break;
				case Proj4Meridians::Jakarta:
					_longitude = 106.8077194;
					break;
				case Proj4Meridians::Ferro:
					_longitude = -17.66666667;
					break;
				case Proj4Meridians::Brussels:
					_longitude = 4.367975;
					break;
				case Proj4Meridians::Stockholm:
					_longitude = 18.05827778;
					break;
				case Proj4Meridians::Athens:
					_longitude = 23.7163375;
					break;
				case Proj4Meridians::Oslo:
					_longitude = 10.72291667;
					break;

			}
		}

		void Meridian::ReadProj4Parameters(Dictionary<String^, String^> ^parameters)
		{
			if (parameters->ContainsKey("pm"))
			{
				String ^pm = parameters["pm"];
				array<Proj4Meridians> ^meridians = dynamic_cast<array<Proj4Meridians^>^>(Enum::GetValues(Proj4Meridians::typeid));
				if (meridians != nullptr)
				{
					for each (Proj4Meridians meridian in meridians)
					{
						if (meridian.ToString()->ToLower() == pm->ToLower())
						{
							AssignMeridian(meridian);
						}
					}
				}
			}
		}

		String ^Meridian::Name::get()
		{
			return _name;
		}

		void Meridian::Name::set(String ^value)
		{
			_name = value;
		}

		double Meridian::Longitude::get()
		{
			return _longitude;
		}

		void Meridian::Longitude::set(double value)
		{
			_longitude = value;
		}

		String ^Meridian::ToEsriString()
		{
			return R"(PRIMEM[")" + _name + R"(",)" + _longitude + "]";
		}

		void Meridian::ReadEsriString(String ^esriString)
		{
			if (esriString->Contains("PRIMEM") == false)
			{
				return;
			}
			int iStart = esriString->IndexOf("PRIMEM") + 7;
			int iEnd = esriString->IndexOf("]", iStart);
			if (iEnd < iStart)
			{
				return;
			}
			String ^extracted = esriString->Substring(iStart, iEnd - iStart);
			array<String^> ^terms = extracted->Split(',');
			_name = terms[0];
			_name = _name->Substring(1, _name->Length - 2);
			_longitude = double::Parse(terms[1]);
		}
	}
}
