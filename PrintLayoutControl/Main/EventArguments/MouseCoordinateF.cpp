#include "MouseCoordinateF.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Text;
using namespace TopoGraphicxGIS::Geometries;
namespace TopoGraphicxGIS
{
	namespace Main
	{

		MouseCoordinateF::MouseCoordinateF(float x, float y) : MouseCoordinateF(x, y, 0.0f, 0, System::Windows::Forms::MouseButtons::None, 0)
		{
			// Forwards the constructor with a default value of 0 for z
		}

		MouseCoordinateF::MouseCoordinateF(float x, float y, float z) : MouseCoordinateF(x, y, z, 0, System::Windows::Forms::MouseButtons::None, 0)
		{
			_X = x;
			_Y = y;
			_Z = z;

		}

		MouseCoordinateF::MouseCoordinateF(float x, float y, float z, int clicks, System::Windows::Forms::MouseButtons ^buttons, int delta)
		{
			_X = x;
			_Y = y;
			_Z = z;
			_buttons = buttons;
			_Delta = delta;
			_clicks = clicks;
		}

		float MouseCoordinateF::X::get()
		{
			return _X;
		}

		float MouseCoordinateF::Y::get()
		{
			return _Y;
		}

		float MouseCoordinateF::Z::get()
		{
			return _Z;
		}

		System::Windows::Forms::MouseButtons ^MouseCoordinateF::Buttons::get()
		{
			return _buttons;
		}

		int MouseCoordinateF::Clicks::get()
		{
			return _clicks;
		}

		int MouseCoordinateF::Delta::get()
		{
			return _Delta;
		}
	}
}
