#pragma once

#include "ILabel.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Drawing { ref class TextSymbolChangedEventArgs; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class ILabelSymbolizer; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class ITextSymbolGroup; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 11/17/2008 9:22:54 AM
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
		/// Label
		/// </summary>
		public ref class MapLabel : ILabel
		{
			/// <summary>
			/// Occurs when the Symbolizer for this label is changed.
			/// </summary>
		public:
			virtual event EventHandler<TextSymbolChangedEventArgs^> ^SymbolChanged;

			#pragma region Private Variables

		private:
			Coordinate ^_anchorPoint;
			String ^_text;
			ILabelSymbolizer ^_symbolizer;
			ILabelSymbolizer ^_selectionSymbolizer;
			int _index = 0;
			ITextSymbolGroup ^_parent;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of a Label
			/// </summary>
		public:
			MapLabel();


			/// <summary>
			/// Creates a new label with the specified text, anchor point, and symbolizer
			/// </summary>
			/// <param name="inText">The string text for this label</param>
			/// <param name="inAnchorPoint">The ICoordinate specifying the geographic anchor point for this label</param>
			/// <param name="inSymbolizer">The symbolizer to use for this label.</param>
			MapLabel(String ^inText, Coordinate ^inAnchorPoint, ILabelSymbolizer ^inSymbolizer);

			#pragma endregion

			#pragma region Methods

			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets or sets the geographic position for the anchoring the label.  The relationship
			/// between this and the text depends on the horizontal alignment.
			/// </summary>
			property Coordinate ^AnchorPoint
			{
				virtual Coordinate ^get() sealed;
				virtual void set(Coordinate ^value) sealed;
			}

			/// <summary>
			/// Gets the integer index for this label
			/// </summary>
			property int Index
			{
				virtual int get() sealed;
				virtual void set(int value) sealed;
			}

			/// <summary>
			/// Gets the Symbol group that currently contains this label.
			/// </summary>
			property ITextSymbolGroup ^Parent
			{
				virtual ITextSymbolGroup ^get() sealed;
				virtual void set(ITextSymbolGroup ^value) sealed;
			}

			/// <summary>
			/// Gets or sets the text that appears on this layer.
			/// </summary>
			property String ^Text
			{
				virtual String ^get() sealed;
				virtual void set(String ^value) sealed;
			}

			/// <summary>
			/// Gets or sets the symbolizer for this specific label.  This allows customization for
			/// individual labels, but at the same time can allow many labels to point to one set 
			/// of symbolic characteristics.
			/// </summary>
			property ILabelSymbolizer ^Symbolizer
			{
				virtual ILabelSymbolizer ^get() sealed;
				virtual void set(ILabelSymbolizer ^value) sealed;
			}

			/// <summary>
			/// Gets or sets the symbolizer that is being used.  Symbol groups are defined by the
			/// original symbolizer, and there is only one selection symbolizer per group.  This
			/// simply is a shortcut to accessing the symbolgroup's selection symbolizer.
			/// </summary>
			property ILabelSymbolizer ^SelectionSymbolizer
			{
				virtual ILabelSymbolizer ^get() sealed;
				virtual void set(ILabelSymbolizer ^value) sealed;
			}


			#pragma endregion

		protected:
			#pragma region Methods

			/// <summary>
			/// Fires the SymbolChanged event
			/// </summary>
			/// <param name="oldSymbolizer">The old symbol</param>
			/// <param name="newSymbolizer">The new symbol</param>
			virtual void OnSymbolChanged(ILabelSymbolizer ^oldSymbolizer, ILabelSymbolizer ^newSymbolizer);

			#pragma endregion


		};
	}
}
