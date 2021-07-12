#include "DynamicVisibilityTypeConverter.h"

using namespace MapWindow;
using namespace MapWindow::Main;
using namespace MapWindow::Data;
using namespace MapWindow::Drawing;
using namespace MapWindow::Geometries;
namespace MapWindow
{
	namespace Forms
	{

		DynamicVisibilityTypeConverter::DynamicVisibilityTypeConverter()
		{

		}

		bool DynamicVisibilityTypeConverter::CanConvertTo(ITypeDescriptorContext *context, std::type_info destinationType)
		{
			if (destinationType == std::wstring::typeid)
			{
				return true;
			}
			return false;

		}

		std::any DynamicVisibilityTypeConverter::ConvertTo(ITypeDescriptorContext *context, System::Globalization::CultureInfo *culture, std::any value, std::type_info destinationType)
		{
			if (destinationType == std::wstring::typeid)
			{
				if (std::any_cast<bool>(value) == true)
				{
					return L"Enabled";
				}
				else
				{
					return L"Disabled";
				}
			}
			return StringConverter::ConvertTo(context, culture, value, destinationType);
		}

		bool DynamicVisibilityTypeConverter::CanConvertFrom(ITypeDescriptorContext *context, std::type_info sourceType)
		{
			if (sourceType == bool::typeid)
			{
				return true;
			}
			return false;

		}
	}
}
