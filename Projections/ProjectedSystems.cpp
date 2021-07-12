using namespace System;

#include "ProjectedSystems.h"
#include "CoordinateSystemCategory.h"

using namespace TopoGraphicxGIS::Projections::ProjectedCategories;
using namespace System::Reflection;
namespace TopoGraphicxGIS
{
	namespace Projections
	{

		ProjectedSystems::ProjectedSystems()
		{

			Africa = gcnew Africa();
			Asia = gcnew Asia();
			Europe = gcnew Europe();
			GausKrugerBeijing1954 = gcnew GaussKrugerBeijing1954();
			GausKrugerOther = gcnew GaussKrugerOther();
			GaussKrugerPulkovo1942 = gcnew GaussKrugerPulkovo1942();
			KrugerZian1980 = gcnew KrugerZian1980();
			MinnesotaCounties = gcnew Minnesota();
			Nad1983IntlFeet = gcnew Nad1983IntlFeet();
			NationalGrids = gcnew NationalGrids();
			NationalGridsAustralia = gcnew NationalGridsAustralia();
			NationalGridsCanada = gcnew NationalGridsCanada();
			NationalGridsIndia = gcnew NationalGridsIndia();
			NationalGridsJapan = gcnew NationalGridsJapan();
			NationalGridsNewZealand = gcnew NationalGridsNewZealand();
			NationalGridsNorway = gcnew NationalGridsNorway();
			NationalGridsSweden = gcnew NationalGridsSweden();
			NorthAmerica = gcnew NorthAmerica();
			Polar = gcnew Polar();
			SouthAmerica = gcnew SouthAmerica();
			SpheroidBased = gcnew SpheroidBased();
			StatePlaneNad1927 = gcnew StatePlaneNad1927();
			StatePlaneNad1983 = gcnew StatePlaneNad1983();
			StatePlaneNad1983Feet = gcnew StatePlaneNad1983Feet();
			StatePlaneNad1983Harn = gcnew StatePlaneNad1983Harn();
			StatePlaneNad1983HarnFeet = gcnew StatePlaneNad1983HarnFeet();
			StatePlaneOther = gcnew StatePlaneOther();
			StateSystems = gcnew StateSystems();
			TransverseMercator = gcnew TransverseMercatorSystems();
			UtmNad1927 = gcnew UtmNad1927();
			UtmNad1983 = gcnew UtmNad1983();
			UtmOther = gcnew UtmOther();
			UtmWgs1972 = gcnew UtmWgs1972();
			UtmWgs1984 = gcnew UtmWgs1984();
			Wisconsin = gcnew Wisconsin();
			World = gcnew World();
			WorldSpheroid = gcnew WorldSpheroid();

		}

		void ProjectedSystems::AddNames()
		{
			array<FieldInfo^> ^flds = GetType()->GetFields(BindingFlags::Public | BindingFlags::Instance);
			_names = gcnew array<String^>(flds->Length);
			for (int i = 0; i < flds->Length; i++)
			{
				_names[i] = flds[i]->Name;
			}
		}

		array<String^> ^ProjectedSystems::Names::get()
		{
			if (_names == nullptr)
			{
				AddNames();
			}
			return _names;
		}

		CoordinateSystemCategory ^ProjectedSystems::GetCategory(String ^name)
		{
			array<FieldInfo^> ^flds = GetType()->GetFields(BindingFlags::Public | BindingFlags::Instance);
			for (int i = 0; i < flds->Length; i++)
			{
				if (flds[i]->Name == name)
				{
					return dynamic_cast<CoordinateSystemCategory^>(flds[i]->GetValue(this));
				}
			}
			return nullptr;
		}
	}
}
