#include "GeneralTypeConverter.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Text;
using namespace System::ComponentModel;
using namespace TopoGraphicxGIS;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;
namespace TopoGraphicxGIS
{
	namespace Forms
	{

		bool GeneralTypeConverter::CanConvertTo(ITypeDescriptorContext ^context, Type ^destinationType)
		{
			if (destinationType == String::typeid)
			{
				return true;
			}
			else
			{
				return false;
			}
		}

		Object ^GeneralTypeConverter::ConvertTo(ITypeDescriptorContext ^context, System::Globalization::CultureInfo ^culture, Object ^value, Type ^destinationType)
		{
			if (destinationType == String::typeid)
			{
				if (value == nullptr)
				{
					return "[None]";
				}
				else
				{
					return "[Edit...]";
				}
			}
			return nullptr;

		}

		bool GeneralTypeConverter::CanConvertFrom(ITypeDescriptorContext ^context, Type ^sourceType)
		{
			if (dynamic_cast<Object^>(sourceType) != nullptr)
			{
				return true;
			}

			return false;
		}
	}
}
