#pragma once

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Map { ref class MapDrawArgs; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 11/18/2008 11:44:37 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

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


		/// <summary>
		/// GeoDrawTextArgs
		/// </summary>
		public ref class MapDrawTextArgs
		{
			#pragma region Private Variables

		private:
			Brush ^_fontBrush;
			Pen ^_borderPen;
			Brush ^_backBrush;
			ILabelSymbolizer ^_symbolizer;
			MapDrawArgs ^_drawArgs;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of GeoDrawTextArgs
			/// </summary>
		public:
			MapDrawTextArgs(MapDrawArgs ^args, ILabelSymbolizer ^symbolizer);

			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Disposes the font brush, border pen and background brush
			/// </summary>
			~MapDrawTextArgs();


			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets the TextSymbolizer for this 
			/// </summary>
			property ILabelSymbolizer ^Symbolizer
			{
				ILabelSymbolizer ^get();
			protected:
				void set(ILabelSymbolizer ^value);
			}

			/// <summary>
			/// Gets the GeoDrawArgs
			/// </summary>
			property MapDrawArgs ^DrawArgs
			{
				MapDrawArgs ^get();
			protected:
				void set(MapDrawArgs ^value);
			}

			/// <summary>
			/// Gets the brush for drawing the background.
			/// </summary>
			property Brush ^BackBrush
			{
				Brush ^get();
			protected:
				void set(Brush ^value);
			}

			/// <summary>
			/// Gets the border pen
			/// </summary>
			property Pen ^BorderPen
			{
				Pen ^get();
				void set(Pen ^value);
			}

			/// <summary>
			/// Gets the brush used for drawing fonts.
			/// </summary>
			property Brush ^FontBrush
			{
				Brush ^get();
				void set(Brush ^value);
			}

			#pragma endregion



		};
	}
}
