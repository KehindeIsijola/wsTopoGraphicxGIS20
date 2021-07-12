#include "DynamicVisibilityTypeConverter.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Text;
using namespace TopoGraphicxGIS;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;
using namespace System::Drawing::Design;
using namespace System::Windows::Forms::Design;
using namespace System::Windows::Forms;
using namespace System::ComponentModel;
namespace TopoGraphicxGIS
{
	namespace Forms
	{

		DynamicVisibilityTypeConverter::DynamicVisibilityTypeConverter()
		{

		}

		bool DynamicVisibilityTypeConverter::CanConvertTo(ITypeDescriptorContext ^context, Type ^destinationType)
		{
			if (destinationType == String::typeid)
			{
				return true;
			}
			return false;

		}

		Object ^DynamicVisibilityTypeConverter::ConvertTo(ITypeDescriptorContext ^context, System::Globalization::CultureInfo ^culture, Object ^value, Type ^destinationType)
		{
			if (destinationType == String::typeid)
			{
				if (safe_cast<bool>(value) == true)
				{
					return "Enabled";
				}
				else
				{
					return "Disabled";
				}
			}
			return StringConverter::ConvertTo(context, culture, value, destinationType);
		}

		bool DynamicVisibilityTypeConverter::CanConvertFrom(ITypeDescriptorContext ^context, Type ^sourceType)
		{
			if (sourceType == bool::typeid)
			{
				return true;
			}
			return false;

		}
	}
}
