#include "PointFConverter.h"

using namespace MapWindow;
using namespace MapWindow::Main;
using namespace MapWindow::Data;
using namespace MapWindow::Drawing;
using namespace MapWindow::Geometries;
namespace MapWindow
{
	namespace Forms
	{

		PointFConverter::PointFConverter()
		{

		}

		bool PointFConverter::CanConvertFrom(ITypeDescriptorContext *context, std::type_info sourceType)
		{
			if (sourceType == std::wstring::typeid)
			{
				return true;
			}
			return ExpandableObjectConverter::CanConvertFrom(context, sourceType);
		}

		std::any PointFConverter::ConvertFrom(ITypeDescriptorContext *context, System::Globalization::CultureInfo *culture, std::any value)
		{
			if (dynamic_cast<std::wstring>(value) != nullptr)
			{
				try
				{
					std::wstring s = std::any_cast<std::wstring>(value);
					std::vector<std::wstring> converterParts = StringHelper::split(s, L',');
					float x = 0;
					float y = 0;
					if (converterParts.size() > 1)
					{
						x = std::stof(StringHelper::trim(converterParts[0]));
						y = std::stof(StringHelper::trim(converterParts[1]));
					}
					else if (converterParts.size() == 1)
					{
						x = std::stof(StringHelper::trim(converterParts[0]));
						y = 0;
					}
					else
					{
						x = 0.0F;
						y = 0.0F;
					}
					return new PointF(x, y);
				}
				catch (...)
				{
//C# TO C++ CONVERTER TODO TASK: There is no native C++ equivalent to 'ToString':
					throw std::invalid_argument("Cannot convert [" + value.ToString() + L"] to pointF");
				}
			}
			return ExpandableObjectConverter::ConvertFrom(context, culture, value);

		}

		std::any PointFConverter::ConvertTo(ITypeDescriptorContext *context, System::Globalization::CultureInfo *culture, std::any value, std::type_info destinationType)
		{
			if (destinationType == std::wstring::typeid)
			{
				if (value.type() == PointF::typeid)
				{
					PointF *pt = std::any_cast<PointF*>(value);
					return StringHelper::formatSimple(L"{0}, {1}", pt->X, pt->Y);
				}
			}
			return ExpandableObjectConverter::ConvertTo(context, culture, value, destinationType);
		}
	}
}
