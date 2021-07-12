#include "CustomLineSymbolizer.h"
#include "../Vectors/Lines/LineSymbolizer.h"
#include "../Vectors/Lines/ILineSymbolizer.h"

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

		CustomLineSymbolizer::CustomLineSymbolizer()
		{
			Symbolizer = gcnew LineSymbolizer();
		}

		CustomLineSymbolizer::CustomLineSymbolizer(String ^uniqueName, String ^name, String ^category, LineSymbolizer ^symbolizer)
		{
			CustomSymbolizer::UniqueName = uniqueName;
			CustomSymbolizer::Name = name;
			CustomSymbolizer::Category = category;
			CustomSymbolizer::Symbolizer = symbolizer;
		}

		ILineSymbolizer ^CustomLineSymbolizer::Symbolizer::get()
		{
			return dynamic_cast<ILineSymbolizer^>(CustomSymbolizer::Symbolizer);
		}

		void CustomLineSymbolizer::Symbolizer::set(ILineSymbolizer ^value)
		{
			CustomSymbolizer::Symbolizer = value;
		}
	}
}
