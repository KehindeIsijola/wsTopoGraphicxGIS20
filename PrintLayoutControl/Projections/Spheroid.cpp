#include "Spheroid.h"

using namespace System;
using namespace System::Collections::Generic;
//using namespace TopoGraphicxGIS::Drawing;
namespace TopoGraphicxGIS
{
	namespace Projections
	{

		Spheroid::Spheroid()
		{
			AddNames();
			AssignKnownEllipsoid(Proj4Ellipsoids::WGS_1984);
		}

		Spheroid::Spheroid(double equatorialRadius, double inverseFlattening)
		{
			_equatorialRadius = equatorialRadius;
			SetInverseFlattening(inverseFlattening);
			AddNames();
			AssignKnownEllipsoid(Proj4Ellipsoids::WGS_1984);

		}

		Spheroid::Spheroid(double radius)
		{
			_polarRadius = radius;
			_equatorialRadius = radius;
			AddNames();
			AssignKnownEllipsoid(Proj4Ellipsoids::WGS_1984);
		}

		Spheroid::Spheroid(Proj4Ellipsoids knownEllipse)
		{
			AddNames();
			AssignKnownEllipsoid(knownEllipse);
		}

		Spheroid::Spheroid(String ^proj4Ellips)
		{
			AddNames();
			for each (KeyValuePair<Proj4Ellipsoids, String^> ^pair in _proj4Names)
			{
				if (pair->Value == proj4Ellips)
				{
					AssignKnownEllipsoid(pair->Key);
					return;
				}
			}
		}

		void Spheroid::AssignKnownEllipsoid(Proj4Ellipsoids knownEllipse)
		{
			_name = knownEllipse.ToString();
			_knownEllipsoid = knownEllipse;
			switch (knownEllipse)
			{
				case Proj4Ellipsoids::Airy_1830:
					_equatorialRadius = 6377563.396;
					_polarRadius = 6356256.910;
					break;
				case Proj4Ellipsoids::AiryModified:
					_equatorialRadius = 6377340.189;
					_polarRadius = 6356034.446;
					break;
				case Proj4Ellipsoids::Andrae_1876:
					_equatorialRadius = 6377104.43;
					SetInverseFlattening(300);
					break;
				case Proj4Ellipsoids::AppPhysics_1965:
					_equatorialRadius = 6378137.0;
					SetInverseFlattening(298.25);
					break;
				case Proj4Ellipsoids::Austrailia_SouthAmerica:
					_equatorialRadius = 6378160.0;
					SetInverseFlattening(298.25);
					break;
				case Proj4Ellipsoids::Bessel_1841:
					_equatorialRadius = 6377397.155;
					SetInverseFlattening(299.1528128);
					break;
				case Proj4Ellipsoids::BesselNamibia:
					_equatorialRadius = 6377483.865;
					SetInverseFlattening(299.1528128);
					break;
				case Proj4Ellipsoids::Clarke_1866:
					_equatorialRadius = 6378206.4;
					_polarRadius = 6356583.8;
					break;
				case Proj4Ellipsoids::ClarkeModified_1880:
					_equatorialRadius = 6378249.145;
					SetInverseFlattening(293.4663);
					break;
				case Proj4Ellipsoids::CPM_1799:
					_equatorialRadius = 6375738.7;
					SetInverseFlattening(334.29);
					break;
				case Proj4Ellipsoids::Custom: // Default to WGS84
					_equatorialRadius = 6378137.0;
					SetInverseFlattening(298.257223563);
					break;
				case Proj4Ellipsoids::Delambre_1810:
					_equatorialRadius = 6376428;
					SetInverseFlattening(311.5);
					break;
				case Proj4Ellipsoids::Engelis_1985:
					_equatorialRadius = 6378136.05;
					SetInverseFlattening(298.2566);
					break;
				case Proj4Ellipsoids::Everest_1830:
					_equatorialRadius = 6377276.345;
					SetInverseFlattening(300.8017);
					break;
				case Proj4Ellipsoids::Everest_1948:
					_equatorialRadius = 6377304.063;
					SetInverseFlattening(300.8017);
					break;
				case Proj4Ellipsoids::Everest_1956:
					_equatorialRadius = 6377301.243;
					SetInverseFlattening(300.8017);
					break;
				case Proj4Ellipsoids::Everest_1969:
					_equatorialRadius = 6377295.664;
					SetInverseFlattening(300.8017);
					break;
				case Proj4Ellipsoids::Everest_SS:
					_equatorialRadius = 6377298.556;
					SetInverseFlattening(300.8017);
					break;
				case Proj4Ellipsoids::Fischer_1960:
					_equatorialRadius = 6378166;
					SetInverseFlattening(298.3);
					break;
				case Proj4Ellipsoids::Fischer_1968:
					_equatorialRadius = 6378150;
					SetInverseFlattening(298.3);
					break;
				case Proj4Ellipsoids::FischerModified_1960:
					_equatorialRadius = 6378155;
					SetInverseFlattening(298.3);
					break;
				case Proj4Ellipsoids::GRS_1967:
					_equatorialRadius = 6378160.0;
					SetInverseFlattening(298.2471674270);
					break;
				case Proj4Ellipsoids::GRS_1980:
					_equatorialRadius = 6378137.0;
					SetInverseFlattening(298.257222101);
					break;
				case Proj4Ellipsoids::Helmert_1906:
					_equatorialRadius = 6378200;
					SetInverseFlattening(298.3);
					break;
				case Proj4Ellipsoids::Hough:
					_equatorialRadius = 6378270.0;
					SetInverseFlattening(297);
					break;
				case Proj4Ellipsoids::IAU_1976:
					_equatorialRadius = 6378140.0;
					SetInverseFlattening(298.257);
					break;
				case Proj4Ellipsoids::International_1909:
					_equatorialRadius = 6378388.0;
					SetInverseFlattening(297);
					break;
				case Proj4Ellipsoids::InternationalNew_1967:
					_equatorialRadius = 6378157.5;
					_polarRadius = 6356772.2;
					break;
				case Proj4Ellipsoids::Krassovsky_1942:
					_equatorialRadius = 6378245.0;
					SetInverseFlattening(298.3);
					break;
				case Proj4Ellipsoids::Kaula_1961:
					_equatorialRadius = 6378163;
					SetInverseFlattening(298.24);
					break;
				case Proj4Ellipsoids::Lerch_1979:
					_equatorialRadius = 6378139;
					SetInverseFlattening(298.257);
					break;
				case Proj4Ellipsoids::Maupertius_1738:
					_equatorialRadius = 6397300;
					SetInverseFlattening(191);
					break;
				case Proj4Ellipsoids::Merit_1983:
					_equatorialRadius = 6378137.0;
					SetInverseFlattening(298.257);
					break;
				case Proj4Ellipsoids::NavalWeaponsLab_1965:
					_equatorialRadius = 6378145.0;
					SetInverseFlattening(298.25);
					break;
				case Proj4Ellipsoids::Plessis_1817:
					_equatorialRadius = 6376523;
					_polarRadius = 6355863;
					break;
				case Proj4Ellipsoids::SoutheastAsia:
					_equatorialRadius = 6378155.0;
					_polarRadius = 6356773.3205;
					break;
				case Proj4Ellipsoids::SovietGeodeticSystem_1985:
					_equatorialRadius = 6378136.0;
					SetInverseFlattening(298.257);
					break;
				case Proj4Ellipsoids::Sphere:
					_equatorialRadius = 6370997.0;
					_polarRadius = 6370997.0;
					break;
				case Proj4Ellipsoids::Walbeck:
					_equatorialRadius = 6376896.0;
					_polarRadius = 6355834.8467;
					break;
				case Proj4Ellipsoids::WGS_1960:
					_equatorialRadius = 6378165.0;
					SetInverseFlattening(298.3);
					break;
				case Proj4Ellipsoids::WGS_1966:
					_equatorialRadius = 6378145.0;
					SetInverseFlattening(298.25);
					break;
				case Proj4Ellipsoids::WGS_1972:
					_equatorialRadius = 6378135.0;
					SetInverseFlattening(298.26);
					break;
				case Proj4Ellipsoids::WGS_1984:
					_equatorialRadius = 6378137.0;
					SetInverseFlattening(298.257223563);
					break;

			}

		}

		double Spheroid::FlatteningFactor()
		{
			return (_equatorialRadius - _polarRadius) / _equatorialRadius;
		}

		String ^Spheroid::GetProj4String()
		{
			if (_knownEllipsoid != Proj4Ellipsoids::Custom)
			{
				return _proj4Names[_knownEllipsoid];
			}
			return "+a=" + _equatorialRadius + " +b=" + _polarRadius;
		}

		double Spheroid::Eccentricity()
		{
			double f = FlatteningFactor();
			return Math::Sqrt(2 * f - f * f);
		}

		double Spheroid::EccentricitySquared()
		{
			double f = FlatteningFactor();
			return 2 * f - f * f;
		}

		double Spheroid::GetInverseFlattening()
		{
			if (_polarRadius == _equatorialRadius)
			{
				return 0; // prevent divide by zero for spheres.
			}
			return (_equatorialRadius) / (_equatorialRadius - _polarRadius);
		}

		Dictionary<Proj4Ellipsoids, String^> ^Spheroid::Proj4Names::get()
		{
			return _proj4Names;
		}

		bool Spheroid::IsOblate()
		{
			return (_polarRadius < _equatorialRadius);
		}

		void Spheroid::AddNames()
		{
			_proj4Names = gcnew Dictionary<Proj4Ellipsoids, String^>();
			_proj4Names->Add(Proj4Ellipsoids::Airy_1830, "airy");
			_proj4Names->Add(Proj4Ellipsoids::AiryModified, "mod_airy");
			_proj4Names->Add(Proj4Ellipsoids::Andrae_1876, "andrae");
			_proj4Names->Add(Proj4Ellipsoids::AppPhysics_1965, "APL4.9");
			_proj4Names->Add(Proj4Ellipsoids::Austrailia_SouthAmerica, "aust_SA");
			_proj4Names->Add(Proj4Ellipsoids::Bessel_1841, "bessel");
			_proj4Names->Add(Proj4Ellipsoids::BesselNamibia, "Bess_nam");
			_proj4Names->Add(Proj4Ellipsoids::Clarke_1866, "clrk66");
			_proj4Names->Add(Proj4Ellipsoids::ClarkeModified_1880, "clrk80");
			_proj4Names->Add(Proj4Ellipsoids::CPM_1799, "CPM");
			_proj4Names->Add(Proj4Ellipsoids::Custom, "");
			_proj4Names->Add(Proj4Ellipsoids::Delambre_1810, "delmbr");
			_proj4Names->Add(Proj4Ellipsoids::Engelis_1985, "engelis");
			_proj4Names->Add(Proj4Ellipsoids::Everest_1830, "evrst30");
			_proj4Names->Add(Proj4Ellipsoids::Everest_1948, "evrst48");
			_proj4Names->Add(Proj4Ellipsoids::Everest_1956, "evrst56");
			_proj4Names->Add(Proj4Ellipsoids::Everest_1969, "evrst69");
			_proj4Names->Add(Proj4Ellipsoids::Everest_SS, "evrstSS");
			_proj4Names->Add(Proj4Ellipsoids::Fischer_1960, "fschr60");
			_proj4Names->Add(Proj4Ellipsoids::FischerModified_1960, "fschr60m");
			_proj4Names->Add(Proj4Ellipsoids::Fischer_1968, "fschr68");
			_proj4Names->Add(Proj4Ellipsoids::GRS_1967, "GRS67");
			_proj4Names->Add(Proj4Ellipsoids::GRS_1980, "GRS80");
			_proj4Names->Add(Proj4Ellipsoids::Helmert_1906, "helmert");
			_proj4Names->Add(Proj4Ellipsoids::Hough, "hough");
			_proj4Names->Add(Proj4Ellipsoids::IAU_1976, "IAU76");
			_proj4Names->Add(Proj4Ellipsoids::International_1909, "intl");
			_proj4Names->Add(Proj4Ellipsoids::InternationalNew_1967, "new_intl");
			_proj4Names->Add(Proj4Ellipsoids::Krassovsky_1942, "krass");
			_proj4Names->Add(Proj4Ellipsoids::Lerch_1979, "lerch");
			_proj4Names->Add(Proj4Ellipsoids::Maupertius_1738, "mprts");
			_proj4Names->Add(Proj4Ellipsoids::Merit_1983, "MERIT");
			_proj4Names->Add(Proj4Ellipsoids::NavalWeaponsLab_1965, "NWL9D");
			_proj4Names->Add(Proj4Ellipsoids::Plessis_1817, "plessis");
			_proj4Names->Add(Proj4Ellipsoids::SoutheastAsia, "SEasia");
			_proj4Names->Add(Proj4Ellipsoids::SovietGeodeticSystem_1985, "SGS85");
			_proj4Names->Add(Proj4Ellipsoids::Sphere, "sphere");
			_proj4Names->Add(Proj4Ellipsoids::Walbeck, "walbeck");
			_proj4Names->Add(Proj4Ellipsoids::WGS_1960, "WGS60");
			_proj4Names->Add(Proj4Ellipsoids::WGS_1966, "WGS66");
			_proj4Names->Add(Proj4Ellipsoids::WGS_1972, "WGS72");
			_proj4Names->Add(Proj4Ellipsoids::WGS_1984, "WGS84");
		}

		void Spheroid::SetInverseFlattening(double value)
		{
			_polarRadius = _equatorialRadius - _equatorialRadius / value;
		}

		String ^Spheroid::Name::get()
		{
			return _name;
		}

		void Spheroid::Name::set(String ^value)
		{
			_name = value;
		}

		double Spheroid::EquatorialRadius::get()
		{
			return _equatorialRadius;
		}

		void Spheroid::EquatorialRadius::set(double value)
		{
			_equatorialRadius = value;
		}

		double Spheroid::PolarRadius::get()
		{
			return _polarRadius;
		}

		void Spheroid::PolarRadius::set(double value)
		{
			_polarRadius = value;
		}

		Proj4Ellipsoids Spheroid::KnownEllipsoid::get()
		{
			return _knownEllipsoid;
		}

		void Spheroid::KnownEllipsoid::set(Proj4Ellipsoids value)
		{
			AssignKnownEllipsoid(value);
		}

		String ^Spheroid::ToEsriString()
		{
			return R"(SPHEROID[")" + _name + R"(",)" + _equatorialRadius + "," + GetInverseFlattening() + "]";
		}

		void Spheroid::ReadEsriString(String ^esriString)
		{
			if (esriString->Contains("SPHEROID") == false)
			{
				return;
			}
			int iStart = esriString->IndexOf("SPHEROID") + 9;
			int iEnd = esriString->IndexOf("]", iStart);
			if (iEnd < iStart)
			{
				return;
			}
			String ^extracted = esriString->Substring(iStart, iEnd - iStart);
			array<String^> ^terms = extracted->Split(',');
			_name = terms[0];
			_name = _name->Substring(1, _name->Length - 2);
			_equatorialRadius = double::Parse(terms[1], System::Globalization::CultureInfo::InvariantCulture);
			SetInverseFlattening(double::Parse(terms[2], System::Globalization::CultureInfo::InvariantCulture));
		}
	}
}
