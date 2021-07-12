#include "Size2DConverter.h"

using namespace MapWindow;
using namespace MapWindow::Main;
using namespace MapWindow::Data;
using namespace MapWindow::Drawing;
using namespace MapWindow::Geometries;
namespace MapWindow
{
	namespace Forms
	{

		Size2DConverter::Size2DConverter()
		{

		}

		bool Size2DConverter::CanConvertFrom(ITypeDescriptorContext *context, std::type_info sourceType)
		{
			if (sourceType == std::wstring::typeid)
			{
				return true;
			}
			if (sourceType == Size2D::typeid)
			{
				return true;
			}
			return ExpandableObjectConverter::CanConvertFrom(context, sourceType);
		}

		std::any Size2DConverter::ConvertFrom(ITypeDescriptorContext *context, System::Globalization::CultureInfo *culture, std::any value)
		{
			if (dynamic_cast<std::wstring>(value) != nullptr)
			{
				try
				{
					std::wstring s = std::any_cast<std::wstring>(value);
					std::vector<std::wstring> converterParts = StringHelper::split(s, L',');
					double x = 0;
					double y = 0;
					if (converterParts.size() > 1)
					{
						x = std::stod(StringHelper::trim(converterParts[0]));
						y = std::stod(StringHelper::trim(converterParts[1]));
					}
					else if (converterParts.size() == 1)
					{
						x = std::stod(StringHelper::trim(converterParts[0]));
						y = 0;
					}
					else
					{
						x = 0;
						y = 0;
					}
					Size2D *result = new Size2D(x, y);
					return result;
				}
				catch (...)
				{
//C# TO C++ CONVERTER TODO TASK: There is no native C++ equivalent to 'ToString':
					throw std::invalid_argument("Cannot convert [" + value.ToString() + L"] to Size2D");
				}
			}
			if (dynamic_cast<Size2D*>(value) != nullptr)
			{
				return value;
			}
			return ExpandableObjectConverter::ConvertFrom(context, culture, value);


		}

		std::any Size2DConverter::ConvertTo(ITypeDescriptorContext *context, System::Globalization::CultureInfo *culture, std::any value, std::type_info destinationType)
		{
			if (destinationType == std::wstring::typeid)
			{
				if (value.type() == Size2D::typeid)
				{
					Size2D *pt = std::any_cast<Size2D*>(value);
					return StringHelper::formatSimple(L"{0}, {1}", pt->Width, pt->Height);
				}
			}
			if (destinationType == Size2D::typeid)
			{
				if (value.type() == Size2D::typeid)
				{
					return value;
				}
			}
			return ExpandableObjectConverter::ConvertTo(context, culture, value, destinationType);
		}
	}
}
