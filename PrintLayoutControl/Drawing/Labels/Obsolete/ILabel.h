#pragma once

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Drawing { ref class TextSymbolChangedEventArgs; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class ITextSymbolGroup; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class ILabelSymbolizer; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 11/17/2008 9:56:23 AM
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
	namespace Drawing
	{


		/// <summary>
		/// ILabel
		/// </summary>
		public interface class ILabel
		{

			#pragma region Events

			/// <summary>
			/// Occurs when the Symbolizer for this label is changed.
			/// </summary>
			event EventHandler<TextSymbolChangedEventArgs^> ^SymbolChanged;

			#pragma endregion


			#pragma region Methods



			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets or sets the geographic position for the anchoring the label.  The relationship
			/// between this and the text depends on the horizontal alignment.
			/// </summary>
			property Coordinate ^AnchorPoint{Coordinate ^get(); void set(Coordinate ^value);}

			/// <summary>
			/// Gets the integer index for this label
			/// </summary>
			property int Index{int get();}

			/// <summary>
			/// Gets the Symbol group that currently contains this label.
			/// </summary>
			property ITextSymbolGroup ^Parent{ITextSymbolGroup ^get(); void set(ITextSymbolGroup ^value);}

			/// <summary>
			/// Gets or sets the text that appears on this layer.
			/// </summary>
			property String ^Text{String ^get(); void set(String ^value);}

			/// <summary>
			/// Gets or sets the symbolizer for this specific label.  This allows customization for
			/// individual labels, but at the same time can allow many labels to point to one set 
			/// of symbolic characteristics.
			/// </summary>
			property ILabelSymbolizer ^Symbolizer{ILabelSymbolizer ^get(); void set(ILabelSymbolizer ^value);}

			/// <summary>
			/// Gets or sets the symbolizer that is being used.  Symbol groups are defined by the
			/// original symbolizer, and there is only one selection symbolizer per group.  This
			/// simply is a shortcut to accessing the symbolgroup's selection symbolizer.
			/// </summary>
			property ILabelSymbolizer ^SelectionSymbolizer{ILabelSymbolizer ^get(); void set(ILabelSymbolizer ^value);}




			#pragma endregion



		};
	}
}
