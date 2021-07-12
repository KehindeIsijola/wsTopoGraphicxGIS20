#include "Position2DConverter.h"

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
using namespace System::ComponentModel;
namespace TopoGraphicxGIS
{
	namespace Forms
	{

		Position2DConverter::Position2DConverter()
		{

		}

		bool Position2DConverter::CanConvertFrom(ITypeDescriptorContext ^context, Type ^sourceType)
		{
			if (sourceType == String::typeid)
			{
				return true;
			}
			return ExpandableObjectConverter::CanConvertFrom(context, sourceType);
		}

		Object ^Position2DConverter::ConvertFrom(ITypeDescriptorContext ^context, System::Globalization::CultureInfo ^culture, Object ^value)
		{
			if (dynamic_cast<String^>(value) != nullptr)
			{
				try
				{
					String ^s = safe_cast<String^>(value);
					array<String^> ^converterParts = s->Split(',');
					double x = 0;
					double y = 0;
					if (converterParts->Length > 1)
					{
						x = double::Parse(converterParts[0]->Trim());
						y = double::Parse(converterParts[1]->Trim());
					}
					else if (converterParts->Length == 1)
					{
						x = double::Parse(converterParts[0]->Trim());
						y = 0;
					}
					else
					{
						x = 0;
						y = 0;
					}
					return gcnew Position2D(x, y);
				}
				catch (...)
				{
					throw gcnew ArgumentException("Cannot convert [" + value->ToString() + "] to pointF");
				}
			}
			return ExpandableObjectConverter::ConvertFrom(context, culture, value);

		}

		Object ^Position2DConverter::ConvertTo(ITypeDescriptorContext ^context, System::Globalization::CultureInfo ^culture, Object ^value, Type ^destinationType)
		{
			if (destinationType == String::typeid)
			{
				if (value->GetType() == Position2D::typeid)
				{
					Position2D ^pt = safe_cast<Position2D^>(value);
					return String::Format("{0}, {1}", pt->X, pt->Y);
				}
			}
			return ExpandableObjectConverter::ConvertTo(context, culture, value, destinationType);
		}
	}
}
