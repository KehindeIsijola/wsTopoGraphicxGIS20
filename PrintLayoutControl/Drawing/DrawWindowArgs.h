#pragma once

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Drawing { ref class DrawWindow; } }

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.dll Alpha
// Description:  The basic module for TopoGraphicxGIS version 6.0
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/ 
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specificlanguage governing rights and 
// limitations under the License. 
//
// The Original Code is from TopoGraphicxGIS.dll version 6.0
//
// The Initial Developer of this Original Code is Ted Dunsford. Created 7/7/2008 4:50:34 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Drawing;

namespace TopoGraphicxGIS
{
	namespace Drawing
	{


		/// <summary>
		/// The main difference here is that tests against the DrawWindow happen before the nested Draw2D methods.
		/// The DrawWindow is editable at this stage, but will become read-only during drawing.
		/// </summary>
		public ref class DrawWindowArgs : EventArgs
		{
			#pragma region Private Variables

		private:
			Graphics ^_graphics;
			TopoGraphicxGIS::Drawing::DrawWindow ^_drawWindow;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of DrawArgs
			/// </summary>
			/// <param name="inGraphics">A System.Windows.Drawing.Graphics object</param>
			/// <param name="inDrawWindow">A TopoGraphicxGIS.Drawing.DrawWindow to draw to</param>
		public:
			DrawWindowArgs(Graphics ^inGraphics, TopoGraphicxGIS::Drawing::DrawWindow ^inDrawWindow);


			#pragma endregion


			#pragma region Properties

			/// <summary>
			/// Gets the System.Drawing.Graphics device to draw to
			/// </summary>
			property Graphics ^Graphics
			{
				virtual Graphics ^get();
			protected:
				virtual void set(Graphics ^value);
			}

			/// <summary>
			/// Gets or sets the geographic extent for the drawing operation
			/// </summary>
			property TopoGraphicxGIS::Drawing::DrawWindow ^DrawWindow
			{
				virtual TopoGraphicxGIS::Drawing::DrawWindow ^get();
				virtual void set(TopoGraphicxGIS::Drawing::DrawWindow ^value);
			}

			#pragma endregion


		};
	}
}
