#include "ProjectionInfo.h"
#include "GeographicInfo.h"
#include "LinearUnit.h"
#include "Transforms/ITransform.h"
#include "Transforms/TransformManager.h"
#include "Transforms/LongLat.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::IO;
using namespace TopoGraphicxGIS::Drawing;
namespace TopoGraphicxGIS
{
	namespace Projections
	{

		ProjectionInfo::ProjectionInfo()
		{
			_geographicInfo = gcnew GeographicInfo();
			_unit = gcnew LinearUnit();
			_parameters = gcnew Dictionary<String^, String^>();
			_scaleFactor = 1; // if not specified, default to 1
		}

		ProjectionInfo::ProjectionInfo(String ^proj4String)
		{
			_geographicInfo = gcnew GeographicInfo();
			_unit = gcnew LinearUnit();
			_parameters = gcnew Dictionary<String^, String^>();
			_scaleFactor = 1; // if not specified, default to 1
			ReadProj4String(proj4String);
		}

		void ProjectionInfo::Open(String ^prjFilename)
		{
			StreamReader ^sr = File::OpenText(prjFilename);
			String ^prj = sr->ReadLine();
			sr->Close();
			ReadEsriString(prj);
		}

		void ProjectionInfo::SaveAs(String ^prjFilename)
		{
			if (File::Exists(prjFilename))
			{
				File::Delete(prjFilename);
			}
			StreamWriter ^sw = File::CreateText(prjFilename);
			sw->WriteLine(ToEsriString());
			sw->Close();
		}

		double ProjectionInfo::GetLam0()
		{
			if (_centralMeridian.HasValue)
			{
				return _centralMeridian.Value * GeographicInfo->Unit->Radians;
			}
			return 0;
		}

		double ProjectionInfo::GetPhi0()
		{
			if (_latitudeOfOrigin.HasValue)
			{
				return _latitudeOfOrigin.Value * GeographicInfo->Unit->Radians;
			}
			return 0;
		}

		double ProjectionInfo::GetPhi1()
		{
			if (_standardParallel1.HasValue)
			{
				return _standardParallel1.Value * GeographicInfo->Unit->Radians;
			}
			return 0;
		}

		double ProjectionInfo::GetPhi2()
		{
			if (_standardParallel2.HasValue)
			{
				return _standardParallel2.Value * GeographicInfo->Unit->Radians;
			}
			return 0;
		}

		double ProjectionInfo::GetLam1()
		{
			if (_longitudeOf1st.HasValue)
			{
				return _standardParallel1.Value * GeographicInfo->Unit->Radians;
			}
			return 0;
		}

		double ProjectionInfo::GetLam2()
		{
			if (_longitudeOf2nd.HasValue)
			{
				return _standardParallel2.Value * GeographicInfo->Unit->Radians;
			}
			return 0;
		}

		double ProjectionInfo::ParamD(String ^parameterName)
		{
			if (_parameters->ContainsKey(parameterName) == false)
			{
				return 0;
			}
			return double::Parse(_parameters[parameterName]);
		}

		double ProjectionInfo::ParamR(String ^parameterName)
		{
			if (_parameters->ContainsKey(parameterName) == false)
			{
				return 0;
			}
			return double::Parse(Parameters[parameterName]) * Math::PI / 180;
		}

		int ProjectionInfo::ParamI(String ^parameterName)
		{
			if (_parameters->ContainsKey(parameterName) == false)
			{
				return 0;
			}
			return int::Parse(_parameters[parameterName]);
		}

		void ProjectionInfo::SetLam0(double value)
		{
			CentralMeridian = value / GeographicInfo->Unit->Radians;
		}

		void ProjectionInfo::SetPhi0(double value)
		{
			LatitudeOfOrigin = value / GeographicInfo->Unit->Radians;
		}

		String ^ProjectionInfo::Name::get()
		{
			return _name;
		}

		void ProjectionInfo::Name::set(String ^value)
		{
			_name = value;
		}

		TopoGraphicxGIS::Projections::GeographicInfo ^ProjectionInfo::GeographicInfo::get()
		{
			return _geographicInfo;
		}

		void ProjectionInfo::GeographicInfo::set(TopoGraphicxGIS::Projections::GeographicInfo ^value)
		{
			_geographicInfo = value;
		}

		Nullable<double> ProjectionInfo::FalseEasting::get()
		{
			return _falseEasting;
		}

		void ProjectionInfo::FalseEasting::set(Nullable<double> value)
		{
			_falseEasting = value;
		}

		Nullable<double> ProjectionInfo::FalseNorthing::get()
		{
			return _falseNorthing;
		}

		void ProjectionInfo::FalseNorthing::set(Nullable<double> value)
		{
			_falseNorthing = value;
		}

		Nullable<double> ProjectionInfo::CentralMeridian::get()
		{
			return _centralMeridian;
		}

		void ProjectionInfo::CentralMeridian::set(Nullable<double> value)
		{
			_centralMeridian = value;
		}

		double ProjectionInfo::ScaleFactor::get()
		{
			return (_scaleFactor.HasValue) ? _scaleFactor.Value : 1;
		}

		void ProjectionInfo::ScaleFactor::set(double value)
		{
			_scaleFactor = value;
		}

		Nullable<double> ProjectionInfo::LatitudeOfOrigin::get()
		{
			return _latitudeOfOrigin;
		}

		void ProjectionInfo::LatitudeOfOrigin::set(Nullable<double> value)
		{
			_latitudeOfOrigin = value;
		}

		Nullable<double> ProjectionInfo::StandardParallel1::get()
		{
			return _standardParallel1;
		}

		void ProjectionInfo::StandardParallel1::set(Nullable<double> value)
		{
			_standardParallel1 = value;
		}

		Nullable<double> ProjectionInfo::StandardParallel2::get()
		{
			return _standardParallel2;
		}

		void ProjectionInfo::StandardParallel2::set(Nullable<double> value)
		{
			_standardParallel2 = value;
		}

		LinearUnit ^ProjectionInfo::Unit::get()
		{
			return _unit;
		}

		void ProjectionInfo::Unit::set(LinearUnit ^value)
		{
			_unit = value;
		}

		bool ProjectionInfo::IsSouth::get()
		{
			return _south;
		}

		void ProjectionInfo::IsSouth::set(bool value)
		{
			_south = value;
		}

		Nullable<int> ProjectionInfo::Zone::get()
		{
			return _zone;
		}

		void ProjectionInfo::Zone::set(Nullable<int> value)
		{
			_zone = value;
		}

		bool ProjectionInfo::IsGeocentric::get()
		{
			return _isGeocentric;
		}

		void ProjectionInfo::IsGeocentric::set(bool value)
		{
			_isGeocentric = value;
		}

		bool ProjectionInfo::IsLatLon::get()
		{
			return _isLatLon;
		}

		void ProjectionInfo::IsLatLon::set(bool value)
		{
			_isLatLon = value;
		}

		ITransform ^ProjectionInfo::Transform::get()
		{
			return _transform;
		}

		void ProjectionInfo::Transform::set(ITransform ^value)
		{
			_transform = value;
		}

		bool ProjectionInfo::Geoc::get()
		{
			return _geoc;
		}

		void ProjectionInfo::Geoc::set(bool value)
		{
			_geoc = value;
		}

		bool ProjectionInfo::Over::get()
		{
			return _over;
		}

		void ProjectionInfo::Over::set(bool value)
		{
			_over = value;
		}

		Dictionary<String^, String^> ^ProjectionInfo::Parameters::get()
		{
			return _parameters;
		}

		void ProjectionInfo::Parameters::set(Dictionary<String^, String^> ^value)
		{
			_parameters = value;
		}

		String ^ProjectionInfo::ToEsriString()
		{
			String ^result = R"(PROJCS[")" + _name + R"(",)" + _geographicInfo->ToEsriString() + ", ";
			if (_transform != nullptr)
			{
				result += R"(PROJECTION[")" + _transform->Name + R"("],)";
			}
			if (_falseEasting.HasValue)
			{
//C# TO C++ CONVERTER TODO TASK: Arithmetic operations involving nullable type instances are not converted to null-value logic:
				result += R"(PARAMETER["False_Easting",)" + _falseEasting + "],";
			}
			if (_falseNorthing.HasValue)
			{
//C# TO C++ CONVERTER TODO TASK: Arithmetic operations involving nullable type instances are not converted to null-value logic:
				result += R"(PARAMETER["False_Northing",)" + _falseNorthing + "],";
			}
			if (_centralMeridian.HasValue)
			{
//C# TO C++ CONVERTER TODO TASK: Arithmetic operations involving nullable type instances are not converted to null-value logic:
				result += R"(PARAMETER["Central_Meridian",)" + _centralMeridian + "],";
			}
			if (_standardParallel1.HasValue)
			{
//C# TO C++ CONVERTER TODO TASK: Arithmetic operations involving nullable type instances are not converted to null-value logic:
				result += R"(PARAMETER["Standard_Parallel_1",)" + _standardParallel1 + "],";
			}
			if (_standardParallel2.HasValue)
			{
//C# TO C++ CONVERTER TODO TASK: Arithmetic operations involving nullable type instances are not converted to null-value logic:
				result += R"(PARAMETER["Standard_Parallel_2",)" + _standardParallel2 + "],";
			}
			if (_scaleFactor.HasValue)
			{
//C# TO C++ CONVERTER TODO TASK: Arithmetic operations involving nullable type instances are not converted to null-value logic:
				result += R"(PARAMETER["Scale_Factor",)" + _scaleFactor + "],";
			}
			if (_longitudeOf1st.HasValue)
			{
//C# TO C++ CONVERTER TODO TASK: Arithmetic operations involving nullable type instances are not converted to null-value logic:
				result += R"(PARAMETER["Longitude_Of_1st",)" + _longitudeOf1st + "],";
			}
			if (_longitudeOf2nd.HasValue)
			{
//C# TO C++ CONVERTER TODO TASK: Arithmetic operations involving nullable type instances are not converted to null-value logic:
				result += R"(PARAMETER["Longitude_Of_2nd",)" + _longitudeOf2nd + "],";
			}
			if (_latitudeOfOrigin.HasValue)
			{
//C# TO C++ CONVERTER TODO TASK: Arithmetic operations involving nullable type instances are not converted to null-value logic:
				result += R"(PARAMETER["Latitude_Of_Origin",)" + _latitudeOfOrigin + "],";
			}
			result += _unit->ToEsriString();
			return result;
		}

		String ^ProjectionInfo::ToProj4String()
		{
			UpdateParam("x_0", _falseEasting);
			UpdateParam("y_0", _falseNorthing);
			UpdateParam("k", _scaleFactor);
			UpdateParam("lat_0", _latitudeOfOrigin);
			UpdateParam("lon_0", _centralMeridian);
			UpdateParam("lat_1", _standardParallel1);
			UpdateParam("lat_2", _standardParallel2);
			UpdateParam("south", _south);
			UpdateParam("over", _over);
			UpdateParam("geoc", _geoc);
			if (_transform != nullptr)
			{
				UpdateParam("proj", _transform->Proj4Name);
			}


			String ^result = "";
			for each (KeyValuePair<String^, String^> ^pair in Parameters)
			{
				if (pair.Key == "south")
				{
					result += " +south";
					continue;
				}
				result += " +" + pair.Key + "=" + pair.Value;
			}


			if (_nodefs)
			{
				result += "+nodefs";
			}

			return result;
		}

		void ProjectionInfo::UpdateParam(String ^name, String ^value)
		{
			if (_parameters->ContainsKey(name) && value == nullptr)
			{
				_parameters->Remove(name);
				return;
			}
			if (value == nullptr)
			{
				return;
			}
			if (_parameters->ContainsKey(name) == false)
			{
				_parameters->Add(name, value);
				return;
			}
			_parameters[name] = value;
		}

		void ProjectionInfo::UpdateParam(String ^name, bool value)
		{
			if (_parameters->ContainsKey(name) && value == false)
			{
				_parameters->Remove(name);
				return;
			}
			if (value == false)
			{
				return;
			}
			if (_parameters->ContainsKey(name) == false)
			{
				_parameters->Add(name,"");
			}
		}

		void ProjectionInfo::UpdateParam(String ^name, Nullable<double> value)
		{
			if (_parameters->ContainsKey(name) && !value.HasValue)
			{
				_parameters->Remove(name);
				return;
			}
			if (!value.HasValue)
			{
				return;
			}
			if (_parameters->ContainsKey(name) == false)
			{
				_parameters->Add(name, value.ToString());
				return;
			}
			_parameters[name] = value.ToString();
		}

		void ProjectionInfo::ReadProj4String(String ^proj4string)
		{
			array<String^> ^paramList = proj4string->Split('+');
			for each (String ^s in paramList)
			{
				if (s == "")
				{
					continue;
				}
				if (s == "no_defs")
				{
					continue;
				}
				array<String^> ^temp = s->Split('=');
				String ^name = temp[0]->Trim();
				String ^value = "";
				if (temp->Length > 1)
				{
					value = temp[1];
					if (value != nullptr)
					{
						value = value->Trim();
					}
				}

				if (_parameters->ContainsKey(name))
				{
					// some "+to" parameters exist... but I'm not sure what to do with them
					// asside from the fact that they seem to specify a second projection?
				}
				else
				{
					_parameters->Add(name, value);
				}

			}
			GeographicInfo->ReadProj4Parameters(_parameters);

			if (_parameters->ContainsKey("x_0"))
			{
				_falseEasting = double::Parse(_parameters["x_0"]);
			}
			if (_parameters->ContainsKey("y_0"))
			{
				_falseNorthing = double::Parse(_parameters["y_0"]);
			}
			if (_parameters->ContainsKey("k"))
			{
				_scaleFactor = double::Parse(_parameters["k"]);
			}
			if (_parameters->ContainsKey("lat_0"))
			{
				_latitudeOfOrigin = double::Parse(_parameters["lat_0"]);
			}
			if (_parameters->ContainsKey("lat_1"))
			{
				_standardParallel1 = double::Parse(_parameters["lat_1"]);
			}
			if (_parameters->ContainsKey("lat_ts"))
			{
				_standardParallel1 = double::Parse(_parameters["lat_ts"]);
			}
			if (_parameters->ContainsKey("lat_2"))
			{
				_standardParallel2 = double::Parse(_parameters["lat_2"]);
			}
			if (_parameters->ContainsKey("lon_0"))
			{
				_centralMeridian = double::Parse(_parameters["lon_0"]);
			}
			if (_parameters->ContainsKey("south"))
			{
				_south = true;
			}
			if (_parameters->ContainsKey("zone"))
			{
				_zone = int::Parse(_parameters["zone"]);
			}

			if (_parameters->ContainsKey("geoc"))
			{
				_geoc = bool::Parse(_parameters["geoc"]) && (GeographicInfo->Datum->Spheroid->EccentricitySquared() != 0);
			}
			if (_parameters->ContainsKey("over"))
			{
				_over = bool::Parse(_parameters["over"]);
			}
			if (_parameters->ContainsKey("proj"))
			{
				_transform = TransformManager::DefaultTransformManager->GetProj4(_parameters["proj"]);
				_transform->Init(this);
			}

		}

		bool ProjectionInfo::NoDefs::get()
		{
			return _nodefs;
		}

		void ProjectionInfo::NoDefs::set(bool value)
		{
			_nodefs = value;
		}

		void ProjectionInfo::ReadEsriString(String ^esriString)
		{
			if (esriString->Contains("PROJCS") == false)
			{
				_geographicInfo->ReadEsriString(esriString);
				_isLatLon = true;
				_transform = gcnew LongLat();
				_transform->Init(this);
				return;
			}
			int iStart = esriString->IndexOf(R"(",)");
			_name = esriString->Substring(8, iStart - 9);
			int iEnd = esriString->IndexOf("PARAMETER");
			String ^gcs = esriString->Substring(iStart + 1,iEnd - (iStart + 2));
			_geographicInfo->ReadEsriString(gcs);

			_falseEasting = GetParameter("False_Easting", esriString);
			_falseNorthing = GetParameter("False_Northing", esriString);
			_centralMeridian = GetParameter("Central_Meridian", esriString);
			_standardParallel1 = GetParameter("Standard_Parallel_1", esriString);
			_standardParallel2 = GetParameter("Standard_Parallel_2", esriString);
			_scaleFactor = GetParameter("Scale_Factor", esriString);
			_longitudeOf1st = GetParameter("Longitude_Of_1st", esriString);
			_longitudeOf2nd = GetParameter("Longitude_Of_2nd", esriString);
			_latitudeOfOrigin = GetParameter("Latitude_Of_Origin", esriString);
			iStart = esriString->LastIndexOf("UNIT");
			String ^unit = esriString->Substring(iStart, esriString->Length - iStart);
			_unit->ReadEsriString(unit);

			if (esriString->Contains("PROJECTION"))
			{
				iStart = esriString->IndexOf("PROJECTION") + 12;
				iEnd = esriString->IndexOf("]", iStart) - 1;
				String ^projection = esriString->Substring(iStart, iEnd - iStart);
				_transform = TransformManager::DefaultTransformManager->GetProjection(projection);
				_transform->Init(this);
			}


		}

		Nullable<double> ProjectionInfo::GetParameter(String ^name, String ^esriString)
		{
			Nullable<double> result = Nullable<double>();
			int iStart = esriString->IndexOf(R"(PARAMETER[")" + name, StringComparison::InvariantCultureIgnoreCase);
			if (iStart >= 0)
			{
				iStart += 13 + name->Length;
				int iEnd = esriString->IndexOf(",", iStart) - 1;
				String ^tst = esriString->Substring(iStart, iEnd - iStart);
				result = double::Parse(tst);
			}
			return result;
		}
	}
}
