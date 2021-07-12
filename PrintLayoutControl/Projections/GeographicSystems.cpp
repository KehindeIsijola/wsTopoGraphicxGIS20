using namespace System;

#include "GeographicSystems.h"
#include "CoordinateSystemCategory.h"

using namespace TopoGraphicxGIS::Projections::GeographicCategories;
using namespace System::Reflection;
namespace TopoGraphicxGIS
{
	namespace Projections
	{

		GeographicSystems::GeographicSystems()
		{
			Africa = gcnew Africa();
			Antarctica = gcnew Antarctica();
			Asia = gcnew Asia();
			Australia = gcnew Australia();
			CountySystems = gcnew CountySystems();
			Europe = gcnew Europe();
			NorthAmerica = gcnew NorthAmerica();
			Oceans = gcnew Oceans();
			SolarSystem = gcnew SolarSystem();
			SouthAmerica = gcnew SouthAmerica();
			SpheroidBased = gcnew SpheroidBased();
			World = gcnew World();
		}

		void GeographicSystems::AddNames()
		{
			array<FieldInfo^> ^flds = GetType()->GetFields(BindingFlags::Public | BindingFlags::Instance);
			_names = gcnew array<String^>(flds->Length);
			for (int i = 0; i < flds->Length; i++)
			{
				_names[i] = flds[i]->Name;
			}
		}

		array<String^> ^GeographicSystems::Names::get()
		{
			if (_names == nullptr)
			{
				AddNames();
			}
			return _names;
		}

		CoordinateSystemCategory ^GeographicSystems::GetCategory(String ^name)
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
