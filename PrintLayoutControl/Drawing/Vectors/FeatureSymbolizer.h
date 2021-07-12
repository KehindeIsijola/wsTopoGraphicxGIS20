#pragma once

#include "../LegendItem.h"
#include "IFeatureSymbolizer.h"
#include "../ScaleModes.h"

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 5/11/2009 12:24:28 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::ComponentModel;
using namespace System::Drawing;
using namespace TopoGraphicxGIS::Serialization;

namespace TopoGraphicxGIS
{
	namespace Drawing
	{


		/// <summary>
		/// FeatureSymbolizer
		/// </summary>
		[TypeConverter(ExpandableObjectConverter::typeid), Serializable]
		public ref class FeatureSymbolizer : LegendItem, IFeatureSymbolizer
		{
			#pragma region Private Variables

		private:
			ScaleModes _scaleMode = safe_cast<ScaleModes>(0);
			bool _isVisible = false;
			bool _smoothing = false;
			GraphicsUnit ^_unit;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of FeatureSymbolizer
			/// </summary>
		protected:
			FeatureSymbolizer();

			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Sets the outline, assuming that the symbolizer either supports outlines, or
			/// else by using a second symbol layer.
			/// </summary>
			/// <param name="outlineColor">The color of the outline</param>
			/// <param name="width">The width of the outline in pixels</param>
		public:
			virtual void SetOutline(Color ^outlineColor, double width);


			/// <summary>
			/// Occurs during the copy properties method, when copying properties from the source symbolizer
			/// to this symbolizer.  
			/// </summary>
			/// <param name="source">The source symbolizer to copy properties from.</param>
		protected:
			virtual void OnCopyProperties(Object ^source) override;

			/// <summary>
			/// Draws a simple rectangle in the specified location.
			/// </summary>
			/// <param name="g"></param>
			/// <param name="target"></param>
		public:
			virtual void Draw(Graphics ^g, Rectangle ^target);

			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets or sets a boolean indicating whether or not this specific feature should be drawn.
			/// </summary>
			[CategoryAttribute("Appearance"), DescriptionAttribute("Gets or sets a boolean indicating whether or not this should be drawn.")]
			[Serialize("IsVisible")]
			property bool IsVisible
			{
				virtual bool get();
				virtual void set(bool value);
			}

			/// <summary>
			/// Gets or Sets a ScaleModes enumeration that determines whether non-coordinate drawing
			/// properties like width or size use pixels or world coordinates.  If pixels are
			/// specified, a back transform is used to approximate pixel sizes. 
			/// </summary>
			[Serialize("ScaleModes")]
			property ScaleModes ScaleMode
			{
				virtual ScaleModes get();
				virtual void set(ScaleModes value);
			}

			/// <summary>
			/// Gets or sets the smoothing mode to use that controls advanced features like
			/// anti-aliasing.  By default this is set to antialias.
			/// </summary>
			[Serialize("Smoothing")]
			property bool Smoothing
			{
				virtual bool get();
				virtual void set(bool value);
			}

			/// <summary>
			/// Gets or sets the graphics unit to work with.
			/// </summary>
			[Serialize("Units")]
			property GraphicsUnit ^Units
			{
				virtual GraphicsUnit ^get() sealed;
				virtual void set(GraphicsUnit ^value) sealed;
			}

			#pragma endregion



		};
	}
}
