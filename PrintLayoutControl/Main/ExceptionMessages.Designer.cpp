#include "ExceptionMessages.Designer.h"

namespace TopoGraphicxGIS
{
	namespace Main
	{
		using namespace System;

		ExceptionMessages::ExceptionMessages()
		{
		}

		System::Resources::ResourceManager ^ExceptionMessages::ResourceManager::get()
		{
			if (Object::ReferenceEquals(resourceMan, nullptr))
			{
				System::Resources::ResourceManager ^temp = gcnew System::Resources::ResourceManager("TopoGraphicxGIS.Main.ExceptionMessages", ExceptionMessages::typeid->Assembly);
				resourceMan = temp;
			}
			return resourceMan;
		}

		System::Globalization::CultureInfo ^ExceptionMessages::Culture::get()
		{
			return resourceCulture;
		}

		void ExceptionMessages::Culture::set(System::Globalization::CultureInfo ^value)
		{
			resourceCulture = value;
		}

		String ^ExceptionMessages::Argument_CannotBeNegative_S::get()
		{
			return ResourceManager->GetString("Argument_CannotBeNegative_S", resourceCulture);
		}

		String ^ExceptionMessages::Argument_IncorrectType_S::get()
		{
			return ResourceManager->GetString("Argument_IncorrectType_S", resourceCulture);
		}

		String ^ExceptionMessages::Argument_IncorrectType_S1_for_S2::get()
		{
			return ResourceManager->GetString("Argument_IncorrectType_S1_for_S2", resourceCulture);
		}

		String ^ExceptionMessages::Argument_InvalidCast_from_S1_to_S2::get()
		{
			return ResourceManager->GetString("Argument_InvalidCast_from_S1_to_S2", resourceCulture);
		}

		String ^ExceptionMessages::Argument_Null_S::get()
		{
			return ResourceManager->GetString("Argument_Null_S", resourceCulture);
		}

		String ^ExceptionMessages::Argument_OutOfRange_S::get()
		{
			return ResourceManager->GetString("Argument_OutOfRange_S", resourceCulture);
		}

		String ^ExceptionMessages::IO_DirectoryNotFound_S::get()
		{
			return ResourceManager->GetString("IO_DirectoryNotFound_S", resourceCulture);
		}

		String ^ExceptionMessages::IO_FileCouldNotBeDeleted_S::get()
		{
			return ResourceManager->GetString("IO_FileCouldNotBeDeleted_S", resourceCulture);
		}

		String ^ExceptionMessages::IO_FileExits::get()
		{
			return ResourceManager->GetString("IO_FileExits", resourceCulture);
		}

		String ^ExceptionMessages::IO_FileNotFound_S::get()
		{
			return ResourceManager->GetString("IO_FileNotFound_S", resourceCulture);
		}

		String ^ExceptionMessages::IO_FileOpen_S::get()
		{
			return ResourceManager->GetString("IO_FileOpen_S", resourceCulture);
		}

		String ^ExceptionMessages::NotNumeric_S::get()
		{
			return ResourceManager->GetString("NotNumeric_S", resourceCulture);
		}

		String ^ExceptionMessages::Raster_InvalidBitmapFormat::get()
		{
			return ResourceManager->GetString("Raster_InvalidBitmapFormat", resourceCulture);
		}

		String ^ExceptionMessages::Raster_InvalidLowValue::get()
		{
			return ResourceManager->GetString("Raster_InvalidLowValue", resourceCulture);
		}

		String ^ExceptionMessages::Raster_RangeRequiresBivalue::get()
		{
			return ResourceManager->GetString("Raster_RangeRequiresBivalue", resourceCulture);
		}

		String ^ExceptionMessages::Raster_RasterUndefined::get()
		{
			return ResourceManager->GetString("Raster_RasterUndefined", resourceCulture);
		}
	}
}
