#include "Resources.Designer.h"

namespace MapWindow
{
	namespace Controls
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
					System::Resources::ResourceManager *temp = new System::Resources::ResourceManager(L"MapWindow.Controls.Properties.Resources", Resources::typeid->Assembly);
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

			System::Drawing::Bitmap *Resources::getClose()
			{
				std::any obj = getResourceManager()->GetObject(L"Close", resourceCulture);
				return (std::any_cast<System::Drawing::Bitmap*>(obj));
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

			System::Drawing::Bitmap *Resources::getFolder_orange()
			{
				std::any obj = getResourceManager()->GetObject(L"Folder_orange", resourceCulture);
				return (std::any_cast<System::Drawing::Bitmap*>(obj));
			}

			System::Drawing::Bitmap *Resources::getGears()
			{
				std::any obj = getResourceManager()->GetObject(L"Gears", resourceCulture);
				return (std::any_cast<System::Drawing::Bitmap*>(obj));
			}

			System::Drawing::Bitmap *Resources::getglobe()
			{
				std::any obj = getResourceManager()->GetObject(L"globe", resourceCulture);
				return (std::any_cast<System::Drawing::Bitmap*>(obj));
			}

			System::Drawing::Bitmap *Resources::getmap()
			{
				std::any obj = getResourceManager()->GetObject(L"map", resourceCulture);
				return (std::any_cast<System::Drawing::Bitmap*>(obj));
			}

			System::Drawing::Bitmap *Resources::getmap_add()
			{
				std::any obj = getResourceManager()->GetObject(L"map_add", resourceCulture);
				return (std::any_cast<System::Drawing::Bitmap*>(obj));
			}

			System::Drawing::Bitmap *Resources::getmap_delete()
			{
				std::any obj = getResourceManager()->GetObject(L"map_delete", resourceCulture);
				return (std::any_cast<System::Drawing::Bitmap*>(obj));
			}

			System::Drawing::Bitmap *Resources::getMinus()
			{
				std::any obj = getResourceManager()->GetObject(L"Minus", resourceCulture);
				return (std::any_cast<System::Drawing::Bitmap*>(obj));
			}

			System::Drawing::Bitmap *Resources::getPen()
			{
				std::any obj = getResourceManager()->GetObject(L"Pen", resourceCulture);
				return (std::any_cast<System::Drawing::Bitmap*>(obj));
			}

			System::Drawing::Bitmap *Resources::getPlus_orange()
			{
				std::any obj = getResourceManager()->GetObject(L"Plus_orange", resourceCulture);
				return (std::any_cast<System::Drawing::Bitmap*>(obj));
			}

			System::Drawing::Bitmap *Resources::getprojection_mismatch()
			{
				std::any obj = getResourceManager()->GetObject(L"projection-mismatch", resourceCulture);
				return (std::any_cast<System::Drawing::Bitmap*>(obj));
			}

			System::Drawing::Bitmap *Resources::gettool()
			{
				std::any obj = getResourceManager()->GetObject(L"tool", resourceCulture);
				return (std::any_cast<System::Drawing::Bitmap*>(obj));
			}

			System::Drawing::Bitmap *Resources::getzoom()
			{
				std::any obj = getResourceManager()->GetObject(L"zoom", resourceCulture);
				return (std::any_cast<System::Drawing::Bitmap*>(obj));
			}

			System::Drawing::Bitmap *Resources::getzoom_extentNew()
			{
				std::any obj = getResourceManager()->GetObject(L"zoom_extentNew", resourceCulture);
				return (std::any_cast<System::Drawing::Bitmap*>(obj));
			}

			System::Drawing::Bitmap *Resources::getzoom_selectionNew()
			{
				std::any obj = getResourceManager()->GetObject(L"zoom_selectionNew", resourceCulture);
				return (std::any_cast<System::Drawing::Bitmap*>(obj));
			}
		}
	}
}
