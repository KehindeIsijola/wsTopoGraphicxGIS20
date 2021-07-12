#pragma once

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.Interfaces Alpha
// Description:  The core libraries for the TopoGraphicxGIS 6.0 project.
//
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/ 
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specificlanguage governing rights and 
// limitations under the License. 
//
// The Original Code is TopoGraphicxGIS.dll for the TopoGraphicxGIS 6.0 project
//
// The Initial Developer of this Original Code is Ted Dunsford. Created in January 2008.
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************
using namespace System;
using namespace System::Collections::Generic;
using namespace System::Text;
using namespace TopoGraphicxGIS::Geometries;
namespace TopoGraphicxGIS
{
	namespace Main
	{

		/// <summary>
		/// Carries event with float arguments for coordinate values
		/// </summary>
		public ref class MouseCoordinateF : System::EventArgs
		{
		private:
			float _X = 0;
			float _Y = 0;
			float _Z = 0;
			System::Windows::Forms::MouseButtons ^_buttons;
			int _clicks = 0;
			int _Delta = 0;


			/// <summary>
			/// Creates a new 2D coordinate event using a float coordinates, but 0 clicks, 0 delta and MouseButtons.None
			/// </summary>
			/// <param name="x">The float x coordinate at z = 0</param>
			/// <param name="y">The float y coordinate at z = 0</param>
		public:
			MouseCoordinateF(float x, float y);

			/// <summary>
			/// Creates a new 3D coordinate event using a float coordinates, but 0 clicks, 0 delta and MouseButtons.None
			/// </summary>
			/// <param name="x">The float x coordinate</param>
			/// <param name="y">The float y coordinate</param>
			/// <param name="z">The float z coordinate</param>
			MouseCoordinateF(float x, float y, float z);

			/// <summary>
			/// A comprehensive mouse event, specifying the usual mouse event argument parameters, except using float coordinates
			/// </summary>
			/// <param name="x">The float x coordinate</param>
			/// <param name="y">The float y coordinate</param>
			/// <param name="z">The float z coordinate</param>
			/// <param name="buttons">The button conditions for the mouse event</param>
			/// <param name="clicks">The integer number of clicks</param>
			/// <param name="delta">The delta for mouse scrolling</param>
			MouseCoordinateF(float x, float y, float z, int clicks, System::Windows::Forms::MouseButtons ^buttons, int delta);

			/// <summary>
			/// Gets the floating point X coordinate from this event
			/// </summary>
			property float X
			{
				float get();
			}

			/// <summary>
			/// Gets the floating point Y coordinate from this event
			/// </summary>
			property float Y
			{
				float get();
			}

			/// <summary>
			/// Gets the floating point Z coordinate from this event
			/// </summary>
			property float Z
			{
				float get();
			}

			/// <summary>
			/// Gets a System.Windows.Forms.MouseButtons enumeration specifying which button was pressed
			/// </summary>
			property System::Windows::Forms::MouseButtons ^Buttons
			{
				System::Windows::Forms::MouseButtons ^get();
			}

			/// <summary>
			/// Gets an integer number of clicks
			/// </summary>
			property int Clicks
			{
				int get();
			}

			/// <summary>
			/// Gets the integer delta for the mouse scrolling.
			/// </summary>
			property int Delta
			{
				int get();
			}


		};
	}
}
