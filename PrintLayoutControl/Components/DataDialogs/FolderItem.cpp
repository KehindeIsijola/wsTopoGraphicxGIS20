#include "FolderItem.h"
#include "ItemTypes.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Text;
using namespace System::IO;
namespace TopoGraphicxGIS
{
	namespace Components
	{

		FolderItem::FolderItem()
		{

		}

		FolderItem::FolderItem(String ^path) : DirectoryItem(path)
		{
			ItemType = ItemTypes::Folder;
			_info = gcnew DirectoryInfo(path);
		}

		DirectoryInfo ^FolderItem::Info::get()
		{
			return _info;
		}

		void FolderItem::Info::set(DirectoryInfo ^value)
		{
			_info = value;
		}
	}
}
