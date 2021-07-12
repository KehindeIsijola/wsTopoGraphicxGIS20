#include "DrawArgs.h"
#include "DrawWindow.h"

using namespace System;
using namespace System::Drawing;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		DrawArgs::DrawArgs(Graphics ^inGraphics, TopoGraphicxGIS::Drawing::DrawWindow ^inDrawWindow)
		{
			_graphics = inGraphics;
			_drawWindow = inDrawWindow;
			_part = 0;
		}

		DrawArgs::DrawArgs(Graphics ^inGraphics, TopoGraphicxGIS::Drawing::DrawWindow ^inDrawWindow, int inPart)
		{
			_graphics = inGraphics;
			_drawWindow = inDrawWindow;
			_part = inPart;
		}

		DrawArgs::DrawArgs(Graphics ^inGraphics, TopoGraphicxGIS::Drawing::DrawWindow ^inDrawWindow, int inPart, int inStage)
		{
			_graphics = inGraphics;
			_drawWindow = inDrawWindow;
			_part = inPart;
			_stage = inStage;
		}

		Graphics ^DrawArgs::Graphics::get()
		{
			return _graphics;
		}

		void DrawArgs::Graphics::set(Graphics ^value)
		{
			_graphics = value;
		}

		TopoGraphicxGIS::Drawing::DrawWindow ^DrawArgs::DrawWindow::get()
		{
			return _drawWindow;
		}

		void DrawArgs::DrawWindow::set(TopoGraphicxGIS::Drawing::DrawWindow ^value)
		{
			_drawWindow = value;
		}

		int DrawArgs::Part::get()
		{
			return _part;
		}

		void DrawArgs::Part::set(int value)
		{
			_part = value;
		}

		int DrawArgs::Stage::get()
		{
			return _stage;
		}

		void DrawArgs::Stage::set(int value)
		{
			_stage = value;
		}
	}
}
