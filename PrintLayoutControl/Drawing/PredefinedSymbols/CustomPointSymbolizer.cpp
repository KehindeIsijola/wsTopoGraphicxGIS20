#include "CustomPointSymbolizer.h"
#include "../Vectors/Points/PointSymbolizer.h"
#include "../Vectors/Points/IPointSymbolizer.h"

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

		CustomPointSymbolizer::CustomPointSymbolizer()
		{
			Symbolizer = gcnew PointSymbolizer();
		}

		CustomPointSymbolizer::CustomPointSymbolizer(String ^uniqueName, String ^name, String ^category, PointSymbolizer ^symbolizer)
		{
			CustomSymbolizer::UniqueName = uniqueName;
			CustomSymbolizer::Name = name;
			CustomSymbolizer::Category = category;
			CustomSymbolizer::Symbolizer = symbolizer;
		}

		IPointSymbolizer ^CustomPointSymbolizer::Symbolizer::get()
		{
			return dynamic_cast<IPointSymbolizer^>(CustomSymbolizer::Symbolizer);
		}

		void CustomPointSymbolizer::Symbolizer::set(IPointSymbolizer ^value)
		{
			CustomSymbolizer::Symbolizer = value;
		}
	}
}
