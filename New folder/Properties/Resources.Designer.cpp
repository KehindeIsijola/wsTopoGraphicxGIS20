#include "Resources.Designer.h"

namespace EPSG_Reference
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
				System::Resources::ResourceManager *temp = new System::Resources::ResourceManager(L"EPSG_Reference.Properties.Resources", Resources::typeid->Assembly);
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

		System::Drawing::Bitmap *Resources::getpan()
		{
			std::any obj = getResourceManager()->GetObject(L"pan", resourceCulture);
			return (std::any_cast<System::Drawing::Bitmap*>(obj));
		}

		System::Drawing::Bitmap *Resources::getzoom_extent()
		{
			std::any obj = getResourceManager()->GetObject(L"zoom_extent", resourceCulture);
			return (std::any_cast<System::Drawing::Bitmap*>(obj));
		}

		System::Drawing::Bitmap *Resources::getzoom_in()
		{
			std::any obj = getResourceManager()->GetObject(L"zoom_in", resourceCulture);
			return (std::any_cast<System::Drawing::Bitmap*>(obj));
		}

		System::Drawing::Bitmap *Resources::getzoom_out()
		{
			std::any obj = getResourceManager()->GetObject(L"zoom_out", resourceCulture);
			return (std::any_cast<System::Drawing::Bitmap*>(obj));
		}

		System::Drawing::Bitmap *Resources::getzoom_selection()
		{
			std::any obj = getResourceManager()->GetObject(L"zoom_selection", resourceCulture);
			return (std::any_cast<System::Drawing::Bitmap*>(obj));
		}
	}
}
