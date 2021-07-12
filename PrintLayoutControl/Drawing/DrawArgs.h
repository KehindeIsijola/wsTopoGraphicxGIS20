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
// The Initial Developer of this Original Code is Ted Dunsford. Created 7/1/2008 12:50:00 PM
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
		/// DrawArgs contains the parameters necessary for 2D drawing
		/// </summary>
		public ref class DrawArgs : EventArgs
		{
			#pragma region Private Variables

		private:
			Graphics ^_graphics;
			TopoGraphicxGIS::Drawing::DrawWindow ^_drawWindow;
			int _part = 0;
			int _stage = 0;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of DrawArgs
			/// </summary>
			/// <param name="inGraphics">A System.Windows.Drawing.Graphics object</param>
			/// <param name="inDrawWindow">A TopoGraphicxGIS.Drawing.DrawWindow to draw to</param>
		public:
			DrawArgs(Graphics ^inGraphics, TopoGraphicxGIS::Drawing::DrawWindow ^inDrawWindow);

			/// <summary>
			/// Creates a new instance of DrawArgs
			/// </summary>
			/// <param name="inGraphics">A System.Windows.Drawing.Graphics object</param>
			/// <param name="inDrawWindow">A TopoGraphicxGIS.Drawing.DrawWindow to draw to</param>
			/// <param name="inPart">An integer part representing a value from 0 to NumParts being drawn</param>
			DrawArgs(Graphics ^inGraphics, TopoGraphicxGIS::Drawing::DrawWindow ^inDrawWindow, int inPart);

			/// <summary>
			/// Creates a new instance of DrawArgs
			/// </summary>
			/// <param name="inGraphics">A System.Windows.Drawing.Graphics object</param>
			/// <param name="inDrawWindow">A TopoGraphicxGIS.Drawing.DrawWindow to draw to</param>
			/// <param name="inPart">An integer part representing a value from 0 to NumParts being drawn</param>
			/// <param name="inStage">The integer stage representing an object that has several stages, for all of the parts to be passed through</param>
			DrawArgs(Graphics ^inGraphics, TopoGraphicxGIS::Drawing::DrawWindow ^inDrawWindow, int inPart, int inStage);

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
			/// Gets the geographic extent for the drawing operation
			/// </summary>
			property TopoGraphicxGIS::Drawing::DrawWindow ^DrawWindow
			{
				virtual TopoGraphicxGIS::Drawing::DrawWindow ^get();
			protected:
				virtual void set(TopoGraphicxGIS::Drawing::DrawWindow ^value);
			}

			/// <summary>
			/// Gets the part index being drawn.
			/// </summary>
			property int Part
			{
				int get();
			protected:
				void set(int value);
			}

			/// <summary>
			/// Gets the integer stage index.  As an example, if all the borders are drawn first, and then all the fillings are drawn, 
			/// but each stage has several parts, the stage gives a way to subdivide a larger object into several drawing passes.
			/// </summary>
			property int Stage
			{
				int get();
			protected:
				void set(int value);
			}

			#pragma endregion



		};
	}
}
