#include "LegendBox.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Text;
using namespace TopoGraphicxGIS;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;
namespace TopoGraphicxGIS
{
	namespace Components
	{

		LegendBox::LegendBox()
		{

		}

		Rectangle ^LegendBox::Bounds::get()
		{
			return _bounds;
		}

		void LegendBox::Bounds::set(Rectangle ^value)
		{
			_bounds = value;
		}

		ILegendItem ^LegendBox::Item::get()
		{
			return _item;
		}

		void LegendBox::Item::set(ILegendItem ^value)
		{
			_item = value;
		}

		Rectangle ^LegendBox::CheckBox::get()
		{
			return _checkbox;
		}

		void LegendBox::CheckBox::set(Rectangle ^value)
		{
			_checkbox = value;
		}

		Rectangle ^LegendBox::ExpandBox::get()
		{
			return _expandBox;
		}

		void LegendBox::ExpandBox::set(Rectangle ^value)
		{
			_expandBox = value;
		}

		Rectangle ^LegendBox::Textbox::get()
		{
			return _textBox;
		}

		void LegendBox::Textbox::set(Rectangle ^value)
		{
			_textBox = value;
		}

		Rectangle ^LegendBox::SymbolBox::get()
		{
			return _symbolBox;
		}

		void LegendBox::SymbolBox::set(Rectangle ^value)
		{
			_symbolBox = value;
		}

		int LegendBox::Indent::get()
		{
			return _indent;
		}

		void LegendBox::Indent::set(int value)
		{
			_indent = value;
		}
	}
}
