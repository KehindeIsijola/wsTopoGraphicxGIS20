#include "StringCollectionEditor.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::ComponentModel::Design;
using namespace System::Drawing;
using namespace System::Text;
using namespace TopoGraphicxGIS;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;
namespace TopoGraphicxGIS
{
	namespace Forms
	{

		StringCollectionEditor::StringCollectionEditor(Type ^type) : CollectionEditor(type)
		{

		}

		Object ^StringCollectionEditor::CreateInstance(Type ^itemType)
		{
			return "";
		}
	}
}
