#include "DialogImages.Designer.h"

namespace TopoGraphicxGIS
{
	namespace Components
	{
		namespace DataDialogs
		{
			using namespace System;

			DialogImages::DialogImages()
			{
			}

			System::Resources::ResourceManager ^DialogImages::ResourceManager::get()
			{
				if (Object::ReferenceEquals(resourceMan, nullptr))
				{
					System::Resources::ResourceManager ^temp = gcnew System::Resources::ResourceManager("TopoGraphicxGIS.Components.DataDialogs.DialogImages", DialogImages::typeid->Assembly);
					resourceMan = temp;
				}
				return resourceMan;
			}

			System::Globalization::CultureInfo ^DialogImages::Culture::get()
			{
				return resourceCulture;
			}

			void DialogImages::Culture::set(System::Globalization::CultureInfo ^value)
			{
				resourceCulture = value;
			}

			System::Drawing::Bitmap ^DialogImages::FileFolder::get()
			{
				Object ^obj = ResourceManager->GetObject("FileFolder", resourceCulture);
				return (safe_cast<System::Drawing::Bitmap^>(obj));
			}

			System::Drawing::Bitmap ^DialogImages::FileGrid::get()
			{
				Object ^obj = ResourceManager->GetObject("FileGrid", resourceCulture);
				return (safe_cast<System::Drawing::Bitmap^>(obj));
			}

			System::Drawing::Bitmap ^DialogImages::FileImage::get()
			{
				Object ^obj = ResourceManager->GetObject("FileImage", resourceCulture);
				return (safe_cast<System::Drawing::Bitmap^>(obj));
			}

			System::Drawing::Bitmap ^DialogImages::FileLine::get()
			{
				Object ^obj = ResourceManager->GetObject("FileLine", resourceCulture);
				return (safe_cast<System::Drawing::Bitmap^>(obj));
			}

			System::Drawing::Bitmap ^DialogImages::FilePoint::get()
			{
				Object ^obj = ResourceManager->GetObject("FilePoint", resourceCulture);
				return (safe_cast<System::Drawing::Bitmap^>(obj));
			}

			System::Drawing::Bitmap ^DialogImages::FilePolygon::get()
			{
				Object ^obj = ResourceManager->GetObject("FilePolygon", resourceCulture);
				return (safe_cast<System::Drawing::Bitmap^>(obj));
			}

			System::Drawing::Bitmap ^DialogImages::FolderOpen::get()
			{
				Object ^obj = ResourceManager->GetObject("FolderOpen", resourceCulture);
				return (safe_cast<System::Drawing::Bitmap^>(obj));
			}
		}
	}
}
