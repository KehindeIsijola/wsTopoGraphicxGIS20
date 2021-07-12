using namespace System;

#include "LinearUnit.h"

using namespace TopoGraphicxGIS::Drawing;
namespace TopoGraphicxGIS
{
	namespace Projections
	{

		LinearUnit::LinearUnit()
		{
			_meters = 1;
		}

		String ^LinearUnit::Name::get()
		{
			return _name;
		}

		void LinearUnit::Name::set(String ^value)
		{
			_name = value;
		}

		double LinearUnit::Meters::get()
		{
			return _meters;
		}

		void LinearUnit::Meters::set(double value)
		{
			_meters = value;
		}

		String ^LinearUnit::ToEsriString()
		{
			return R"(UNIT[")" + _name + R"(",)" + _meters + "]";
		}

		void LinearUnit::ReadEsriString(String ^esriString)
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
			_meters = double::Parse(terms[1]);
		}
	}
}
