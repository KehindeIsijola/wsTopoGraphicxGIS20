#include "Resources.Designer.h"

namespace LegendControl
{
	namespace Properties
	{
System::Resources::ResourceManager *Resources::resourceMan;
System::Globalization::CultureInfo *Resources::resourceCulture;

		Resources::Resources()
		{
		}

		System::Resources::ResourceManager *Resources::getResourceManager()
		{
			if (std::any::ReferenceEquals(resourceMan, nullptr))
			{
				System::Resources::ResourceManager *temp = new System::Resources::ResourceManager(L"LegendControl.Properties.Resources", Resources::typeid->Assembly);
				resourceMan = temp;
			}
			return resourceMan;
		}

		System::Globalization::CultureInfo *Resources::getCulture()
		{
			return resourceCulture;
		}

		void Resources::setCulture(System::Globalization::CultureInfo *value)
		{
			resourceCulture = value;
		}

		System::Drawing::Bitmap *Resources::getfolder()
		{
			std::any obj = getResourceManager()->GetObject(L"folder", resourceCulture);
			return (std::any_cast<System::Drawing::Bitmap*>(obj));
		}

		System::Drawing::Bitmap *Resources::getfolder_open()
		{
			std::any obj = getResourceManager()->GetObject(L"folder_open", resourceCulture);
			return (std::any_cast<System::Drawing::Bitmap*>(obj));
		}
	}
}
