#include "TextSymbolChangedEventArgs.h"
#include "ILabel.h"
#include "../ILabelSymbolizer.h"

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
	namespace Drawing
	{

		TextSymbolChangedEventArgs::TextSymbolChangedEventArgs(ILabel ^label, ILabelSymbolizer ^oldSymbolizer, ILabelSymbolizer ^newSymbolizer)
		{
			_label = label;
			_oldSymbolizer = oldSymbolizer;
			_newSymbolizer = newSymbolizer;
		}

		ILabel ^TextSymbolChangedEventArgs::Label::get()
		{
			return _label;
		}

		void TextSymbolChangedEventArgs::Label::set(ILabel ^value)
		{
			_label = value;
		}

		ILabelSymbolizer ^TextSymbolChangedEventArgs::OldSymbolizer::get()
		{
			return _oldSymbolizer;
		}

		void TextSymbolChangedEventArgs::OldSymbolizer::set(ILabelSymbolizer ^value)
		{
			_oldSymbolizer = value;
		}

		ILabelSymbolizer ^TextSymbolChangedEventArgs::NewSymbolizer::get()
		{
			return _newSymbolizer;
		}

		void TextSymbolChangedEventArgs::NewSymbolizer::set(ILabelSymbolizer ^value)
		{
			_newSymbolizer = value;
		}
	}
}
