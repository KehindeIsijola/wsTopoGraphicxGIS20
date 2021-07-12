#include "CustomSymbolizer.h"
#include "../Vectors/IFeatureSymbolizer.h"
#include "../Vectors/Points/PointSymbolizer.h"
#include "../Vectors/Lines/LineSymbolizer.h"
#include "../Vectors/Polygons/PolygonSymbolizer.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Text;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Data;
using namespace System::Xml;
using namespace System::Xml::Serialization;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		CustomSymbolizer::CustomSymbolizer()
		{
			_symbolizer = gcnew PointSymbolizer();
			_uniqueName = "symbol 001";
			_name = "symbol 001";
			_categoryName = "default";
			_type = GetSymbolType(_symbolizer);
		}

		CustomSymbolizer::CustomSymbolizer(IFeatureSymbolizer ^symbolizer, String ^uniqueName, String ^name, String ^categoryName)
		{
			_symbolizer = symbolizer;
			_uniqueName = uniqueName;
			_name = name;
			_categoryName = categoryName;
			_type = GetSymbolType(_symbolizer);
		}

		SymbolizerTypes CustomSymbolizer::GetSymbolType(IFeatureSymbolizer ^symbolizer)
		{
			if (dynamic_cast<PointSymbolizer^>(symbolizer) != nullptr)
			{
				return SymbolizerTypes::Point;
			}
			if (dynamic_cast<LineSymbolizer^>(symbolizer) != nullptr)
			{
				return SymbolizerTypes::Line;
			}
			if (dynamic_cast<PolygonSymbolizer^>(symbolizer) != nullptr)
			{
				return SymbolizerTypes::Polygon;
			}
			return SymbolizerTypes::Unknown;
		}

		void CustomSymbolizer::SaveToXml(String ^xmlDataSource)
		{
			throw gcnew NotImplementedException();
		}

		void CustomSymbolizer::LoadFromXml(String ^xmlDataSource, String ^uniqueName)
		{
			throw gcnew NotImplementedException();
		}

		void CustomSymbolizer::LoadFromXml(String ^xmlDataSource, String ^group, String ^name)
		{
			throw gcnew NotImplementedException();
		}

		IFeatureSymbolizer ^CustomSymbolizer::Symbolizer::get()
		{
			return _symbolizer;
		}

		void CustomSymbolizer::Symbolizer::set(IFeatureSymbolizer ^value)
		{
			_symbolizer = value;
			_type = GetSymbolType(_symbolizer);
		}

		String ^CustomSymbolizer::Name::get()
		{
			return _name;
		}

		void CustomSymbolizer::Name::set(String ^value)
		{
			_name = value;
		}

		String ^CustomSymbolizer::Category::get()
		{
			return _categoryName;
		}

		void CustomSymbolizer::Category::set(String ^value)
		{
			_categoryName = value;
		}

		String ^CustomSymbolizer::UniqueName::get()
		{
			return _uniqueName;
		}

		void CustomSymbolizer::UniqueName::set(String ^value)
		{
			_uniqueName = value;
		}

		SymbolizerTypes CustomSymbolizer::SymbolType::get()
		{
			return _type;
		}
	}
}
