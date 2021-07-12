#include "CustomPolygonSymbolizer.h"
#include "../Vectors/Polygons/PolygonSymbolizer.h"
#include "../Vectors/Polygons/IPolygonSymbolizer.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Text;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;
using namespace System::ComponentModel;
using namespace TopoGraphicxGIS::Forms;
using namespace System::Drawing::Design;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		CustomPolygonSymbolizer::CustomPolygonSymbolizer()
		{
			Symbolizer = gcnew PolygonSymbolizer();
		}

		CustomPolygonSymbolizer::CustomPolygonSymbolizer(String ^uniqueName, String ^name, String ^category, PolygonSymbolizer ^symbolizer)
		{
			CustomSymbolizer::UniqueName = uniqueName;
			CustomSymbolizer::Name = name;
			CustomSymbolizer::Category = category;
			CustomSymbolizer::Symbolizer = symbolizer;
		}

		IPolygonSymbolizer ^CustomPolygonSymbolizer::Symbolizer::get()
		{
			return dynamic_cast<IPolygonSymbolizer^>(CustomSymbolizer::Symbolizer);
		}

		void CustomPolygonSymbolizer::Symbolizer::set(IPolygonSymbolizer ^value)
		{
			CustomSymbolizer::Symbolizer = value;
		}
	}
}
