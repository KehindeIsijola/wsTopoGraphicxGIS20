#include "ProjectionNames.Designer.h"

namespace TopoGraphicxGIS
{
	namespace Projections
	{
		using namespace System;

		ProjectionNames::ProjectionNames()
		{
		}

		System::Resources::ResourceManager ^ProjectionNames::ResourceManager::get()
		{
			if (Object::ReferenceEquals(resourceMan, nullptr))
			{
				System::Resources::ResourceManager ^temp = gcnew System::Resources::ResourceManager("TopoGraphicxGIS.Projections.ProjectionNames", ProjectionNames::typeid->Assembly);
				resourceMan = temp;
			}
			return resourceMan;
		}

		System::Globalization::CultureInfo ^ProjectionNames::Culture::get()
		{
			return resourceCulture;
		}

		void ProjectionNames::Culture::set(System::Globalization::CultureInfo ^value)
		{
			resourceCulture = value;
		}

		String ^ProjectionNames::Michigan::get()
		{
			return ResourceManager->GetString("Michigan", resourceCulture);
		}
	}
}
