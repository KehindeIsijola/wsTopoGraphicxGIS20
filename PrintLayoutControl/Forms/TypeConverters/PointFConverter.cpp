#include "PointFConverter.h"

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

		PointFConverter::PointFConverter()
		{

		}

		bool PointFConverter::CanConvertFrom(ITypeDescriptorContext ^context, Type ^sourceType)
		{
			if (sourceType == String::typeid)
			{
				return true;
			}
			return ExpandableObjectConverter::CanConvertFrom(context, sourceType);
		}

		Object ^PointFConverter::ConvertFrom(ITypeDescriptorContext ^context, System::Globalization::CultureInfo ^culture, Object ^value)
		{
			if (dynamic_cast<String^>(value) != nullptr)
			{
				try
				{
					String ^s = safe_cast<String^>(value);
					array<String^> ^converterParts = s->Split(',');
					float x = 0;
					float y = 0;
					if (converterParts->Length > 1)
					{
						x = float::Parse(converterParts[0]->Trim());
						y = float::Parse(converterParts[1]->Trim());
					}
					else if (converterParts->Length == 1)
					{
						x = float::Parse(converterParts[0]->Trim());
						y = 0;
					}
					else
					{
						x = 0.0F;
						y = 0.0F;
					}
					return PointF(x, y);
				}
				catch (...)
				{
					throw gcnew ArgumentException("Cannot convert [" + value->ToString() + "] to pointF");
				}
			}
			return ExpandableObjectConverter::ConvertFrom(context, culture, value);

		}

		Object ^PointFConverter::ConvertTo(ITypeDescriptorContext ^context, System::Globalization::CultureInfo ^culture, Object ^value, Type ^destinationType)
		{
			if (destinationType == String::typeid)
			{
				if (value->GetType() == PointF::typeid)
				{
					PointF pt = safe_cast<PointF>(value);
					return String::Format("{0}, {1}", pt.X, pt.Y);
				}
			}
			return ExpandableObjectConverter::ConvertTo(context, culture, value, destinationType);
		}
	}
}
