
#include "Datum.h"

namespace TopoGraphicxGIS
{
	namespace Projections
	{

		Datum::Datum()
		{
			_spheroid = gcnew Projections::Spheroid();
		}

		Datum::Datum(String ^standardDatum)
		{
			_spheroid = gcnew Projections::Spheroid();
			AssignStandardDatum(standardDatum);
		}

		Datum::Datum(Proj4Datums standardDatum)
		{
			_spheroid = gcnew Projections::Spheroid();
			AssignStandardDatum(standardDatum.ToString());

		}

		bool Datum::Matches(Datum ^otherDatum)
		{
			if (_datumtype != otherDatum->DatumType)
			{
				return false;
			}
			if (_spheroid->EquatorialRadius != otherDatum->Spheroid->EquatorialRadius)
			{
				return false;
			}
			if (_spheroid->PolarRadius != otherDatum->Spheroid->PolarRadius)
			{
				return false;
			}
			if (_datumtype == DatumTypes::Param3)
			{
				if (_toWGS84[0] != otherDatum->ToWGS84[0])
				{
					return false;
				}
				if (_toWGS84[1] != otherDatum->ToWGS84[1])
				{
					return false;
				}
				if (_toWGS84[2] != otherDatum->ToWGS84[2])
				{
					return false;
				}
				return true;
			}
			if (_datumtype == DatumTypes::Param7)
			{
				if (_toWGS84[0] != otherDatum->ToWGS84[0])
				{
					return false;
				}
				if (_toWGS84[1] != otherDatum->ToWGS84[1])
				{
					return false;
				}
				if (_toWGS84[2] != otherDatum->ToWGS84[2])
				{
					return false;
				}
				if (_toWGS84[3] != otherDatum->ToWGS84[3])
				{
					return false;
				}
				if (_toWGS84[4] != otherDatum->ToWGS84[4])
				{
					return false;
				}
				if (_toWGS84[5] != otherDatum->ToWGS84[5])
				{
					return false;
				}
				if (_toWGS84[6] != otherDatum->ToWGS84[6])
				{
					return false;
				}
				return true;
			}
			if (_datumtype == DatumTypes::GridShift)
			{
				if (_nadGrids->Length != otherDatum->NadGrids->Length)
				{
					return false;
				}
				for (int i = 0; i < _nadGrids->Length; i++)
				{
					if (_nadGrids[i] != otherDatum->NadGrids[i])
					{
						return false;
					}
				}
				return true;
			}
			return false;
		}

		String ^Datum::Name::get()
		{
			return _name;
		}

		void Datum::Name::set(String ^value)
		{
			_name = value;
		}

		TopoGraphicxGIS::Projections::Spheroid ^Datum::Spheroid::get()
		{
			return _spheroid;
		}

		void Datum::Spheroid::set(TopoGraphicxGIS::Projections::Spheroid ^value)
		{
			_spheroid = value;
		}

		array<double> ^Datum::ToWGS84::get()
		{
			return _toWGS84;
		}

		void Datum::ToWGS84::set(array<double> ^value)
		{
			_toWGS84 = value;
		}

		DatumTypes Datum::DatumType::get()
		{
			return _datumtype;
		}

		void Datum::DatumType::set(DatumTypes value)
		{
			_datumtype = value;
		}

		String ^Datum::Description::get()
		{
			return _description;
		}

		void Datum::Description::set(String ^value)
		{
			_description = value;
		}

		array<String^> ^Datum::NadGrids::get()
		{
			return _nadGrids;
		}

		void Datum::NadGrids::set(array<String^> ^value)
		{
			_nadGrids = value;
		}

		String ^Datum::ToEsriString()
		{
			return R"(DATUM[")" + _name + R"(",)" + Spheroid->ToEsriString() + "]";
		}

		void Datum::ReadEsriString(String ^esriString)
		{
			if (esriString->Contains("DATUM") == false)
			{
				return;
			}
			int iStart = esriString->IndexOf("DATUM") + 7;
			int iEnd = esriString->IndexOf(R"(",)", iStart) - 1;
			if (iEnd < iStart)
			{
				return;
			}
			_name = esriString->Substring(iStart, iEnd - iStart);
			_spheroid->ReadEsriString(esriString);
		}

		void Datum::AssignStandardDatum(String ^datumName)
		{
			String ^id = datumName->ToLower();
//C# TO C++ CONVERTER NOTE: The following 'switch' operated on a string variable and was converted to C++ 'if-else' logic:
//			switch (id)
//ORIGINAL LINE: case "wgs84":
			if (id == "wgs84")
			{
					_toWGS84 = gcnew array<double> {0, 0, 0};
					_spheroid = gcnew Projections::Spheroid(Proj4Ellipsoids::WGS_1984);
					_description = "WGS 1984";
					_datumtype = DatumTypes::WGS84;
			}
//ORIGINAL LINE: case "ggrs87":
			else if (id == "ggrs87")
			{
					_toWGS84 = gcnew array<double> {-199.87, 74.79, 246.62};
					_spheroid = gcnew Projections::Spheroid(Proj4Ellipsoids::GRS_1980);
					_description = "Greek Geodetic Reference System 1987";
					_datumtype = DatumTypes::Param3;
			}
//ORIGINAL LINE: case "nad83":
			else if (id == "nad83")
			{
					_toWGS84 = gcnew array<double> {0, 0, 0};
					_spheroid = gcnew Projections::Spheroid(Proj4Ellipsoids::GRS_1980);
					_description = "North American Datum 1983";
					_datumtype = DatumTypes::WGS84;
			}
//ORIGINAL LINE: case "nad27":
			else if (id == "nad27")
			{
					_nadGrids = gcnew array<String^> {"@conus", "@alaska", "@ntv2_0.gsb", "@ntv1_can.dat"};
					_spheroid = gcnew Projections::Spheroid(Proj4Ellipsoids::Clarke_1866);
					_description = "North American Datum 1927";
					_datumtype = DatumTypes::GridShift;
			}
//ORIGINAL LINE: case "potsdam":
			else if (id == "potsdam")
			{
					_toWGS84 = gcnew array<double> {606.0, 23.0, 413.0};
					_spheroid = gcnew Projections::Spheroid(Proj4Ellipsoids::Bessel_1841);
					_description = "Potsdam Rauenberg 1950 DHDN";
					_datumtype = DatumTypes::Param3;
			}
//ORIGINAL LINE: case "carthage":
			else if (id == "carthage")
			{
					_toWGS84 = gcnew array<double> {-263.0, 6, 413};
					_spheroid = gcnew Projections::Spheroid(Proj4Ellipsoids::ClarkeModified_1880);
					_description = "Carthage 1934 Tunisia";
					_datumtype = DatumTypes::Param3;
			}
//ORIGINAL LINE: case "hermannskogel":
			else if (id == "hermannskogel")
			{
					_toWGS84 = gcnew array<double> {653.0, -212.0, 449};
					_spheroid = gcnew Projections::Spheroid(Proj4Ellipsoids::Bessel_1841);
					_description = "Hermannskogel";
					_datumtype = DatumTypes::Param3;
			}
//ORIGINAL LINE: case "ire65":
			else if (id == "ire65")
			{
					_toWGS84 = gcnew array<double> {482.530, -130.569, 564.557, -1.042, -.214, -.631, 8.15};
					_spheroid = gcnew Projections::Spheroid(Proj4Ellipsoids::AiryModified);
					_description = "Ireland 1965";
					_datumtype = DatumTypes::Param7;
			}
//ORIGINAL LINE: case "nzgd49":
			else if (id == "nzgd49")
			{
					_toWGS84 = gcnew array<double> {59.47, -5.04, 187.44, 0.47, -0.1, 1.024, -4.5993};
					_spheroid = gcnew Projections::Spheroid(Proj4Ellipsoids::International_1909);
					_description = "New Zealand";
					_datumtype = DatumTypes::Param7;
			}
//ORIGINAL LINE: case "osgb36":
			else if (id == "osgb36")
			{
					_toWGS84 = gcnew array<double> {446.448, -125.157, 542.060, 0.1502, 0.2470, 0.8421, -20.4894};
					_spheroid = gcnew Projections::Spheroid(Proj4Ellipsoids::Airy_1830);
					_description = "Airy 1830";
					_datumtype = DatumTypes::Param7;
			}
		}

		void Datum::ReadProj4Params(Dictionary<String^, String^> ^parameters)
		{
			DatumType = DatumTypes::Unknown;

			/* -------------------------------------------------------------------- */
			/*      Is there a datum definition in the parameters list?  If so,     */
			/*      add the defining values to the parameter list.  Notice that       */
			/*      this will append the ellipse definition as well as the          */
			/*      towgs84= and related parameters.  It should also be pointed     */
			/*      out that the addition is permanent rather than temporary        */
			/*      like most other keyword expansion so that the ellipse           */
			/*      definition will last into the pj_ell_set() function called      */
			/*      after this one.                                                 */
			/* -------------------------------------------------------------------- */

			if (parameters->ContainsKey("datum"))
			{
				AssignStandardDatum(parameters["datum"]);
				// Even though th ellipsoid is set by its known definition, we permit overriding it with a specifically defined ellps parameter
			}

			// ELLIPSOID PARAMETER
			if (parameters->ContainsKey("ellps"))
			{
				Spheroid = gcnew Projections::Spheroid(parameters["ellps"]);
			}
			else
			{
				if (parameters->ContainsKey("a"))
				{
					Spheroid->EquatorialRadius = double::Parse(parameters["a"]);
				}
				if (parameters->ContainsKey("b"))
				{
					Spheroid->PolarRadius = double::Parse(parameters["b"]);
				}
				if (parameters->ContainsKey("rf"))
				{
					Spheroid->SetInverseFlattening(double::Parse(parameters["rf"]));
				}
				if (parameters->ContainsKey("R"))
				{
					Spheroid->EquatorialRadius = double::Parse(parameters["R"]);
				}

			}

			// DATUM PARAMETER
			if (parameters->ContainsKey("nadgrids"))
			{
				_nadGrids = parameters["nadgrids"]->Split(',');
				_datumtype = DatumTypes::GridShift;
			}
			else if (parameters->ContainsKey("towgs84"))
			{
				array<String^> ^rawVals = parameters["towgs84"]->Split(',');
				_toWGS84 = gcnew array<double>(rawVals->Length);
				for (int i = 0; i < rawVals->Length; i++)
				{
					_toWGS84[i] = double::Parse(rawVals[i]);
				}
				_datumtype = DatumTypes::Param7;
				if (_toWGS84->Length < 7)
				{
					_datumtype = DatumTypes::Param3;
				}
				if (_toWGS84[3] == 0.0 && _toWGS84[4] == 0.0 && _toWGS84[5] == 0.0 && _toWGS84[6] == 0.0)
				{
					_datumtype = DatumTypes::Param3;
				}
				if (_datumtype == DatumTypes::Param7)
				{
					// Trnasform from arc seconds to radians
					_toWGS84[3] *= SecToRad;
					_toWGS84[4] *= SecToRad;
					_toWGS84[5] *= SecToRad;
					// transform from parts per millon to scaling factor
					_toWGS84[6] = (_toWGS84[6] / 1000000.0) + 1;
				}
			}

		}
	}
}
