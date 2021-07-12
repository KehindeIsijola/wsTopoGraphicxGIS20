#pragma once

#include "../../../Descriptor.h"
#include "IPattern.h"
#include "PatternTypes.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Drawing { ref class IPattern; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class ILineSymbolizer; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 5/19/2009 10:51:27 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::ComponentModel;
using namespace System::Drawing;
using namespace System::Drawing::Design;
using namespace System::Drawing::Drawing2D;
using namespace TopoGraphicxGIS::Forms;
using namespace TopoGraphicxGIS::Serialization;

namespace TopoGraphicxGIS
{
	namespace Drawing
	{


		/// <summary>
		/// The pattern can act as both the base class for specific types of pattern  as well as a wrapper class that allows
		/// for an enumerated constructor that makes it easier to figure out what kinds of patterns can be created.
		/// </summary>
		public ref class Pattern : Descriptor, IPattern
		{
			/// <summary>
			/// Fires the item changed event
			/// </summary>
		public:
			event EventHandler ^ItemChanged;

			/// <summary>
			/// Not Used
			/// </summary>
			event EventHandler ^RemoveItem;

			#pragma region Private Variables

		private:
			IPattern ^_innerPattern;
			ILineSymbolizer ^_outline;
			PatternTypes _patternType = safe_cast<PatternTypes>(0);
			bool _useOutline = false;
			RectangleF ^_bounds;
			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of Pattern
			/// </summary>
		public:
			Pattern();

		private:
			void _outline_ItemChanged(Object ^sender, EventArgs ^e);



			/// <summary>
			/// Creates a new pattern with the specified type
			/// </summary>
			/// <param name="type">The subclass of pattern to use as the internal pattern</param>
		public:
			Pattern(PatternTypes type);




			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Gets or sets the rectangular bounds.  This controls how the gradient is drawn, and
			/// should be set to the envelope of the entire layer being drawn
			/// </summary>
			property RectangleF ^Bounds
			{
				virtual RectangleF ^get() sealed;
				virtual void set(RectangleF ^value) sealed;
			}

			/// <summary>
			/// Gets a color that can be used to represent this pattern.  In some cases, a color is not
			/// possible, in which case, this returns Gray.
			/// </summary>
			/// <returns>A single System.Color that can be used to represent this pattern.</returns>
			virtual Color ^GetFillColor();

			/// <summary>
			/// Sets the color that will attempt to be applied to the top pattern.  If the pattern is
			/// not colorable, this does nothing.
			/// </summary>
			/// <returns></returns>
			virtual void SetFillColor(Color ^color);


			/// <summary>
			/// Copies the properties defining the outline from the specified source onto this pattern.
			/// </summary>
			/// <param name="source">The source pattern to copy outline properties from.</param>
			virtual void CopyOutline(IPattern ^source) sealed;

			/// <summary>
			/// Fills the specified graphics path with the pattern specified by this object
			/// </summary>
			/// <param name="g">The System.Drawing.Graphics device to draw to</param>
			/// <param name="gp">The System.Drawing.GraphicsPath that describes the closed shape to fill</param>
			virtual void FillPath(Graphics ^g, GraphicsPath ^gp);

			/// <summary>
			/// Draws the borders for this graphics path by sequentially drawing all
			/// the strokes in the border symbolizer
			/// </summary>
			/// <param name="g">The System.Drawing.Graphics device to draw to </param>
			/// <param name="gp">The System.Drawing.GraphicsPath that describes the outline to draw</param>
			/// <param name="scaleWidth">The scaleWidth to use for scaling the line width </param>
			virtual void DrawPath(Graphics ^g, GraphicsPath ^gp, double scaleWidth);



			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets or sets the ILineSymbolizer that describes the outline symbology for this pattern.
			/// </summary>
			[Description("Gets or sets the ILineSymbolizer that describes the outline symbology for this pattern."), TypeConverter(GeneralTypeConverter::typeid), Editor(LineSymbolizerEditor::typeid, UITypeEditor::typeid)]
			[Serialize("Outline")]
			property ILineSymbolizer ^Outline
			{
				virtual ILineSymbolizer ^get() sealed;
				virtual void set(ILineSymbolizer ^value) sealed;

			}

			/// <summary>
			/// Gets or sets the pattern type.  Setting this
			/// </summary>
			[Serialize("PatternType")]
			property PatternTypes PatternType
			{
				virtual PatternTypes get() sealed;
				virtual void set(PatternTypes value) sealed;
			}

			/// <summary>
			/// Gets or sets a boolean indicating whether or not the pattern should use the outline symbolizer.
			/// </summary>
			[Serialize("UseOutline")]
			property bool UseOutline
			{
				virtual bool get() sealed;
				virtual void set(bool value) sealed;
			}




			#pragma endregion


			#pragma region Protected Methods


			/// <summary>
			/// Occurs when the item is changed
			/// </summary>
		protected:
			virtual void OnItemChanged();

			/// <summary>
			/// This is not currently used, but technically should cause the list of patterns to remove this pattern.
			/// </summary>
			virtual void OnRemoveItem();

			#pragma endregion

			#pragma region Private Functions


		private:
			void SetType(PatternTypes type);

			#pragma endregion




		};
	}
}
