using namespace System;

#include "AngularUnit.h"

using namespace TopoGraphicxGIS::Drawing;
namespace TopoGraphicxGIS
{
	namespace Projections
	{

		AngularUnit::AngularUnit()
		{
			_radians = 0.0174532925; // assume degrees
		}

		String ^AngularUnit::Name::get()
		{
			return _name;
		}

		void AngularUnit::Name::set(String ^value)
		{
			_name = value;
		}

		double AngularUnit::Radians::get()
		{
			return _radians;
		}

		void AngularUnit::Radians::set(double value)
		{
			_radians = value;
		}

		String ^AngularUnit::ToEsriString()
		{
			return R"(UNIT[")" + _name + R"(",)" + _radians + "]";
		}

		void AngularUnit::ReadEsriString(String ^esriString)
		{
			if (esriString->Contains("UNIT") == false)
			{
				return;
			}
			int iStart = esriString->IndexOf("UNIT") + 5;
			int iEnd = esriString->IndexOf("]", iStart);
			if (iEnd < iStart)
			{
				return;
			}
			String ^extracted = esriString->Substring(iStart, iEnd - iStart);
			array<String^> ^terms = extracted->Split(',');
			_name = terms[0];
			_name = _name->Substring(1, _name->Length - 2);
			_radians = double::Parse(terms[1],System::Globalization::CultureInfo::InvariantCulture);
		}
	}
}
