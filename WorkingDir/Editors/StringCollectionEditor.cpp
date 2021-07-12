#include "StringCollectionEditor.h"

using namespace MapWindow;
using namespace MapWindow::Main;
using namespace MapWindow::Data;
using namespace MapWindow::Drawing;
using namespace MapWindow::Geometries;
namespace MapWindow
{
	namespace Forms
	{

		StringCollectionEditor::StringCollectionEditor(std::type_info type) : CollectionEditor(type)
		{

		}

		std::any StringCollectionEditor::CreateInstance(std::type_info itemType)
		{
			return L"";
		}
	}
}
