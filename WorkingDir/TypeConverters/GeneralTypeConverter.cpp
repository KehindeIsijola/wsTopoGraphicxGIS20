#include "GeneralTypeConverter.h"

using namespace MapWindow;
using namespace MapWindow::Main;
using namespace MapWindow::Data;
using namespace MapWindow::Drawing;
using namespace MapWindow::Geometries;
namespace MapWindow
{
	namespace Forms
	{

		bool GeneralTypeConverter::CanConvertTo(ITypeDescriptorContext *context, std::type_info destinationType)
		{
			if (destinationType == std::wstring::typeid)
			{
				return true;
			}
			else
			{
				return false;
			}
		}

		std::any GeneralTypeConverter::ConvertTo(ITypeDescriptorContext *context, System::Globalization::CultureInfo *culture, std::any value, std::type_info destinationType)
		{
			if (destinationType == std::wstring::typeid)
			{
				if (value == nullptr)
				{
					return L"[None]";
				}
				else
				{
					return L"[Edit...]";
				}
			}
			return nullptr;

		}

		bool GeneralTypeConverter::CanConvertFrom(ITypeDescriptorContext *context, std::type_info sourceType)
		{
			if (dynamic_cast<std::any>(sourceType) != nullptr)
			{
				return true;
			}

			return false;
		}
	}
}
