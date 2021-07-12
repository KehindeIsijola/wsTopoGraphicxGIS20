#include "MapDrawTextArgs.h"
#include "../MapDrawArgs.h"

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
	namespace Map
	{

		MapDrawTextArgs::MapDrawTextArgs(MapDrawArgs ^args, ILabelSymbolizer ^symbolizer)
		{
			_symbolizer = symbolizer;
			_drawArgs = args;
			_fontBrush = gcnew SolidBrush(symbolizer->FontColor);
			_backBrush = gcnew SolidBrush(symbolizer->BackColor);
			_borderPen = gcnew Pen(symbolizer->BorderColor);

		}

		MapDrawTextArgs::~MapDrawTextArgs()
		{
			delete _fontBrush;
			delete _borderPen;
			delete _backBrush;
		}

		ILabelSymbolizer ^MapDrawTextArgs::Symbolizer::get()
		{
			return _symbolizer;
		}

		void MapDrawTextArgs::Symbolizer::set(ILabelSymbolizer ^value)
		{
			_symbolizer = value;
		}

		MapDrawArgs ^MapDrawTextArgs::DrawArgs::get()
		{
			return _drawArgs;
		}

		void MapDrawTextArgs::DrawArgs::set(MapDrawArgs ^value)
		{
			_drawArgs = value;
		}

		Brush ^MapDrawTextArgs::BackBrush::get()
		{
			return _backBrush;
		}

		void MapDrawTextArgs::BackBrush::set(Brush ^value)
		{
			_backBrush = value;
		}

		Pen ^MapDrawTextArgs::BorderPen::get()
		{
			return _borderPen;
		}

		void MapDrawTextArgs::BorderPen::set(Pen ^value)
		{
			_borderPen = value;
		}

		Brush ^MapDrawTextArgs::FontBrush::get()
		{
			return _fontBrush;
		}

		void MapDrawTextArgs::FontBrush::set(Brush ^value)
		{
			_fontBrush = value;
		}
	}
}
