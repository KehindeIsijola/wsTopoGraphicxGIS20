#include "CategoryCollectionConverter.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Text;
using namespace TopoGraphicxGIS;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;
using namespace System::ComponentModel;
using namespace System::Drawing::Design;
namespace TopoGraphicxGIS
{
	namespace Forms
	{

		CategoryCollectionConverter::CategoryCollectionConverter()
		{

		}

		Object ^CategoryCollectionConverter::ConvertTo(ITypeDescriptorContext ^context, System::Globalization::CultureInfo ^culture, Object ^value, Type ^destinationType)
		{
			if (destinationType == String::typeid)
			{
				return "Collection";
			}
			return CollectionConverter::ConvertTo(context, culture, value, destinationType);
		}

		bool CategoryCollectionConverter::CanConvertFrom(ITypeDescriptorContext ^context, Type ^sourceType)
		{
			if (sourceType == IChangeEventList<IPointCategory^>::typeid)
			{
				return true;
			}
			return CollectionConverter::CanConvertFrom(context, sourceType);
		}
	}
}
