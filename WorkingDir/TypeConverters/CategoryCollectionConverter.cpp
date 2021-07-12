#include "CategoryCollectionConverter.h"

using namespace MapWindow;
using namespace MapWindow::Main;
using namespace MapWindow::Data;
using namespace MapWindow::Drawing;
using namespace MapWindow::Geometries;
namespace MapWindow
{
	namespace Forms
	{

		CategoryCollectionConverter::CategoryCollectionConverter()
		{

		}

		std::any CategoryCollectionConverter::ConvertTo(ITypeDescriptorContext *context, System::Globalization::CultureInfo *culture, std::any value, std::type_info destinationType)
		{
			if (destinationType == std::wstring::typeid)
			{
				return L"Collection";
			}
			return CollectionConverter::ConvertTo(context, culture, value, destinationType);
		}

		bool CategoryCollectionConverter::CanConvertFrom(ITypeDescriptorContext *context, std::type_info sourceType)
		{
			if (sourceType == IChangeEventList<IPointCategory*>::typeid)
			{
				return true;
			}
			return CollectionConverter::CanConvertFrom(context, sourceType);
		}
	}
}
